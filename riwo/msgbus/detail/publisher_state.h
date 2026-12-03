// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_PUBLISHER_STATE_H
#define RIWO_MSGBUS_DETAIL_PUBLISHER_STATE_H

#include "endpoint_state.h"
#include "request.h"
#include <set>

namespace riwo::msgbus::detail
{

struct RIWO_DECL_HIDDEN publisher_state
{
	publisher_state(strand_t serial, std::string topic, reliability mode) :
		endpoint(std::move(serial), std::move(topic)), delivery(mode) {}

	endpoint_state endpoint;
	const reliability delivery {};

	std::set<std::shared_ptr<request<publish_receipt>>> active {};
};

using publisher_state_ptr = std::shared_ptr<publisher_state>;

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_DETAIL_PUBLISHER_STATE_H
