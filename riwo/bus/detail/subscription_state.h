// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_SUBSCRIPTION_STATE_H
#define RIWO_BUS_DETAIL_SUBSCRIPTION_STATE_H

#include "endpoint_state.h"
#include <riwo/core/optional.h>

namespace riwo::bus::detail
{

class queue_state;

struct RIWO_DECL_HIDDEN subscription_state : std::enable_shared_from_this<subscription_state>
{
	subscription_state(strand_t serial, std::string topic, std::shared_ptr<queue_state> inbox) :
		endpoint(std::move(serial), std::move(topic)), queue(std::move(inbox)) {}

	void wait_registered(asio::cancellation_slot slot, completion_t<> done);
	void finish_registration(error_code error);

	endpoint_state endpoint;
	const std::shared_ptr<queue_state> queue;
	asio::cancellation_signal registration_cancel;
	optional<error_code> registration_error;

private:
	void when_registered(completion_t<> done);

	std::vector<completion_t<>> m_registration_waiters;
};

using subscription_state_ptr = std::shared_ptr<subscription_state>;

} //namespace riwo::bus::detail


#endif //RIWO_BUS_DETAIL_SUBSCRIPTION_STATE_H
