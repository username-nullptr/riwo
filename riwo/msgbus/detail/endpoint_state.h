// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_ENDPOINT_STATE_H
#define RIWO_MSGBUS_DETAIL_ENDPOINT_STATE_H

#include <riwo/msgbus/detail/completion.h>

namespace riwo::msgbus::detail
{

struct RIWO_DECL_HIDDEN endpoint_state
{
	const strand_t serial {};
	const std::string topic {};

	std::atomic_bool closing {false};
	bool close_started = false;

	std::atomic_bool finished {false};
	error_code close_error {};

	std::vector<completion_t<>> waiters {};

	endpoint_state(strand_t exec, std::string name);

	bool begin_close(completion_t<> done);
	void finish(error_code error);
};

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_DETAIL_ENDPOINT_STATE_H
