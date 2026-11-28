// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_SUBSCRIPTION_STATE_H
#define RIWO_BUS_DETAIL_SUBSCRIPTION_STATE_H

#include "endpoint_state.h"

namespace riwo::bus::detail
{

struct queue_state;

class RIWO_DECL_HIDDEN subscription_state final : public endpoint_state
{
public:
	subscription_state(const std::shared_ptr<domain_state> &, std::string, std::shared_ptr<queue_state>);

	void reply(asio::cancellation_slot, completion<>);
	void finish_registration(error_code);

	const std::shared_ptr<queue_state> queue;
	asio::cancellation_signal registration_cancel;

private:
	void when_registered(completion<>);
	void deactivate() override;
	void close_endpoint(std::shared_ptr<domain_state>) override;

	std::optional<error_code> registration_error;
	std::vector<completion<>> reply_waiters;
};

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_SUBSCRIPTION_STATE_H
