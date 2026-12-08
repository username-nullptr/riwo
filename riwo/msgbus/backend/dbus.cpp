// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "dbus.h"

#ifndef RIWO_MSGBUS_HAS_DBUS

namespace riwo::msgbus::dbus
{

bool available() noexcept
{
	return false;
}

backend_ptr make_backend(config)
{
	return {};
}

} //namespace riwo::msgbus::dbus


#endif //RIWO_MSGBUS_HAS_DBUS
