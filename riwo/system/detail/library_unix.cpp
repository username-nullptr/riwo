// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if defined(__unix__) || defined(__APPLE__)

#include "library_module.h"
#include <dlfcn.h>

#if defined(__linux__) && !defined(__ANDROID__)
# include <link.h>
#endif //__linux__

namespace riwo::system
{

error_code library::impl::module::open
(const path_t &path, bool bind_now, lib_dependency_search search, std::string *message)
{
	if( search != lib_dependency_search::platform_default )
		return make_system_error_code(std::errc::not_supported);

	m_handle = dlopen(path.c_str(), (bind_now ? RTLD_NOW : RTLD_LAZY) | RTLD_LOCAL);
	if( m_handle )
		return {};

	if( const auto *loader_error = dlerror(); message and loader_error )
		*message = loader_error;

	return make_system_error_code(std::errc::io_error);
}

error_code library::impl::module::close() noexcept
{
	if( m_handle and dlclose(m_handle) != 0 )
		return make_system_error_code(std::errc::io_error);

	m_handle = nullptr;
	return {};
}

void *library::impl::module::find(const char *name) const noexcept
{
	return dlsym(m_handle, name);
}

sys_expected<library::path_t> library::impl::module::path() const
{
#if defined(__linux__) && !defined(__ANDROID__)
	link_map *image = nullptr;

	if( dlinfo(m_handle, RTLD_DI_LINKMAP, &image) != 0 or not image
		or not image->l_name or not *image->l_name )
		return make_system_error_code(std::errc::io_error);
	return path_t(image->l_name);

#else //__linux__
	return make_system_error_code(std::errc::not_supported);
#endif //__linux__
}

} //namespace riwo::system

#endif //__unix__
