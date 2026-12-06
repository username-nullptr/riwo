// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifdef _WIN32

#include "library_module.h"

namespace riwo::system
{

error_code library::impl::module::open
(const path_t &path, bool bind_now, lib_dependency_search search, std::string *message)
{
	RIWO_UNUSED(bind_now);
	const DWORD flags = search == lib_dependency_search::library_and_system
		? LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32 : 0;

	m_handle = LoadLibraryExW(path.c_str(), nullptr, flags);
	if( m_handle )
		return {};

	error_code error(static_cast<int>(GetLastError()), system_category());
	if( message )
		*message = error.message();
	return error;
}

error_code library::impl::module::close() noexcept
{
	if( m_handle and not FreeLibrary(m_handle) )
		return {static_cast<int>(GetLastError()), system_category()};

	m_handle = nullptr;
	return {};
}

void *library::impl::module::find(const char *name) const noexcept
{
	return reinterpret_cast<void*>(GetProcAddress(m_handle, name));
}

sys_expected<library::path_t> library::impl::module::path() const
{
	std::wstring result(MAX_PATH, L'\0');
	for(;;)
	{
		const auto length = GetModuleFileNameW(m_handle, result.data(), static_cast<DWORD>(result.size()));
		if( length == 0 )
			return error_code(static_cast<int>(GetLastError()), system_category());

		if( length < result.size() )
		{
			result.resize(length);
			return path_t(std::move(result));
		}
		result.resize(result.size() * 2);
	}
}

} //namespace riwo::system

#endif //_WIN32
