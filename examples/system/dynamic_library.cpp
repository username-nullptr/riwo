// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/core/executable.h>
#include <riwo/core/sys_expected.h>
#include <riwo/system/library.h>
#include <iostream>

namespace
{

[[nodiscard]] std::filesystem::path default_plugin_path()
{
	auto directory = riwo::executable::directory();
	riwo::sys_expected_loc_throw(directory);

#if defined(_WIN32)
	constexpr auto file_name = "dynamic_library_plugin.dll";
#elif defined(__APPLE__)
	constexpr auto file_name = "dynamic_library_plugin.dylib";
#else
	constexpr auto file_name = "dynamic_library_plugin.so";
#endif
	return directory.value() / file_name;
}

}

int main(int argc, const char *argv[])
try {
	// docs:begin system.dynamic-library.load-symbol
	const auto path = argc > 1 ?
		std::filesystem::path(argv[1]) : default_plugin_path();

	riwo::system::library plugin(path);
	riwo::sys_expected_loc_throw(plugin.load());

	auto twice = plugin.interface<int(int)>("riwo_example_twice");
	if( not twice )
	{
		std::cerr << "Plugin symbol was not found\n";
		return 1;
	}
	std::cout << "Plugin path: " << plugin.file_name() << '\n';
	std::cout << "twice(21) = " << (*twice)(21) << '\n';
	// docs:end system.dynamic-library.load-symbol
	return 0;
}
catch(const std::exception &exception)
{
	std::cerr << "Dynamic-library example failed: " << exception.what() << '\n';
	return 1;
}
