// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_DETAIL_LIBRARY_MODULE_H
#define RIWO_SYSTEM_DETAIL_LIBRARY_MODULE_H

#include <riwo/system/library.h>

#ifdef _WIN32
# define WIN32_LEAN_AND_MEAN
# include <Windows.h>
#endif //_WIN32

namespace riwo::system
{

class RIWO_DECL_HIDDEN library::impl::module
{
	RIWO_DISABLE_COPY_MOVE(module)

public:
	module() = default;
	~module();

	[[nodiscard]] error_code open(const path_t &path,
		bool bind_now, lib_dependency_search search, std::string *message
	);
	[[nodiscard]] error_code close() noexcept;

	[[nodiscard]] void *find(const char *name) const noexcept;
	[[nodiscard]] sys_expected<path_t> path() const;

private:
#ifdef _WIN32
	HMODULE m_handle = nullptr;
#else //_WIN32
	void *m_handle = nullptr;
#endif //_WIN32
};

} //namespace riwo::system


#endif //RIWO_SYSTEM_DETAIL_LIBRARY_MODULE_H
