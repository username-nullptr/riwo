// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/system/process.h>
#include <iostream>

int main()
{
	// docs:begin system.process.start-read-join
	riwo::system::process child;

#if defined(_WIN32)
	auto started = child.start("cmd.exe", "/C", "echo", "Hello from Riwo");
#elif defined(__ANDROID__)
	auto started = child.start("/system/bin/echo", "Hello from Riwo");
#else //_WIN32
	auto started = child.start("/bin/echo", "Hello from Riwo");
#endif //_WIN32

	if( not started )
	{
		std::cerr << "Failed to start child: "
			<< started.error().message() << '\n';
		return 1;
	}
	try {
		auto output = child.read<std::string>();
		auto exit_code = child.join();

		std::cout << "Child output: " << output;
		std::cout << "Child exit code: " << exit_code << '\n';
		return exit_code;
	}
	catch(const std::exception &exception) {
		std::cerr << "Child-process I/O failed: " << exception.what() << '\n';
	}
	// docs:end system.process.start-read-join
	return 1;
}
