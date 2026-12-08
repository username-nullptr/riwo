// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_SHM_H
#define RIWO_MSGBUS_BACKEND_SHM_H

#include <riwo/msgbus/backend/interface.h>

namespace riwo::msgbus::shm
{

struct config
{
	// Peers in one domain use matching payload limits and power-of-two queue depths.
	size_t max_payload_bytes = 1024 * 1024;
	size_t queue_messages = 16;

	// Windows also wakes receivers on enqueue when event handles are available.
	std::chrono::milliseconds poll_interval {5};
};

// Reports whether this build has a shared-memory platform implementation.
[[nodiscard]] RIWO_MSGBUS_API bool available() noexcept;

[[nodiscard]] RIWO_MSGBUS_API backend_ptr make_backend(config options = {});

} //namespace riwo::msgbus::shm


#endif //RIWO_MSGBUS_BACKEND_SHM_H
