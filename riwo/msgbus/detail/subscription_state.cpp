// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "subscription_state.h"
#include "request.h"

namespace riwo::msgbus::detail
{

subscription_state::subscription_state
(strand_t serial, std::string topic, queue_state_ptr inbox) :
	endpoint(std::move(serial), std::move(topic)), queue(std::move(inbox))
{

}

void subscription_state::wait_registered(asio::cancellation_slot slot, completion_t<> done)
{
	auto op = make_request(std::move(done), endpoint.serial, slot);
	asio::post(endpoint.serial, [self = shared_from_this(), op = std::move(op)]
	{
		if( op->cancelled )
			op->finish(asio::error::operation_aborted);
		else
		{
			self->when_registered([op](error_code error) {
				op->finish(op->cancelled ? error_code(asio::error::operation_aborted) : error);
			});
		}
	});
}

void subscription_state::finish_registration(error_code error)
{
	registration_cancel.slot().clear();
	registration_error = error;

	for(auto &waiter : std::exchange(m_registration_waiters, {}))
		std::move(waiter)(error);
}

void subscription_state::when_registered(completion_t<> done)
{
	if( registration_error )
		std::move(done)(*registration_error);
	else
		m_registration_waiters.push_back(std::move(done));
}

} //namespace riwo::msgbus::detail
