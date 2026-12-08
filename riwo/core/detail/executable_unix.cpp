// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if defined(__unix__) || defined(__APPLE__)

#include <riwo/core/executable.h>
#include <unistd.h>
#include <cerrno>

#ifdef __APPLE__
# include <mach-o/dyld.h>
#elif defined(__FreeBSD__)
# include <sys/sysctl.h>
#endif

namespace riwo::executable { namespace
{

[[nodiscard]] error_code sys_error(int value = errno) {
	return { std::error_code(value, std::system_category()) };
}

} //namespace

sys_expected<path_t> path() noexcept
{
#ifdef __APPLE__
	uint32_t size = 0;
	_NSGetExecutablePath(nullptr, &size);

	std::vector<char> buffer(size);
	if( _NSGetExecutablePath(buffer.data(), &size) != 0 )
		return sys_error(EINVAL);

	return path_t(buffer.data());

#elif defined(__FreeBSD__)
	const int query[] {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
	size_t size = 0;

	if( sysctl(query, 4, nullptr, &size, nullptr, 0) != 0 )
		return sys_error();

	if( size == 0 )
		return sys_error(ENOENT);

	std::vector<char> buffer(size);
	if( sysctl(query, 4, buffer.data(), &size, nullptr, 0) != 0 )
		return sys_error();

	if( size == 0 or buffer.front() == '\0' )
		return sys_error(ENOENT);

	return path_t(std::string_view(buffer.data(), size - (buffer[size - 1] == '\0')));

#else //__APPLE__
	std::vector<char> buffer(1024);
	for(;;)
	{
		const auto size = readlink("/proc/self/exe", buffer.data(), buffer.size());
		if( size < 0 )
			return sys_error();

		if( static_cast<size_t>(size) < buffer.size() )
			return path_t(std::string(buffer.data(), static_cast<size_t>(size)));

		buffer.resize(buffer.size() * 2);
	}
#endif //__APPLE__
}

} //namespace riwo::executable

#endif //__unix__ || __APPLE__
