// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/topic_state/replica.h>
#include "detail/session.h"
#include <random>

namespace riwo::msgbus::topic_state
{
namespace detail
{

using msgbus::detail::request;

namespace
{

using milliseconds = std::chrono::milliseconds;

uint64_t new_session_id()
{
	std::random_device entropy;
	return (static_cast<uint64_t>(entropy()) << 32) | static_cast<uint64_t>(entropy());
}

bool valid_timers(const replica_options &options)
{
	return options.poll_interval > milliseconds::zero() and
		options.verification_window >= options.poll_interval and
		options.request_timeout > milliseconds::zero() and options.retry_initial > milliseconds::zero() and
		options.retry_max >= options.retry_initial and
		(std::max)({options.verification_window, options.request_timeout, options.retry_max}) <= std::chrono::hours(24);
}

struct retry_round
{
	clock::time_point started;
	clock::time_point deadline;
	clock::time_point next;
	milliseconds delay;
};

struct draft_value
{
	topic_state::value value;
	optional<version> base;
	optional<uint64_t> follows;
	bool review = false;
};

struct observation
{
	std::atomic_bool active {true};
	replica::value_handler value;
	replica::snapshot_handler view;
};

struct waiter
{
	std::shared_ptr<request<view>> op;
	optional<topic_state::version> version;
	uint64_t after = 0;
};

} //namespace

class replica_state final : public session
{
public:
	replica_state(const msgbus::detail::domain_state_ptr &owner, topic_state::binding target, replica_options options) :
		session(owner, std::move(target), options.transport), m_options(std::move(options)),
		m_timer(serial), m_session_id(new_session_id()), m_jitter(m_session_id ? m_session_id : 1)
	{
	}

	awaitable<void> open(std::shared_ptr<request<>> op)
	{
		if( is_stopping() or op->cancelled )
			co_return fail_open(op, asio::error::operation_aborted);
		if( not valid_binding(binding, transport) or not valid_id(m_options.replica_id) or
			not valid_timers(m_options) )
			co_return fail_open(op, make_error_code(errc::invalid_configuration));
		if( auto error = attach(std::move(m_options.store)) )
			co_return fail_open(op, error);
		if( auto error = co_await restore() )
			co_return fail_open(op, error);
		if( is_stopping() or op->cancelled )
			co_return fail_open(op, asio::error::operation_aborted);
		auto self = std::static_pointer_cast<replica_state>(shared_from_this());
		listen({reply_route(transport, m_options.replica_id), update_route(transport, binding)},
			[self, op](error_code error)
			{
				if( error or op->cancelled )
					self->fail_open(op, op->cancelled ? error_code(asio::error::operation_aborted) : error);
				else
				{
					op->finish({});
					self->drive();
				}
			});
	}

	sys_expected<void> set(std::span<const std::byte> value, optional<version> explicit_base = {})
	{
		if( is_stopping() )
			return sys_unexpected(error_code(asio::error::not_connected));
		if( value.size() > transport.max_value_bytes )
			return sys_unexpected(make_error_code(errc::message_too_large));
		std::lock_guard lock(m_view_mutex);
		if( is_stopping() )
			return sys_unexpected(error_code(asio::error::not_connected));
		const auto previous = view_locked();
		if( explicit_base )
		{
			if( not m_head or m_head->version() != *explicit_base )
				return sys_unexpected(make_error_code(errc::state_needs_rebase));
			m_draft = draft_value {{}, explicit_base, {}, false};
		}
		else if( not m_draft )
		{
			m_draft.emplace();
			if( m_record.pending )
				m_draft->follows = m_record.pending->sequence;
			else if( m_head )
				m_draft->base = m_head->version();
		}
		m_draft->value.clear();
		if( not value.empty() )
			m_draft->value.assign(value.begin(), value.end());
		publish_view_locked(previous);
		return {};
	}

	view snapshot() const
	{
		std::lock_guard lock(m_view_mutex);
		return view_locked();
	}

	sys_expected<void> rollback()
	{
		if( is_stopping() )
			return sys_unexpected(error_code(asio::error::not_connected));
		change_view([this] { m_draft.reset(); });
		return {};
	}

	uint64_t value_sequence() const
	{
		std::lock_guard lock(m_view_mutex);
		return m_value_seq;
	}

	replica::observer_id watch(replica::value_handler value, replica::snapshot_handler snapshot)
	{
		if( (not value and not snapshot) or is_stopping() )
			return 0;
		std::lock_guard lock(m_view_mutex);
		if( is_stopping() )
			return 0;
		const auto id = ++m_last_observer;
		auto observer = std::make_shared<observation>();
		observer->value = std::move(value);
		observer->view = std::move(snapshot);
		m_observers.emplace(id, observer);
		if( observer->view )
		{
			asio::post(serial, [weak = weak_from_this(), observer, view = view_locked()]() mutable
			{
				if( auto state = weak.lock(); state and not state->is_stopping() and observer->active )
					static_cast<replica_state&>(*state).notify_observer(*observer, {}, view, false);
			});
		}
		return id;
	}

	void unwatch(replica::observer_id id)
	{
		std::lock_guard lock(m_view_mutex);
		if( auto found = m_observers.find(id); found != m_observers.end() )
		{
			found->second->active = false;
			m_observers.erase(found);
		}
	}

	awaitable<void> start_commit(bool resolve, std::shared_ptr<request<commit_result>> op)
	{
		if( not ready() )
			co_return op->finish(asio::error::not_connected, {});
		if( not storage_ok() )
			co_return op->finish({}, unknown());
		optional<value> record;
		if( resolve )
		{
			if( not m_record.pending )
			{
				if( m_record.last_result )
				{
					auto result = *m_record.last_result;
					result.snapshot = m_head;
					co_return op->finish({}, std::move(result));
				}
				co_return op->finish(make_error_code(errc::state_no_pending_commit), {});
			}
		}
		else
		{
			auto frozen = freeze();
			if( not frozen )
				co_return op->finish(frozen.error(), {});
			record = std::move(*frozen);
		}
		add_commit_waiter(op);
		if( record and (co_await save_record(std::move(*record))) )
		{
			finish_commit(unknown());
			co_return drive();
		}
		if( not ready() )
			co_return;
		if( not m_exchange )
			m_exchange = new_round(clock::now());
		drive();
	}

	void refresh(const std::shared_ptr<request<view>> &op)
	{
		if( not ready() )
			return op->finish(asio::error::not_connected, snapshot());
		op->cancel_wait = [weak = weak_from_this(), pending = std::weak_ptr(op)]
		{
			if( auto owner = weak.lock(); owner )
			{
				auto &local_replica = static_cast<replica_state&>(*owner);
				if( auto current = pending.lock() )
				{
					std::erase(local_replica.m_refresh_waiters, current);
					current->finish(asio::error::operation_aborted, local_replica.snapshot());
				}
			}
		};
		m_refresh_waiters.push_back(op);
		if( not m_read_round )
			m_next_poll = clock::now();
		drive();
	}

	void wait(optional<version> version, uint64_t after, const std::shared_ptr<request<view>> &op)
	{
		if( not ready() )
			return op->finish(asio::error::not_connected, snapshot());
		if( version and version->generation != binding.generation )
			return op->finish(make_error_code(errc::state_generation_mismatch), snapshot());
		op->cancel_wait = [weak = weak_from_this(), pending = std::weak_ptr(op)]
		{
			if( auto owner = weak.lock(); owner )
			{
				auto &local_replica = static_cast<replica_state&>(*owner);
				if( auto current = pending.lock() )
				{
					std::erase_if(local_replica.m_state_waiters, [&current](const auto &entry) { return entry.op == current; });
					current->finish(asio::error::operation_aborted, local_replica.snapshot());
				}
			}
		};
		m_state_waiters.push_back({op, version, after});
		// Edge waits are driven by ordered change notifications. Recheck only
		// for a change that was already dispatched before this waiter registered.
		if( not version and m_notified_seq <= after )
			return;
		check_waiters(snapshot(), m_notified_seq);
	}

private:
	view view_locked() const
	{
		view view;
		view.confirmed = m_head;
		view.last_verified = m_verified;
		view.sync = m_sync;
		if( m_record.pending )
			view.pending_operation = m_record.pending->sequence;
		if( m_draft )
		{
			view.value = m_draft->value;
			view.draft_base = m_draft->base;
			view.has_draft = true;
			view.needs_review = m_draft->review or
				(m_draft->base and m_head and *m_draft->base != m_head->version());
		}
		else if( m_record.pending )
			view.value = m_record.pending->value;
		else if( m_head )
			view.value = m_head->desired;
		return view;
	}

	template <typename Change>
	void change_view(Change change)
	{
		std::lock_guard lock(m_view_mutex);
		const auto previous = view_locked();
		change();
		publish_view_locked(previous);
	}

	void publish_view_locked(const view &previous)
	{
		auto view = view_locked();
		if( view == previous )
			return;
		const auto changed = previous.value != view.value;
		if( changed )
			++m_value_seq;
		std::vector<std::shared_ptr<observation>> observers;
		observers.reserve(m_observers.size());
		for(const auto &[id, observer] : m_observers)
		{
			(void)id;
			observers.push_back(observer);
		}
		asio::post(serial, [weak = weak_from_this(), observers = std::move(observers), seq = m_value_seq,
			previous = previous.value, view = std::move(view), changed]() mutable
		{
			if( auto owner = weak.lock(); owner and not owner->is_stopping() )
			{
				auto &local_replica = static_cast<replica_state&>(*owner);
				local_replica.m_notified_seq = seq;
				local_replica.check_waiters(view, seq);
				for(auto &observer : observers)
					if( observer->active )
						local_replica.notify_observer(*observer, previous, view, changed);
			}
		});
	}

	void notify_observer(const observation &observer, const optional<value> &previous,
		const view &view, bool changed)
	{
		try
		{
			if( changed and observer.value )
				observer.value(previous, view.value);
			if( observer.view )
				observer.view(view);
		}
		catch(...) { diagnose(make_error_code(errc::callback_failed)); }
	}

	void check_waiters(const view &view, uint64_t value_seq)
	{
		optional<topic_state::view> latest;
		std::erase_if(m_state_waiters, [this, &view, &latest, value_seq](const auto &entry)
		{
			if( entry.op->cancelled )
			{
				entry.op->finish(asio::error::operation_aborted, view);
				return true;
			}
			if( not entry.version )
			{
				if( value_seq <= entry.after )
					return false;
				entry.op->finish({}, view);
				return true;
			}
			if( not latest )
				latest = snapshot();
			if( not latest->confirmed )
				return false;
			const auto &head = *latest->confirmed;
			if( head.config_revision > entry.version->revision )
				entry.op->finish(make_error_code(errc::state_superseded), *latest);
			else if( head.config_revision != entry.version->revision or latest->sync != sync_status::verified )
				return false;
			else if( head.apply_status == apply_status::failed )
				entry.op->finish(make_error_code(errc::state_apply_failed), *latest);
			else if( head.apply_status == apply_status::applied and head.applied_revision == head.config_revision )
				entry.op->finish({}, *latest);
			else
				return false;
			return true;
		});
	}

	awaitable<error_code> restore()
	{
		auto record = co_await load_record();
		if( is_stopping() )
			co_return error_code(asio::error::operation_aborted);
		if( not record )
			co_return record.error();
		if( not *record )
			co_return co_await save_record(encode(m_record, domain_name, binding, m_options.replica_id));
		auto saved = decode_replica(**record, domain_name, binding, m_options.replica_id, transport.max_value_bytes);
		if( not saved )
			co_return make_error_code(errc::state_protocol_error);
		change_view([this, &saved] { m_record = std::move(*saved); });
		co_return error_code{};
	}

	sys_expected<value> freeze()
	{
		replica_record proposed;
		{
			std::lock_guard lock(m_view_mutex);
			if( m_record.pending )
				return sys_unexpected(make_error_code(errc::state_commit_in_progress));
			if( not m_draft )
				return sys_unexpected(make_error_code(errc::state_no_draft));
			if( m_draft->review or not m_draft->base )
				return sys_unexpected(make_error_code(errc::state_needs_rebase));
			if( m_record.sequence == (std::numeric_limits<uint64_t>::max)() )
				return sys_unexpected(make_error_code(errc::state_version_unavailable));
			const auto previous = view_locked();
			++m_record.sequence;
			m_record.pending = edit_request {m_record.sequence, m_draft->base->revision, std::move(m_draft->value)};
			m_record.last_result.reset();
			m_draft.reset();
			proposed = m_record;
			publish_view_locked(previous);
		}
		return encode(proposed, domain_name, binding, m_options.replica_id);
	}

	void add_commit_waiter(const std::shared_ptr<request<commit_result>> &op)
	{
		op->cancel_wait = [weak = weak_from_this(), pending = std::weak_ptr(op)]
		{
			if( auto owner = weak.lock(); owner )
			{
				auto &local_replica = static_cast<replica_state&>(*owner);
				if( auto current = pending.lock() )
				{
					std::erase(local_replica.m_commit_waiters, current);
					current->finish({}, local_replica.unknown());
				}
			}
		};
		m_commit_waiters.push_back(op);
	}

	commit_result unknown() const
	{
		return {commit_status::unknown, m_record.pending ? m_record.pending->sequence : 0,
			{binding.generation, 0}, {}, m_head};
	}

	void finish_commit(const commit_result &result)
	{
		m_exchange.reset();
		for(auto &op : std::exchange(m_commit_waiters, {}))
		{
			if( op->cancelled and result.status != commit_status::unknown )
				op->finish({}, {commit_status::unknown, result.operation, {binding.generation, 0}, {}, m_head});
			else
				op->finish({}, result);
		}
	}

	awaitable<void> settle(commit_result result)
	{
		if( result.status == commit_status::unavailable or not m_record.pending or
			result.operation != m_record.pending->sequence or not storage_ok() )
			co_return;
		if( result.status == commit_status::committed and
			result.version.revision - 1 != m_record.pending->base )
			co_return diagnose(make_error_code(errc::state_protocol_error));
		if( result.status == commit_status::generation_mismatch or
			result.status == commit_status::obsolete_operation or result.status == commit_status::operation_mismatch )
		{
			// This reply cannot establish whether the original operation took
			// effect. Keep the full outbox entry for explicit reconciliation.
			result.snapshot = m_head;
			finish_commit(result);
			co_return;
		}
		auto next = m_record;
		next.pending.reset();
		next.last_result = result;
		next.last_result->snapshot.reset();
		if( co_await save_record(encode(next, domain_name, binding, m_options.replica_id)) )
		{
			finish_commit(unknown());
			co_return;
		}
		change_view([&, this]
		{
			if( result.status == commit_status::committed )
			{
				if( m_draft and m_draft->follows == result.operation )
				{
					m_draft->base = result.version;
					m_draft->follows.reset();
				}
			}
			else if( not m_draft or m_draft->follows == result.operation )
			{
				const auto base = version {binding.generation, m_record.pending->base};
				if( not m_draft )
					m_draft = draft_value {std::move(m_record.pending->value), base, {}, true};
				else
				{
					m_draft->base = base;
					m_draft->follows.reset();
					m_draft->review = true;
				}
			}
			m_record = std::move(next);
		});
		result.snapshot = m_head;
		finish_commit(result);
	}

	retry_round new_round(clock::time_point now) const {
		return {now, now + m_options.request_timeout, now, m_options.retry_initial};
	}

	void retry_later(retry_round &round, clock::time_point now)
	{
		m_jitter ^= m_jitter << 13;
		m_jitter ^= m_jitter >> 7;
		m_jitter ^= m_jitter << 17;
		const auto bucket = static_cast<uint64_t>(round.delay.count() / 4 + 1);
		const auto jitter = milliseconds(static_cast<milliseconds::rep>(m_jitter % bucket));
		round.next = now + (std::min)(m_options.retry_max, round.delay + jitter);
		round.delay = (std::min)(m_options.retry_max, round.delay * 2);
	}

	void drive()
	{
		if( not ready() or storage_pending() )
			return;
		const auto now = clock::now();
		if( m_sync == sync_status::verified and now >= *m_verified + m_options.verification_window )
			change_view([this] { m_sync = sync_status::unverified; });
		const auto drop_count = dropped();
		if( drop_count != m_last_drop )
		{
			m_last_drop = drop_count;
			m_next_poll = now;
			diagnose(make_error_code(errc::queue_full));
		}
		if( m_read_round and now >= m_read_round->deadline )
		{
			if( m_sync == sync_status::initializing )
				change_view([this] { m_sync = sync_status::unverified; });
			finish_refresh(asio::error::timed_out);
		}
		if( not m_read_round and now >= m_next_poll )
		{
			if( ++m_query_sequence == 0 )
			{
				m_session_id = new_session_id();
				++m_query_sequence;
			}
			m_read_round = new_round(now);
		}
		if( m_read_round and now >= m_read_round->next )
		{
			transmit(request_route(transport, binding.authority_id),
				{.kind = message_kind::get, .binding = binding, .replica_id = m_options.replica_id,
					.query = {m_session_id, m_query_sequence}}, m_read_round->deadline);
			retry_later(*m_read_round, now);
		}
		if( m_exchange and now >= m_exchange->deadline )
			finish_commit(unknown());
		if( m_exchange and m_record.pending and now >= m_exchange->next )
		{
			transmit(request_route(transport, binding.authority_id),
				{.kind = message_kind::commit, .binding = binding, .replica_id = m_options.replica_id,
					.edit = *m_record.pending}, m_exchange->deadline);
			retry_later(*m_exchange, now);
		}

		auto wake = m_read_round ? (std::min)(m_read_round->next, m_read_round->deadline) : m_next_poll;
		if( m_exchange )
			wake = (std::min)({wake, m_exchange->next, m_exchange->deadline});
		if( m_sync == sync_status::verified )
			wake = (std::min)(wake, *m_verified + m_options.verification_window);
		m_timer.expires_at(wake);
		m_timer.async_wait([self = std::static_pointer_cast<replica_state>(shared_from_this()),
			generation = ++m_timer_generation](error_code error)
		{
			--self->m_timer_waits;
			if( not error and generation == self->m_timer_generation )
				self->drive();
			if( self->is_stopping() and not self->m_timer_waits )
				asio::post(self->serial, [self] { self->finish_close(); });
		});
		++m_timer_waits;
	}

	void finish_refresh(error_code error)
	{
		m_read_round.reset();
		m_next_poll = clock::now() + m_options.poll_interval;
		for(auto &op : std::exchange(m_refresh_waiters, {}))
			op->finish(op->cancelled ? error_code(asio::error::operation_aborted) : error, snapshot());
	}

	bool merge(const topic_state::snapshot &incoming, optional<clock::time_point> verified = {})
	{
		if( m_head and incoming.state_seq < m_head->state_seq )
			return false;
		if( m_head and (incoming.config_revision < m_head->config_revision or
			(incoming.state_seq == m_head->state_seq and incoming != *m_head)) )
		{
			diagnose(make_error_code(errc::state_protocol_error));
			return false;
		}
		const bool gap = m_head and incoming.state_seq - m_head->state_seq > 1;
		change_view([&, this]
		{
			m_head = incoming;
			if( verified )
			{
				m_verified = verified;
				m_sync = sync_status::verified;
			}
		});
		if( gap and not m_read_round )
			m_next_poll = clock::now();
		return true;
	}

	awaitable<void> receive(const message &value) override
	{
		if( not ready() )
			co_return;
		auto packet = decode_packet(value, transport.max_value_bytes);
		if( not packet )
			co_return diagnose(make_error_code(errc::state_protocol_error));
		if( packet->binding.topic != binding.topic or packet->binding.authority_id != binding.authority_id )
			co_return;
		if( packet->kind == message_kind::changed )
		{
			if( packet->binding == binding and value.address.topic == update_route(transport, binding) )
			{
				merge(*packet->snapshot);
				drive();
			}
			co_return;
		}
		if( packet->replica_id != m_options.replica_id or value.address.topic != reply_route(transport, m_options.replica_id) )
			co_return;
		if( packet->kind == message_kind::snapshot )
			read_reply(*packet);
		else if( packet->kind == message_kind::result )
		{
			if( packet->binding == binding )
			{
				if( packet->snapshot and not merge(*packet->snapshot) and m_head and
					packet->snapshot->state_seq >= m_head->state_seq )
					co_return;
				co_await settle(std::move(packet->result));
				drive();
			}
			else if( packet->binding.generation > binding.generation and
				packet->result.status == commit_status::generation_mismatch )
			{
				change_view([this] { m_sync = sync_status::unverified; });
				co_await settle(std::move(packet->result));
				drive();
			}
		}
	}

	void read_reply(const packet &packet)
	{
		const auto now = clock::now();
		if( not m_read_round or packet.query != std::array{m_session_id, m_query_sequence} or
			now >= m_read_round->deadline )
			return;
		if( packet.binding != binding )
		{
			if( packet.binding.generation < binding.generation )
				return;
			change_view([this] { m_sync = sync_status::unverified; });
			finish_refresh(make_error_code(errc::state_generation_mismatch));
		}
		else if( packet.snapshot and now < m_read_round->started + m_options.verification_window )
		{
			const auto reconnected = m_sync != sync_status::verified;
			if( merge(*packet.snapshot, m_read_round->started) )
			{
				finish_refresh({});
				if( reconnected and m_record.pending and not m_exchange and storage_ok() )
					m_exchange = new_round(now);
			}
		}
		drive();
	}

	bool timers_pending() const noexcept override { return m_timer_waits != 0; }

	void stopped() override
	{
		m_timer.cancel();
		finish_refresh(asio::error::operation_aborted);
		finish_commit(unknown());
		for(auto &entry : std::exchange(m_state_waiters, {}))
			entry.op->finish(asio::error::operation_aborted, snapshot());
		std::lock_guard lock(m_view_mutex);
		m_sync = sync_status::unverified;
		m_observers.clear();
	}

	void fail_open(const std::shared_ptr<request<>> &op, error_code error) {
		close([op, error](error_code) { op->finish(error); });
	}

	replica_options m_options;
	asio::steady_timer m_timer;
	size_t m_timer_waits = 0;
	uint64_t m_timer_generation = 0;
	uint64_t m_session_id;
	uint64_t m_jitter;
	uint64_t m_query_sequence = 0;
	size_t m_last_drop = 0;
	clock::time_point m_next_poll = clock::time_point::min();
	optional<retry_round> m_read_round;
	optional<retry_round> m_exchange;
	std::vector<std::shared_ptr<request<view>>> m_refresh_waiters;
	std::vector<std::shared_ptr<request<commit_result>>> m_commit_waiters;
	std::vector<waiter> m_state_waiters;
	uint64_t m_notified_seq = 0;

	mutable std::mutex m_view_mutex;
	optional<topic_state::snapshot> m_head;
	replica_record m_record;
	optional<draft_value> m_draft;
	optional<clock::time_point> m_verified;
	sync_status m_sync = sync_status::initializing;
	uint64_t m_value_seq = 0;
	replica::observer_id m_last_observer = 0;
	std::map<replica::observer_id, std::shared_ptr<observation>> m_observers;
};

const msgbus::detail::strand_t &get_strand(const replica_state &state) noexcept {
	return state.serial;
}

bool is_closed(const replica_state &state) noexcept {
	return state.is_closed();
}

replica_state_ptr make_replica_state
(const msgbus::detail::domain_state_ptr &owner, binding binding, replica_options options)
{
	return std::make_shared<replica_state>(owner, std::move(binding), std::move(options));
}

void open_replica(const replica_state_ptr &state, asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
{
	post_open(state, cancel, std::move(done));
}

void close_replica(const replica_state_ptr &state, msgbus::detail::completion_t<> done)
{
	if( state )
		state->close(std::move(done));
	else if( done )
		std::move(done)(error_code{});
}

sys_expected<void> set_replica(const replica_state_ptr &state, std::span<const std::byte> value, optional<version> expected)
{
	if( state )
		return state->set(value, expected);
	return sys_unexpected(error_code(asio::error::not_connected));
}

view replica_snapshot(const replica_state_ptr &state)
{
	if( state )
		return state->snapshot();
	return {};
}

sys_expected<void> rollback_replica(const replica_state_ptr &state)
{
	if( state )
		return state->rollback();
	return sys_unexpected(error_code(asio::error::not_connected));
}

replica::observer_id watch_replica(const replica_state_ptr &state,
	replica::value_handler value, replica::snapshot_handler snapshot)
{
	if( state )
		return state->watch(std::move(value), std::move(snapshot));
	return 0;
}

void unwatch_replica(const replica_state_ptr &state, replica::observer_id id)
{
	if( state )
		state->unwatch(id);
}

void commit_replica(replica_state_ptr state, bool retry, asio::cancellation_slot cancel,
	msgbus::detail::completion_t<commit_result> done)
{
	post_request(std::move(state), cancel, std::move(done),
		[retry](auto &current, const auto &op) { return current.start_commit(retry, op); });
}

void refresh_replica(replica_state_ptr state, asio::cancellation_slot cancel, msgbus::detail::completion_t<view> done)
{
	post_request(std::move(state), cancel, std::move(done),
		[](auto &current, const auto &op) { current.refresh(op); });
}

void wait_replica(replica_state_ptr state, optional<version> version, asio::cancellation_slot cancel,
	msgbus::detail::completion_t<view> done)
{
	const auto after = state ? state->value_sequence() : 0;
	post_request(std::move(state), cancel, std::move(done),
		[version, after](auto &current, const auto &op) { current.wait(version, after, op); });
}

} //namespace detail
} //namespace riwo::msgbus::topic_state
