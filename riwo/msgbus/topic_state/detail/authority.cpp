// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/topic_state/authority.h>
#include "session.h"

namespace riwo::msgbus::topic_state::detail
{

using msgbus::detail::request;

class RIWO_DECL_HIDDEN authority_state final : public session
{
public:
	authority_state(const msgbus::detail::domain_state_ptr &owner,
		topic_state::binding target, authority_options options
	) :
		session(owner, std::move(target), options.transport),
		m_options(std::move(options))
	{
		if( m_options.restore_from )
			*m_options.restore_from = normalize_binding(std::move(*m_options.restore_from));
	}

	[[maybe_unused]] [[nodiscard]] awaitable<void> open(std::shared_ptr<request<>> op)
	{
		if( is_stopping() or op->cancelled )
			co_return fail_open(op, asio::error::operation_aborted);

		if( not valid_binding(binding, transport) or not m_options.max_replicas or
			m_options.max_replicas > (std::numeric_limits<uint32_t>::max)() or
			m_options.initial_value.size() > transport.max_value_bytes )
			co_return fail_open(op, make_error_code(errc::invalid_configuration));

		if( m_options.restore_from and (not valid_binding(*m_options.restore_from, transport) or
			m_options.restore_from->topic != binding.topic or
			m_options.restore_from->generation >= binding.generation) )
			co_return fail_open(op, make_error_code(errc::invalid_configuration));

		if( auto error = attach(std::move(m_options.store)) )
			co_return fail_open(op, error);

		if( auto error = co_await restore() )
			co_return fail_open(op, error);

		if( is_stopping() or op->cancelled )
			co_return fail_open(op, asio::error::operation_aborted);

		auto self = std::static_pointer_cast<authority_state>(shared_from_this());
		listen({request_route(transport, binding.authority_id)}, [self, op](error_code error)
		{
			if( error or op->cancelled )
				self->fail_open(op, op->cancelled ? error_code(asio::error::operation_aborted) : error);
			else
			{
				op->finish({});
				self->schedule_apply();
			}
		});
	}

	[[nodiscard]] awaitable<error_code> report(version version, apply_report result)
	{
		if( auto error = available() )
			co_return error;

		const auto &head = m_record.head;
		if( version.generation != binding.generation )
			co_return make_error_code(errc::state_generation_mismatch);

		if( not version.revision or version.revision > head.config_revision or
			result.status > apply_status::failed or result.reason.size() > reason_limit_v or
			(result.actual and result.actual->size() > transport.max_value_bytes) or
			(result.status == apply_status::applied and not result.actual) )
			co_return make_error_code(errc::invalid_configuration);

		if( head.applied_revision and version.revision < *head.applied_revision )
			co_return make_error_code(errc::state_superseded);

		auto next = m_record;
		if( result.status != apply_status::pending )
		{
			next.head.actual = std::move(result.actual);
			next.head.applied_revision = result.status == apply_status::applied ?
				optional(version.revision) : nullopt;
		}
		if( version.revision == head.config_revision )
		{
			next.head.apply_status = result.status;
			next.head.reason = std::move(result.reason);
		}
		if( next.head == head )
			co_return error_code{};

		if( not advance(next.head.state_seq) )
			co_return make_error_code(errc::state_version_unavailable);

		if( auto error = co_await retain(std::move(next)) )
			co_return error;

		broadcast();
		co_return error_code{};
	}

	[[nodiscard]] error_code execute(version version, const std::function<error_code()> &command) const
	{
		if( auto error = available() )
			return error;

		const auto &head = m_record.head;
		if( version.generation != binding.generation )
			return make_error_code(errc::state_generation_mismatch);

		if( version.revision != head.config_revision or head.applied_revision != version.revision or
			head.apply_status != apply_status::applied )
			return make_error_code(errc::state_version_unavailable);

		if( not command )
			return make_error_code(errc::invalid_configuration);
		try {
			return command();
		}
		catch(...) {}
		return make_error_code(errc::callback_failed);
	}

private:
	[[nodiscard]] static bool advance(uint64_t &value)
	{
		if( value == (std::numeric_limits<uint64_t>::max)() )
			return false;
		++value;
		return true;
	}

	void fail_open(const std::shared_ptr<request<>> &op, error_code error) {
		close([op, error](error_code) { op->finish(error); });
	}

	[[nodiscard]] error_code available() const
	{
		if( not is_ready() )
			return asio::error::not_connected;

		return storage_ok() ?
			error_code{} : make_error_code(errc::state_storage_failed);
	}

	[[nodiscard]] awaitable<error_code> restore()
	{
		m_record.head.domain = domain_name;
		m_record.head.binding = binding;

		auto record = co_await load_record();
		if( is_stopping() )
			co_return error_code(asio::error::operation_aborted);

		if( not record )
			co_return record.error();

		if( *record )
		{
			auto saved = decode_authority(**record, m_record.head, transport.max_value_bytes, m_options.max_replicas);
			if( not saved )
				co_return co_await migrate(**record);

			auto &head = saved->head;
			if( head.apply_status == apply_status::unknown and not head.actual and head.reason.empty() )
			{
				m_record = std::move(*saved);
				co_return error_code{};
			}
			if( not advance(head.state_seq) )
				co_return make_error_code(errc::state_version_unavailable);

			head.apply_status = apply_status::unknown;
			head.actual.reset();

			head.applied_revision.reset();
			head.reason.clear();

			co_return co_await retain(std::move(*saved));
		}
		if( m_options.restore_from )
			co_return make_error_code(errc::state_protocol_error);

		m_record.head.config_revision = 1;
		m_record.head.state_seq = 1;

		m_record.head.desired = std::move(m_options.initial_value);
		if( m_options.validate )
		{
			try {
				if( auto error = m_options.validate(m_record.head.desired.bytes()) )
					co_return error;
			}
			catch(...) {
				co_return make_error_code(errc::callback_failed);
			}
		}
		co_return co_await save_record(encode(m_record));
	}

	[[nodiscard]] awaitable<error_code> migrate(std::span<const std::byte> persisted)
	{
		if( not m_options.restore_from )
			co_return make_error_code(errc::state_protocol_error);

		auto source = m_record.head;
		source.binding = *m_options.restore_from;

		auto saved = decode_authority (
			persisted, source, transport.max_value_bytes, m_options.max_replicas
		);
		if( not saved )
			co_return make_error_code(errc::state_protocol_error);

		auto next = m_record;
		next.head.desired = std::move(saved->head.desired);

		next.head.config_revision = 1;
		next.head.state_seq = 1;

		co_return co_await retain(std::move(next));
	}

	[[nodiscard]] awaitable<error_code> retain(authority_record next)
	{
		if( auto error = co_await save_record(encode(next)) )
			co_return error;

		m_record = std::move(next);
		co_return error_code{};
	}

	void reply_packet(const packet &reply)
	{
		auto route = reply_route(transport, reply.replica_id);
		transmit(std::move(route), reply);
	}

	[[nodiscard]] awaitable<receipt> process(const packet &packet)
	{
		receipt receipt {
			.edit = packet.edit,
			.status = commit_status::rejected,
			.revision = 0,
			.reason = {}
		};
		if( packet.binding != binding )
		{
			receipt.status = commit_status::generation_mismatch;
			co_return receipt;
		}
		if( not storage_ok() )
		{
			receipt.status = commit_status::unavailable;
			co_return receipt;
		}
		if( auto previous = m_record.receipts.find(packet.replica_id);
			previous != m_record.receipts.end() )
		{
			if( packet.edit.sequence < previous->second.edit.sequence )
			{
				receipt.status = commit_status::obsolete_operation;
				co_return receipt;
			}
			if( packet.edit.sequence == previous->second.edit.sequence )
			{
				if( packet.edit == previous->second.edit )
					co_return previous->second;

				receipt.status = commit_status::operation_mismatch;
				co_return receipt;
			}
		}
		else if( m_record.receipts.size() >= m_options.max_replicas )
		{
			receipt.status = commit_status::unavailable;
			receipt.reason = "Authority client limit reached";
			co_return receipt;
		}
		try {
			if( m_options.can_write and not m_options.can_write(packet.replica_id) )
				receipt.reason = "Client lacks write permission";
		}
		catch(...) {
			receipt.reason = "Write permission check failed";
		}
		auto next = m_record;
		if( receipt.reason.empty() and packet.edit.base != next.head.config_revision )
			receipt.status = commit_status::conflict;

		else if( receipt.reason.empty() )
		{
			try {
				if( m_options.validate )
				{
					if( auto error = m_options.validate(packet.edit.value.bytes()) )
					{
						receipt.reason = error.message();
						if( receipt.reason.empty() )
							receipt.reason = "Configuration rejected";
					}
				}
			}
			catch(...) {
				receipt.reason = "Configuration validation failed";
			}
			if( receipt.reason.size() > reason_limit_v )
				receipt.reason.resize(reason_limit_v);

			if( receipt.reason.empty() )
			{
				if( next.head.state_seq == (std::numeric_limits<uint64_t>::max)() or
					next.head.config_revision == (std::numeric_limits<uint64_t>::max)() )
					receipt.reason = "Authority version limit reached";
				else
				{
					receipt.revision = ++next.head.config_revision;
					++next.head.state_seq;

					receipt.status = commit_status::committed;
					next.head.desired = packet.edit.value;

					next.head.apply_status = apply_status::pending;
					next.head.reason.clear();
				}
			}
		}
		next.receipts.insert_or_assign(packet.replica_id, receipt);

		if( co_await retain(std::move(next)) )
		{
			receipt.revision = 0;
			receipt.status = commit_status::unavailable;
			receipt.reason.clear();
		}
		co_return receipt;
	}

	[[nodiscard]] awaitable<void> commit(const packet &packet)
	{
		const auto before = m_record.head.config_revision;
		auto receipt = co_await process(packet);

		if( not is_ready() )
			co_return ;

		detail::packet reply {
			.kind = message_kind::result,
			.binding = binding,
			.replica_id = packet.replica_id
		};
		reply.result = {
			.status = receipt.status,
			.operation = packet.edit.sequence,
			.version = {
				.generation = binding.generation,
				.revision = receipt.revision
			},
			.reason = std::move(receipt.reason),
			.snapshot = {}
		};
		if( storage_ok() and packet.binding == binding )
			reply.snapshot = m_record.head;

		reply_packet(reply);
		if( m_record.head.config_revision != before )
		{
			broadcast();
			schedule_apply();
		}
	}

	void broadcast()
	{
		transmit(update_route(transport, binding), {
			.kind = message_kind::changed,
			.binding = binding,
			.snapshot = m_record.head
		});
	}

	void schedule_apply()
	{
		if( not m_options.apply or std::exchange(m_apply_scheduled, true) )
			return ;

		asio::post(serial, [weak = weak_from_this()]
		{
			if( auto locked = weak.lock(); locked and locked->is_ready() )
				locked->enqueue(dynamic_cast<authority_state&>(*locked).apply());
		});
	}

	[[nodiscard]] awaitable<void> apply()
	{
		m_apply_scheduled = false;
		if( available() )
			co_return ;

		const auto version = m_record.head.version();
		const auto desired = m_record.head.desired;
		apply_report outcome {};
		try {
			outcome = co_await m_options.apply(version, desired.bytes());
		}
		catch(...)
		{
			outcome = {
				.status = apply_status::failed,
				.actual = {},
				.reason = "Device callback failed"
			};
		}
		if( is_stopping() )
			co_return ;

		if( auto error = co_await report(version, std::move(outcome)) )
		{
			diagnose(error);
			if( not is_ready() or not storage_ok() )
				co_return ;

			(void)co_await report(version, {
				.status = apply_status::unknown,
				.actual = {},
				.reason = "Invalid device report"
			});
		}
	}

private:
	[[nodiscard]] awaitable<void> receive(const message &value) override
	{
		if( not is_ready() )
			co_return ;

		auto packet = decode_packet(value, transport.max_value_bytes);
		if( not packet or
			(packet->kind != message_kind::get and packet->kind != message_kind::commit) )
			co_return diagnose(make_error_code(errc::state_protocol_error));

		if( packet->binding.topic != binding.topic or packet->binding.authority_id != binding.authority_id )
			co_return ;

		if( packet->kind == message_kind::get )
		{
			detail::packet reply {
				.kind = message_kind::snapshot,
				.binding = binding,
				.replica_id = packet->replica_id,
				.query = packet->query
			};
			if( packet->binding == binding and storage_ok() )
				reply.snapshot = m_record.head;

			reply_packet(reply);
		}
		else
			co_await commit(*packet);
	}

private:
	authority_options m_options {};
	authority_record m_record {};
	bool m_apply_scheduled = false;
};

const msgbus::detail::strand_t &get_strand(const authority_state &state) noexcept
{
	return state.serial;
}

bool is_closed(const authority_state &state) noexcept
{
	return state.is_closed();
}

authority_state_ptr make_authority_state
(const msgbus::detail::domain_state_ptr &owner, binding binding, authority_options options)
{
	return std::make_shared<authority_state>(owner, std::move(binding), std::move(options));
}

void open_authority
(const authority_state_ptr &state, asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
{
	post_open(state, cancel, std::move(done));
}

void close_authority(const authority_state_ptr &state, msgbus::detail::completion_t<> done)
{
	if( state )
		state->close(std::move(done));

	else if( done )
		std::move(done)(error_code{});
}

void report_authority(authority_state_ptr state, version version, apply_report result,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
{
	post_request(std::move(state), cancel, std::move(done),
	[version, result = std::move(result)](auto &current, const auto &op) mutable -> awaitable<void> {
		op->finish(co_await current.report(version, std::move(result)));
	});
}

void execute_authority(authority_state_ptr state, version version, std::function<error_code()> command,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
{
	post_request(std::move(state), cancel, std::move(done),
	[version, command = std::move(command)](auto &current, const auto &op) -> awaitable<void>
	{
		op->finish(current.execute(version, command));
		co_return ;
	});
}

} //namespace riwo::msgbus::topic_state::detail
