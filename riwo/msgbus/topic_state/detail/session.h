// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_SESSION_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_SESSION_H

#include <riwo/msgbus/domain.h>
#include <riwo/msgbus/topic_state/store.h>

#include <riwo/msgbus/detail/request.h>
#include "protocol.h"

namespace riwo::msgbus::topic_state::detail
{

class RIWO_DECL_HIDDEN session : public std::enable_shared_from_this<session>
{
	RIWO_DISABLE_COPY_MOVE(session);

public:
	session(const msgbus::detail::domain_state_ptr &owner,
		topic_state::binding binding, transport_options options
	);
	virtual ~session() = 0;

public:
	using task_handler = asio::any_completion_handler<void(std::exception_ptr error)>;
	void enqueue(awaitable<void> work, task_handler done = {});

	// Keep the coroutine frame hidden along with the state and request types.
	template <typename State, typename... Values, typename Start>
	[[nodiscard]] static awaitable<void> run_request(State &state,
		std::shared_ptr<msgbus::detail::request<Values...>> request, Start start
	);
	void close(msgbus::detail::completion_t<> done);

	[[nodiscard]] bool is_closed() const noexcept;
	[[nodiscard]] bool is_stopping() const noexcept;
	[[nodiscard]] bool is_ready() const noexcept;

public:
	const msgbus::detail::strand_t serial {};
	const std::string domain_name {};

	const topic_state::binding binding {};
	const transport_options transport {};

protected:
	[[nodiscard]] static topic_state::binding normalize_binding(topic_state::binding target);
	void listen(std::initializer_list<std::string> routes, msgbus::detail::completion_t<> done);
	void transmit(std::string route, const packet &packet, optional<clock_t::time_point> deadline = {});

	[[nodiscard]] size_t dropped() const;
	[[nodiscard]] error_code attach(std::shared_ptr<store> record_store);

	[[nodiscard]] awaitable<sys_expected<optional<store::record_type>>> load_record();
	[[nodiscard]] awaitable<error_code> save_record(store::record_type record);

	[[nodiscard]] bool storage_ok() const noexcept;
	[[nodiscard]] bool storage_pending() const noexcept;

	void diagnose(error_code error) const noexcept;
	void finish_close();

private:
	struct task
	{
		awaitable<void> work;
		task_handler done;
	};
	void retire_writer(const msgbus::detail::publisher_state_ptr &writer);

	virtual awaitable<void> receive(const message &value) = 0;
	virtual void stopped();

	[[nodiscard]] virtual bool has_pending_work() const noexcept;
	void run_next();

private:
	std::weak_ptr<msgbus::detail::domain_state> m_owner {};
	optional<store::lease> m_store {};
	std::deque<task> m_tasks {};

	std::vector<msgbus::detail::subscription_state_ptr> m_readers {};
	std::map<msgbus::detail::publisher_state_ptr, bool> m_writers {};
	std::vector<msgbus::detail::completion_t<>> m_close_waiters {};

	size_t m_registering = 0;
	error_code m_registration_error {};

	msgbus::detail::completion_t<> m_on_registered {};
	std::atomic_bool m_stopping {false};
	std::atomic_bool m_closed {false};

	bool m_ready = false;
	bool m_running = false;

	bool m_storage_failed = false;
	bool m_storage_pending = false;
};

template <typename State>
RIWO_MSGBUS_TAPI void post_open
(const std::shared_ptr<State> &state, asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
{
	auto op = std::make_shared<msgbus::detail::request<>>(std::move(done));
	op->cancel_wait = [state, weak = std::weak_ptr(op)]
	{
		if( auto opening = weak.lock() )
		{
			state->close([opening](error_code) {
				opening->finish(asio::error::operation_aborted);
			});
		}
	};
	msgbus::detail::connect_cancel(op, state->serial, cancel);
	asio::post(state->serial, [state, op]
	{
		state->enqueue(state->open(op), [state, op](const std::exception_ptr &exception)
		{
			if( not exception )
				return ;

			state->close([op, error = exception_error(exception)](error_code) {
				op->finish(error);
			});
		});
	});
}

template <typename State, typename... Values, typename Start>
[[nodiscard]] RIWO_MSGBUS_TAPI awaitable<void> session::run_request(State &state,
	std::shared_ptr<msgbus::detail::request<Values...>> request, Start start)
{
	if( request->cancelled )
		request->finish(asio::error::operation_aborted, Values{}...);
	else
		co_await start(state, request);
}

template <typename State, typename... Values, typename Start>
RIWO_MSGBUS_TAPI void post_request(std::shared_ptr<State> state, asio::cancellation_slot cancel,
	msgbus::detail::completion_t<Values...> done, Start start)
{
	if( not state )
	{
		std::move(done)(asio::error::not_connected, Values{}...);
		return;
	}
	auto request = msgbus::detail::make_request(std::move(done), state->serial, cancel);
	auto serial = state->serial;

	asio::post(serial,
	[state = std::move(state), request = std::move(request), start = std::move(start)]() mutable
	{
		if constexpr( is_awaitable_v<decltype(start(*state, request))> )
		{
			state->enqueue(session::run_request(*state, request, std::move(start)),
			[request](const std::exception_ptr &exception)
			{
				if( exception )
					request->finish(exception_error(exception), Values{}...);
			});
		}
		else if( request->cancelled )
			request->finish(asio::error::operation_aborted, Values{}...);
		else
			start(*state, request);
	});
}

} //namespace riwo::msgbus::topic_state::detail


#endif //RIWO_MSGBUS_TOPIC_STATE_DETAIL_SESSION_H
