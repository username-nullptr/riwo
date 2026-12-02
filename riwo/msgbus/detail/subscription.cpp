// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/subscription.h>
#include "subscription_state.h"
#include "domain_state.h"
#include "queue.h"

namespace riwo::msgbus::detail
{

const strand_t &get_strand(const subscription_state &state) noexcept
{
	return state.endpoint.serial;
}

bool is_closed(const subscription_state &state) noexcept
{
	return state.endpoint.finished.load();
}

size_t dropped_messages(const subscription_state &state) noexcept
{
	return state.queue->dropped.load();
}

void wait_subscription_registration
(subscription_state &state, asio::cancellation_slot slot, completion_t<> done)
{
	state.wait_registered(slot, std::move(done));
}

void request_close
(const std::weak_ptr<domain_state> &owner, const subscription_state_ptr &subscriber, completion_t<> done)
{
	domain_state::request_close(owner.lock(), subscriber, std::move(done));
}

} //namespace riwo::msgbus::detail
