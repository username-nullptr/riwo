// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_DETAIL_FILESYSTEM_WATCHER_H
#define RIWO_SYSTEM_DETAIL_FILESYSTEM_WATCHER_H

#include <riwo/core/asio/buffer.h>
#include <condition_variable>

namespace riwo::system { namespace detail
{

enum class watch_mode {
	file, directory, recursive, remove
};
struct watch_set;

[[nodiscard]] RIWO_SYSTEM_API
std::shared_ptr<watch_set> make_watch_set(const asio::any_io_executor &exec);

[[nodiscard]] RIWO_SYSTEM_API
sys_expected<> configure_watch(watch_set &set, const std::filesystem::path &input, watch_mode mode);

[[nodiscard]] RIWO_SYSTEM_API
sys_expected<std::vector<filesystem_change>> collect_changes(watch_set &set);

RIWO_SYSTEM_API void arm_watch(watch_set &set, std::function<void()> notify);
RIWO_SYSTEM_API void disarm_watch(watch_set &set) noexcept;

[[nodiscard]] RIWO_SYSTEM_API bool watch_ready(watch_set &set) noexcept;

template <concepts::time_p Time>
[[nodiscard]] RIWO_SYSTEM_TAPI
std::chrono::steady_clock::time_point watcher_deadline(const Time &timeout)
{
	using std::chrono::steady_clock;
	using duration_t = std::chrono::duration<long double>;

	auto now = steady_clock::now();
	constexpr auto latest = steady_clock::time_point::max();

	duration_t remaining;
	if constexpr( concepts::duration_p<Time> )
	{
		if( timeout == Time::zero() )
			return latest;
		remaining = timeout;
	}
	else if constexpr( std::same_as<typename Time::clock,steady_clock> )
	{
		remaining = duration_t(timeout.time_since_epoch()) -
			duration_t(now.time_since_epoch());
	}
	else
	{
		remaining = duration_t(timeout.time_since_epoch()) -
			duration_t(Time::clock::now().time_since_epoch());
	}
	if( not (remaining > duration_t::zero()) )
		return now;

	else if( remaining >= latest - now )
		return latest;

	return now + std::chrono::ceil<steady_clock::duration>(remaining);
}

} //namespace detail

template <concepts::exec Exec>
class RIWO_SYSTEM_TAPI basic_filesystem_watcher<Exec>::impl
{
public:
	using clock_t = std::chrono::steady_clock;
	using interval_t = clock_t::duration;

	struct pending_wait
	{
		uint64_t generation = 0;
		bool asynchronous = false;
	};

	struct wait_guard
	{
		impl &state;

		~wait_guard()
		{
			std::lock_guard lock(state.mutex);
			state.active_wait.reset();
		}
	};

	impl(const executor_t &executor, interval_t poll_interval) :
		timer(asio::make_strand(executor)), interval(poll_interval),
		paths(detail::make_watch_set(timer.get_executor())) {}

	[[nodiscard]] static sys_expected<> configure
	(const std::shared_ptr<impl> &self, const path_t &path, detail::watch_mode mode)
	{
		if( not self )
			return sys_unexpected(make_system_error_code(std::errc::invalid_argument));

		std::lock_guard lock(self->mutex);
		if( auto result = detail::configure_watch(*self->paths, path, mode); not result )
			return result;

		if( self->active_wait and not self->changed )
		{
			self->changed = true;
			if( self->active_wait->asynchronous )
			{
				asio::post(self->timer.get_executor(), [self] {
					self->timer.cancel();
				});
			}
			else
				self->wake.notify_one();
		}
		return {};
	}

public:
	static void cancel_wait(std::shared_ptr<impl> self, bool closing) noexcept
	{
		if( not self )
			return ;

		bool cancel_timer;
		{
			std::lock_guard lock(self->mutex);
			++self->generation;
			self->closed |= closing;
			cancel_timer = self->active_wait and self->active_wait->asynchronous;
		}
		self->wake.notify_all();
		if( not cancel_timer )
			return ;
		try {
			auto strand = self->timer.get_executor();
			asio::dispatch(strand, [state = std::move(self)]
			{
				std::lock_guard lock(state->mutex);
				if( state->active_wait and state->active_wait->asynchronous and
					state->cancelled(state->active_wait->generation) )
					state->timer.cancel();
			});
		}
		catch(...) {}
	}

	[[nodiscard]] uint64_t get_generation() noexcept
	{
		std::lock_guard lock(mutex);
		return generation;
	}

	[[nodiscard]] sys_expected<changes_t> wait_sync(clock_t::time_point deadline) noexcept
	try {
		auto ticket = get_generation();
		if( auto error = begin_wait(ticket, false) )
			return sys_unexpected(error);

		wait_guard guard {*this};
		auto changes = poll(ticket);

		while( changes and changes->empty() )
		{
			auto check = std::min(deadline, next_poll(clock_t::now()));
			std::unique_lock lock(mutex);

			while( not changed and not cancelled(ticket) and not detail::watch_ready(*paths) )
			{
				auto now = clock_t::now();
				if( now >= check )
					break;

				// Synchronous callers need no running Asio context. Probe only the
				// native signal between full fallback scans, never the file tree.
				wake.wait_until(lock, std::min(check, now + milliseconds(16)));
			}
			lock.unlock();
			changes = poll(ticket);

			if( changes and changes->empty() and clock_t::now() >= deadline )
				return sys_unexpected(make_system_error_code(std::errc::timed_out));
		}
		return changes;
	}
	catch(...) {
		return sys_unexpected(exception_error(std::current_exception()));
	}

	// The coroutine frame owns the state from creation through completion.
	[[nodiscard]] static awaitable<sys_expected<changes_t>>
	co_wait(std::shared_ptr<impl> self, uint64_t ticket)
	{
		if( not self )
			co_return sys_unexpected(make_system_error_code(std::errc::invalid_argument));

		auto &state = *self;
		if( auto error = state.begin_wait(ticket, true) )
			co_return sys_unexpected(error);

		wait_guard guard {state};
		auto cancellation = co_await asio::this_coro::cancellation_state;
		auto changes = state.poll(ticket, cancellation);

		while( changes and changes->empty() )
		{
			state.timer.expires_at(state.next_poll(clock_t::now()));
			error_code error {};

			// Both completions run on the strand. A native notification or a
			// registration change interrupts the fallback timer for an early scan.
			detail::arm_watch(*state.paths, [weak = std::weak_ptr<impl>(self)]
			{
				if( auto active = weak.lock() )
					active->timer.cancel();
			});
			co_await state.timer.async_wait(asio::redirect_error(use_awaitable, error));
			detail::disarm_watch(*state.paths);

			if( error and error != asio::error::operation_aborted )
				co_return sys_unexpected(error);

			changes = state.poll(ticket, cancellation);
		}
		co_return changes;
	}

	template <bool Timed, typename Token>
	[[nodiscard]] static auto wait_async
	(std::shared_ptr<impl> self, Token &&token, std::chrono::nanoseconds timeout = {})
	{
		using token_t = std::remove_cvref_t<Token>;
		token_t completion_token(std::forward<Token>(token));

		return asio::async_initiate<token_t,void(error_code,changes_t)>(
		[self = std::move(self), timeout](auto handler) mutable
		{
			// Lazy tokens become pending only when they are actually initiated.
			auto ticket = self ? self->get_generation() : 0;
			auto exec = self ? asio::any_io_executor(self->timer.get_executor()) :
				asio::any_io_executor(asio::system_executor{});

			riwo::detail::initiate_expected<Timed,changes_t>(exec,
			[self = std::move(self), ticket]() mutable {
				return co_wait(std::move(self), ticket);
			},
			timeout, std::move(handler));
		},
		completion_token);
	}

public:
	// Call with mutex held.
	[[nodiscard]] bool cancelled(uint64_t ticket) const noexcept {
		return closed or generation != ticket;
	}

	[[nodiscard]] error_code begin_wait(uint64_t ticket, bool asynchronous)
	{
		std::lock_guard lock(mutex);
		if( cancelled(ticket) )
			return make_error_code(asio::error::operation_aborted);

		if( active_wait )
			return make_system_error_code(std::errc::device_or_resource_busy);

		active_wait = pending_wait {
			.generation = ticket, .asynchronous = asynchronous
		};
		return {};
	}

	[[nodiscard]] clock_t::time_point next_poll(clock_t::time_point now) const noexcept {
		return now + std::min(interval, clock_t::time_point::max() - now);
	}

	[[nodiscard]] sys_expected<changes_t> poll
	(uint64_t ticket, const asio::cancellation_state &cancellation = {})
	{
		std::lock_guard lock(mutex);
		if( cancelled(ticket) or cancellation.cancelled() != asio::cancellation_type::none )
			return sys_unexpected(make_error_code(asio::error::operation_aborted));

		changed = false;
		return detail::collect_changes(*paths);
	}

public:
	asio::basic_waitable_timer <
		clock_t, asio::wait_traits<clock_t>, asio::strand<executor_t>
	> timer;

	interval_t interval {};

	std::shared_ptr<detail::watch_set> paths;
	bool changed = false;
	std::mutex mutex {};

	std::condition_variable wake {};
	optional<pending_wait> active_wait {};

	uint64_t generation = 0;
	bool closed = false;
};

template <concepts::exec Exec>
auto basic_filesystem_watcher<Exec>::operator=(basic_filesystem_watcher &&other)
	noexcept -> basic_filesystem_watcher&
{
	if( this != &other )
	{
		impl::cancel_wait(m_impl, true);
		m_impl = std::move(other.m_impl);
	}
	return *this;
}

template <concepts::exec Exec>
basic_filesystem_watcher<Exec>::~basic_filesystem_watcher()
{
	impl::cancel_wait(m_impl, true);
}

template <concepts::exec Exec>
template <concepts::sched Scheduler, typename Rep, typename Period>
auto basic_filesystem_watcher<Exec>::open
(Scheduler &&scheduler, const duration<Rep,Period> &interval) -> sys_expected<basic_filesystem_watcher>
	requires concepts::match_sched<Scheduler,executor_t>
{
	using interval_t = std::chrono::steady_clock::duration;

	executor_t executor(get_executor_helper(std::forward<Scheduler>(scheduler)));
	auto invalid = make_system_error_code(std::errc::invalid_argument);

	if constexpr( requires { static_cast<bool>(executor); } )
	{
		if( not static_cast<bool>(executor) )
			return sys_unexpected(invalid);
	}
	duration<long double,interval_t::period> ticks = interval;
	if( not (ticks > interval_t::zero() and ticks <= interval_t::max()) )
		return sys_unexpected(invalid);

	// The floating-point representation of max() may round past the integer range.
	auto poll_interval = ticks == interval_t::max() ?
		interval_t::max() : std::chrono::ceil<interval_t>(ticks);

	basic_filesystem_watcher watcher;
	watcher.m_impl = std::make_shared<impl>(executor, poll_interval);
	return watcher;
}

template <concepts::exec Exec>
template <typename Rep, typename Period>
auto basic_filesystem_watcher<Exec>::open
(const duration<Rep,Period> &interval) -> sys_expected<basic_filesystem_watcher>
	requires concepts::match_sched<io_executor_t,executor_t>
{
	return open(riwo::get_executor(), interval);
}

template <concepts::exec Exec>
sys_expected<> basic_filesystem_watcher<Exec>::add_file(const path_t &path)
{
	return impl::configure(m_impl, path, detail::watch_mode::file);
}

template <concepts::exec Exec>
sys_expected<> basic_filesystem_watcher<Exec>::add_directory(const path_t &path, bool recursive)
{
	return impl::configure(m_impl, path, recursive ?
		detail::watch_mode::recursive : detail::watch_mode::directory);
}

template <concepts::exec Exec>
sys_expected<> basic_filesystem_watcher<Exec>::remove(const path_t &path)
{
	return impl::configure(m_impl, path, detail::watch_mode::remove);
}

template <concepts::exec Exec>
auto basic_filesystem_watcher<Exec>::get_executor() const
	noexcept(concepts::match_def_exec<executor_t>) -> executor_t
{
	if( m_impl )
		return m_impl->timer.get_executor().get_inner_executor();

	if constexpr( std::same_as<executor_t,asio::any_io_executor> )
		return {};

	else if constexpr( concepts::match_def_exec<executor_t> )
		return executor_t(riwo::get_executor());
	else
		throw system_error(make_system_error_code(std::errc::invalid_argument));
}

template <concepts::exec Exec>
template <typename Token>
auto basic_filesystem_watcher<Exec>::wait(Token &&token) requires
	concepts::tf_opt_token<Token,error_code,changes_t> or concepts::time_p<Token>
{
	if constexpr( is_error_code_token_v<Token> or is_sync_opt_token_v<Token> or concepts::time_p<Token> )
	{
		auto state = m_impl;
		auto deadline = std::chrono::steady_clock::time_point::max();

		if constexpr( concepts::time_p<Token> )
			deadline = detail::watcher_deadline(token);

		auto result = state ? state->wait_sync(deadline) : sys_expected<changes_t>(
			sys_unexpected(make_system_error_code(std::errc::invalid_argument))
		);
		if constexpr( is_error_code_token_v<Token> )
			return expected_value_or_error(std::move(result), token);

		else if constexpr( concepts::as_expected_p<Token> )
		{
			riwo::detail::canonicalize_expected(result);
			return result;
		}
		else if constexpr( concepts::as_tuple_p<Token> )
		{
			error_code error {};
			auto changes = expected_value_or_error(std::move(result), error);
			return std::tuple(error, std::move(changes));
		}
		else
			return expected_value_or_throw(std::move(result));
	}
	else if constexpr( is_redirect_time_v<std::remove_cvref_t<Token>> )
	{
		auto timed = std::forward<Token>(token);
		return impl::template wait_async<true>(m_impl, std::move(timed.token), timed.time);
	}
	else
		return impl::template wait_async<false>(m_impl, std::forward<Token>(token));
}

template <concepts::exec Exec>
void basic_filesystem_watcher<Exec>::cancel() noexcept
{
	impl::cancel_wait(m_impl, false);
}

} //namespace riwo::system


#endif //RIWO_SYSTEM_DETAIL_FILESYSTEM_WATCHER_H
