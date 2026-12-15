// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/logger.h>
#include <iostream>

int main(int argc, const char *argv[])
{
	// docs:begin toolkit.logger.configure
	const std::filesystem::path log_directory = argc > 1 ?
		argv[1] : "./logs";

	riwo::toolkit::logger::config_t config {};
	config.path = log_directory;

	for(const auto name : {"default", "network"})
	{
		auto result = riwo::toolkit::logger::instance(name).set_config(config);
		if( not result )
		{
			std::cerr << "Could not configure logger " << name << ": "
				<< result.error().message() << '\n';
			return 1;
		}
	}

	riwo_toolkit_log_info("Application logger: {}", "ready");
	riwo_toolkit_clog_info("network", "Named logger: request {}", 42);

	std::cout << "Logs are written below " << log_directory << '\n';
	// docs:end toolkit.logger.configure
	return 0;
}
