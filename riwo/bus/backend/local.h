// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_BACKEND_LOCAL_H
#define RIWO_BUS_BACKEND_LOCAL_H

#include <riwo/bus/backend/interface.h>

namespace riwo::bus::local
{

[[nodiscard]] RIWO_BUS_API std::unique_ptr<backend> make_backend();

} //namespace riwo::bus::local

#endif //RIWO_BUS_BACKEND_LOCAL_H
