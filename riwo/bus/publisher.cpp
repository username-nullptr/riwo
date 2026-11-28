// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/publisher.h>

#include "detail/domain_state.h"
#include "detail/publisher_state.h"

namespace riwo::bus::detail
{

publisher_state::publisher_state(const std::shared_ptr<domain_state> &state,
	std::string name, reliability value) :
	endpoint_state(state, std::move(name)), delivery(value)
{
}

void publisher_state::publish(message value, publish_options options, asio::cancellation_slot slot,
	completion<publish_receipt> done)
{
	if( not options.deadline and delivery == reliability::reliable )
		options.deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
	auto op = make_request(std::move(done), serial, slot);
	auto self = std::static_pointer_cast<publisher_state>(shared_from_this());
	asio::post(serial, [self = std::move(self), value = std::move(value), options, op = std::move(op)]() mutable {
		self->send(std::move(value), options, std::move(op));
	});
}

void publisher_state::send(message value, publish_options options, std::shared_ptr<request<publish_receipt>> op)
{
	auto state = owner.lock();
	error_code error;
	if( not state or closing or op->cancelled )
		error = asio::error::operation_aborted;
	else
		error = state->prepare_publish(value, topic, options);
	if( error )
	{
		op->finish(error, {});
		return;
	}

	const auto id = value.id;
	op->cancel_wait = {};
	active.insert(op);
	auto self = std::static_pointer_cast<publisher_state>(shared_from_this());
	state->async_publish(std::move(value), delivery, options,
		asio::bind_cancellation_slot(op->signal.slot(),
			[self, state, op, id](error_code outcome, acknowledgement confirmed) {
				asio::post(self->serial, [self, state, op, id, outcome, confirmed] {
					self->active.erase(op);
					op->finish(outcome, outcome ? publish_receipt{} : publish_receipt{id, confirmed});
					if( self->close_started and self->active.empty() )
						self->finish(state, {});
				});
			}));
}

void publisher_state::close_endpoint(std::shared_ptr<domain_state> state)
{
	if( active.empty() )
	{
		finish(state, {});
		return;
	}
	for(const auto &op : active)
		op->cancel();
}

const strand &get_strand(const publisher_state &state) noexcept
{
	return state.serial;
}

void start_publish(publisher_state &state, message value, publish_options options, asio::cancellation_slot slot,
	completion<publish_receipt> done)
{
	state.publish(std::move(value), options, slot, std::move(done));
}

void request_close(publisher_state &state, completion<> done)
{
	state.close(std::move(done));
}

} //namespace riwo::bus::detail
