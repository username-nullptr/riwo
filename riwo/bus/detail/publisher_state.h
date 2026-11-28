// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_PUBLISHER_STATE_H
#define RIWO_BUS_DETAIL_PUBLISHER_STATE_H

#include <riwo/bus/options.h>

#include "endpoint_state.h"
#include "request.h"
#include <set>

namespace riwo::bus::detail
{

class RIWO_DECL_HIDDEN publisher_state final : public endpoint_state
{
public:
	publisher_state(const std::shared_ptr<domain_state> &, std::string, reliability);
	void publish(message, publish_options, asio::cancellation_slot, completion<publish_receipt>);

private:
	void send(message, publish_options, std::shared_ptr<request<publish_receipt>>);
	void close_endpoint(std::shared_ptr<domain_state>) override;

	const reliability delivery;
	std::set<std::shared_ptr<request<publish_receipt>>> active;
};

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_PUBLISHER_STATE_H
