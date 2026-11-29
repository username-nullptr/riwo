// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/subscription.h>

#include "detail/domain_state.h"
#include "detail/queue.h"
#include "detail/subscription_state.h"

namespace riwo::bus::detail
{

const strand &get_strand(const subscription_state &state) noexcept
{
	return state.endpoint.serial;
}

bool is_closed(const subscription_state &state) noexcept
{
	return state.endpoint.finished.load();
}

std::size_t dropped_messages(const subscription_state &state) noexcept
{
	return state.queue->dropped.load();
}

void wait_subscription_registration(subscription_state &state, asio::cancellation_slot slot, completion<> done)
{
	state.wait_registered(slot, std::move(done));
}

void request_close(const std::weak_ptr<domain_state> &owner, const subscription_ptr &subscriber, completion<> done)
{
	domain_state::request_close(owner.lock(), subscriber, std::move(done));
}

} //namespace riwo::bus::detail
