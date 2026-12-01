// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_GLOBAL_H
#define RIWO_BUS_GLOBAL_H

#include <riwo/core/global.h>
#include <algorithm>

#if RIWO_BUILD_STATIC
# define RIWO_BUS_API
#elif defined(riwo_bus_EXPORTS)
# define RIWO_BUS_API RIWO_DECL_EXPORT
#else
# define RIWO_BUS_API RIWO_DECL_IMPORT
#endif

#define RIWO_BUS_VAPI  RIWO_CORE_VAPI
#define RIWO_BUS_TAPI  RIWO_CORE_TAPI

namespace riwo::bus {
namespace core_concepts = concepts;
} //namespace concepts


#endif //RIWO_BUS_GLOBAL_H
