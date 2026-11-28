// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_ENDPOINT_STATE_H
#define RIWO_BUS_DETAIL_ENDPOINT_STATE_H

#include <riwo/bus/detail/completion.h>
#include <atomic>

namespace riwo::bus::detail
{

class domain_state;

struct endpoint_state : std::enable_shared_from_this<endpoint_state>
{
	endpoint_state(const std::shared_ptr<domain_state> &, std::string);
	virtual ~endpoint_state() = default;

	void close(completion<> = {});
	void finish(const std::shared_ptr<domain_state> &, error_code);

	virtual void deactivate() {}
	virtual void close_endpoint(std::shared_ptr<domain_state>) = 0;

	const std::weak_ptr<domain_state> owner;
	const strand serial;
	const std::string topic;
	std::atomic_bool closing{false};
	bool close_started = false;
	bool finished = false;
	error_code close_error;
	std::vector<completion<>> waiters;
};

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_ENDPOINT_STATE_H
