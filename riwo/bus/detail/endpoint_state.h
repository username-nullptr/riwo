// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_ENDPOINT_STATE_H
#define RIWO_BUS_DETAIL_ENDPOINT_STATE_H

#include <riwo/bus/detail/completion.h>
#include <atomic>

namespace riwo::bus::detail
{

struct RIWO_DECL_HIDDEN endpoint_state
{
	endpoint_state(strand_t executor, std::string name);
	bool begin_close(completion_t<> done);
	void finish(error_code error);

	const strand_t serial;
	const std::string topic;
	std::atomic_bool closing{false};
	bool close_started = false;
	std::atomic_bool finished{false};
	error_code close_error;
	std::vector<completion_t<>> waiters;
};

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_ENDPOINT_STATE_H
