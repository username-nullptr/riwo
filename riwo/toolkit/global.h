// SPDX-FileCopyrightText: 2025-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TOOLKIT_GLOBAL_H
#define RIWO_TOOLKIT_GLOBAL_H

#include <riwo/core/global.h>

#if RIWO_BUILD_STATIC
# define RIWO_TOOLKIT_API
#elif defined(riwo_toolkit_EXPORTS)
# define RIWO_TOOLKIT_API  RIWO_DECL_EXPORT
#else //riwo_toolkit_EXPORTS
# define RIWO_TOOLKIT_API  RIWO_DECL_IMPORT
#endif //riwo_toolkit_EXPORTS

#define RIWO_TOOLKIT_VAPI
#define RIWO_TOOLKIT_TAPI

namespace riwo::toolkit
{

[[nodiscard]] RIWO_TOOLKIT_API asio::thread_pool &thread_pool() noexcept;

} //namespace riwo::toolkit


#endif //RIWO_TOOLKIT_GLOBAL_H
