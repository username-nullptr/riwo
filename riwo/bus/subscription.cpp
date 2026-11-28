// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/subscription.h>

#include "detail/domain_state.h"
#include "detail/queue.h"
#include "detail/request.h"
#include "detail/subscription_state.h"

namespace riwo::bus::detail
{

subscription_state::subscription_state(const std::shared_ptr<domain_state> &state, std::string topic,
	std::shared_ptr<queue_state> message_queue) :
	endpoint_state(state, std::move(topic)), queue(std::move(message_queue))
{
}

void subscription_state::reply(asio::cancellation_slot slot, completion<> done)
{
	auto op = make_request(std::move(done), serial, slot);
	auto self = std::static_pointer_cast<subscription_state>(shared_from_this());
	asio::post(serial, [self, op = std::move(op)] {
		if( op->cancelled )
			op->finish(asio::error::operation_aborted);
		else
			self->when_registered([op](error_code error) {
				op->finish(op->cancelled ? error_code(asio::error::operation_aborted) : error);
			});
	});
}

void subscription_state::when_registered(completion<> done)
{
	if( registration_error )
		std::move(done)(*registration_error);
	else
		reply_waiters.push_back(std::move(done));
}

void subscription_state::finish_registration(error_code error)
{
	registration_cancel.slot().clear();
	registration_error = error;
	for(auto &waiter : std::exchange(reply_waiters, {}))
		std::move(waiter)(error);
	if( close_started )
		close_endpoint(owner.lock());
}

void subscription_state::deactivate()
{
	queue->stop();
}

void subscription_state::close_endpoint(std::shared_ptr<domain_state> state)
{
	if( not registration_error )
	{
		registration_cancel.emit(asio::cancellation_type::terminal);
		return;
	}
	auto self = std::static_pointer_cast<subscription_state>(shared_from_this());
	auto wait_for_callback = [self, state](error_code error) {
		self->queue->on_idle([self, state, error] {
			asio::post(self->serial, [self, state, error] { self->finish(state, error); });
		});
	};
	if( not *registration_error and state )
		state->unsubscribe(self, std::move(wait_for_callback));
	else
		wait_for_callback({});
}

const strand &get_strand(const subscription_state &state) noexcept
{
	return state.serial;
}

std::size_t dropped_messages(const subscription_state &state) noexcept
{
	return state.queue->dropped.load();
}

void wait_subscription_reply(subscription_state &state, asio::cancellation_slot slot, completion<> done)
{
	state.reply(slot, std::move(done));
}

void request_close(subscription_state &state, completion<> done)
{
	state.close(std::move(done));
}

} //namespace riwo::bus::detail
