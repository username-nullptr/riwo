// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_GLOBAL_H
#define RIWO_MSGBUS_GLOBAL_H

#include <riwo/core/global.h>
#include <algorithm>

#if RIWO_BUILD_STATIC
# define RIWO_MSGBUS_API
#elif defined(riwo_msgbus_EXPORTS)
# define RIWO_MSGBUS_API RIWO_DECL_EXPORT
#else
# define RIWO_MSGBUS_API RIWO_DECL_IMPORT
#endif

#define RIWO_MSGBUS_VAPI  RIWO_CORE_VAPI
#define RIWO_MSGBUS_TAPI  RIWO_CORE_TAPI

namespace riwo::msgbus {
namespace core_concepts = concepts;
} //namespace concepts


#endif //RIWO_MSGBUS_GLOBAL_H
