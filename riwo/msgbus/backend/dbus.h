// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_DBUS_H
#define RIWO_MSGBUS_BACKEND_DBUS_H

#include <riwo/msgbus/backend/interface.h>

namespace riwo::msgbus::dbus
{

enum class bus_type {
	session, system
};

struct config
{
	bus_type bus = bus_type::session;
	size_t max_payload_bytes = 1024 * 1024;

	// Delay between iterations when the connection has no ready I/O.
	std::chrono::milliseconds poll_interval {5};
};

// Reports compile-time support. Opening a backend also requires a reachable bus.
[[nodiscard]] RIWO_MSGBUS_API bool available() noexcept;

[[nodiscard]] RIWO_MSGBUS_API backend_ptr make_backend(config options = {});

} //namespace riwo::msgbus::dbus


#endif //RIWO_MSGBUS_BACKEND_DBUS_H
