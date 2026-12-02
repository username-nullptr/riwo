// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_LOCAL_H
#define RIWO_MSGBUS_BACKEND_LOCAL_H

#include <riwo/msgbus/backend/interface.h>

namespace riwo::msgbus::local
{

[[nodiscard]] RIWO_MSGBUS_API backend_ptr make_backend();

} //namespace riwo::msgbus::local


#endif //RIWO_MSGBUS_BACKEND_LOCAL_H
