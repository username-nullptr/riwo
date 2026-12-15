// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "topic_state/modules.h"
#include <riwo/msgbus/backend/udp.h>
#include <riwo/core/jthread.h>
#include <iostream>

int main(int argc, const char *argv[])
try {
	// docs:begin msgbus.topic-state.roles
	namespace example = topic_state_example;
	const std::string_view role = argc > 1 ? argv[1] : "local";

	if( not ((argc <= 2 and role == "local") or
		(argc == 2 and role == "device") or (argc == 3 and role == "panel")) )
	{
		std::cerr << "Usage: topic_state [local|device|panel <id>]\n";
		return 2;
	}
	// The bus runs while the main thread waits for terminal input.
	asio::io_context io;
	auto work = asio::make_work_guard(io);

	riwo::jthread runner([&](const riwo::stop_token &stop)
	{
		riwo::stop_callback shutdown(stop, [&] { io.stop(); });
		io.run();
	});
	example::rb::participant bus(io, example::domain_name);

	if( role != "local" )
		bus.set_backend(example::rb::udp::make_backend()).value();
	bus.open();

	if( role == "local" )
		example::run_local_demo(bus);

	else if( role == "device" )
		example::run_device(bus);
	else
		example::run_panel(bus, argv[2]);

	bus.close();
	// docs:end msgbus.topic-state.roles
	return 0;
}
catch (const std::exception &error)
{
	std::cerr << "Msgbus topic_state example failed: " << error.what() << '\n';
	return 1;
}
