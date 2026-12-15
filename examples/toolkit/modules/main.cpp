// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/modules.h>
#include <iostream>

int main(int argc, const char *argv[])
{
	// docs:begin toolkit.modules.lifecycle
	using riwo::toolkit::modules;
	if( argc > 2 or (argc == 2 and std::string_view(argv[1]) != "--fail-api") )
	{
		std::cerr << "Usage: modules [--fail-api]\n";
		return 2;
	}
	std::cout << "Registered module graph:\n"
		<< modules::sprint() << '\n';

	if( auto startup = modules::do_init(argc, argv);
		not startup.failures.empty() or not startup.unregistered.empty() or
		not startup.children.empty() )
	{
		for(const auto &name : startup.failures)
			std::cerr << "Startup failed in " << name << '\n';

		for(const auto &name : startup.unregistered)
			std::cerr << "Missing module " << name << '\n';

		for(const auto &name : startup.children)
			std::cerr << "Dependency blocked " << name << '\n';

		for(const auto &name : startup.rollback_failures)
			std::cerr << "Rollback failed in " << name << '\n';
		return 1;
	}
	std::cout << "All modules initialized\n";

	auto [failures, busy] = modules::do_stop();
	for(const auto &name : failures)
		std::cerr << "Shutdown failed in " << name << '\n';

	if( busy or not failures.empty() )
		return 1;

	std::cout << "All modules stopped\n";
	// docs:end toolkit.modules.lifecycle
	return 0;
}
