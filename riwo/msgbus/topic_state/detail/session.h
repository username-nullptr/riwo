// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_SESSION_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_SESSION_H

#include <riwo/msgbus/domain.h>
#include <riwo/msgbus/detail/request.h>
#include <riwo/msgbus/topic_state/store.h>
#include "protocol.h"
#include <deque>

namespace riwo::msgbus::topic_state::detail
{

class session : public std::enable_shared_from_this<session>
{
public:
	session(const msgbus::detail::domain_state_ptr &owner, topic_state::binding binding, transport_options options);
	virtual ~session();

	const msgbus::detail::strand_t serial;
	const std::string domain_name;
	const topic_state::binding binding;
	const transport_options transport;

	[[nodiscard]] bool is_closed() const noexcept { return m_closed.load(); }
	[[nodiscard]] bool is_stopping() const noexcept { return m_stopping.load(); }
	[[nodiscard]] bool ready() const noexcept { return m_ready and not is_stopping(); }
	void close(msgbus::detail::completion_t<> done);

	using task_handler = asio::any_completion_handler<void(std::exception_ptr error)>;
	void enqueue(awaitable<void> work, task_handler done = {});

protected:
	void listen(std::initializer_list<std::string> routes, msgbus::detail::completion_t<> done);
	void transmit(std::string route, packet packet, optional<clock::time_point> deadline = {});
	[[nodiscard]] size_t dropped() const;
	[[nodiscard]] error_code attach(std::shared_ptr<store> record_store);
	[[nodiscard]] awaitable<sys_expected<optional<value>>> load_record();
	[[nodiscard]] awaitable<error_code> save_record(value record);
	[[nodiscard]] bool storage_ok() const noexcept { return not m_storage_failed; }
	[[nodiscard]] bool storage_pending() const noexcept { return m_storage_pending; }
	void diagnose(error_code error) const noexcept;
	void finish_close();

private:
	struct task
	{
		awaitable<void> work;
		task_handler done;
	};

	virtual awaitable<void> receive(const message &value) = 0;
	virtual void stopped() {}
	[[nodiscard]] virtual bool timers_pending() const noexcept { return false; }
	void run_next();
	void retire_writer(const msgbus::detail::publisher_state_ptr &writer);

	std::weak_ptr<msgbus::detail::domain_state> m_owner;
	optional<store::lease> m_store;
	std::deque<task> m_tasks;
	std::vector<msgbus::detail::subscription_state_ptr> m_readers;
	std::map<msgbus::detail::publisher_state_ptr, bool> m_writers;
	std::vector<msgbus::detail::completion_t<>> m_close_waiters;
	size_t m_registering = 0;
	error_code m_registration_error;
	msgbus::detail::completion_t<> m_on_registered;
	std::atomic_bool m_stopping {false};
	std::atomic_bool m_closed {false};
	bool m_ready = false;
	bool m_running = false;
	bool m_storage_failed = false;
	bool m_storage_pending = false;
};

template <typename State>
void post_open(const std::shared_ptr<State> &state, asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
{
	auto op = msgbus::detail::make_request(std::move(done), state->serial, cancel);
	asio::post(state->serial, [state, op]
	{
		state->enqueue(state->open(op), [state, op](std::exception_ptr exception)
		{
			if( exception )
				state->close([op, error = riwo::exception_error(exception)]([[maybe_unused]] error_code close_error) {
					op->finish(error);
				});
		});
	});
}

template <typename State, typename... Values, typename Start>
awaitable<void> run_request(State &state, std::shared_ptr<msgbus::detail::request<Values...>> request, Start start)
{
	if( request->cancelled )
		request->finish(asio::error::operation_aborted, Values{}...);
	else
		co_await start(state, request);
}

template <typename State, typename... Values, typename Start>
void post_request(std::shared_ptr<State> state, asio::cancellation_slot cancel,
	msgbus::detail::completion_t<Values...> done, Start start)
{
	if( not state )
	{
		std::move(done)(asio::error::not_connected, Values{}...);
		return;
	}
	auto request = msgbus::detail::make_request(std::move(done), state->serial, cancel);
	auto serial = state->serial;
	asio::post(serial, [state = std::move(state), request = std::move(request), start = std::move(start)]() mutable
	{
		if constexpr( is_awaitable_v<decltype(start(*state, request))> )
		{
			state->enqueue(run_request(*state, request, std::move(start)), [request](std::exception_ptr exception)
			{
				if( exception )
					request->finish(riwo::exception_error(exception), Values{}...);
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
