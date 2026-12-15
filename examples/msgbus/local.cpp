// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "local/modules.h"
#include <riwo/core/cxx/exception.h>
#include <riwo/core/jthread.h>
#include <iostream>

int main()
try {
	// docs:begin msgbus.local.workflow
	asio::io_context io;
	auto work = asio::make_work_guard(io);

	riwo::jthread runner([&](const riwo::stop_token &stop)
	{
		riwo::stop_callback shutdown(stop, [&] { io.stop(); });
		io.run();
	});
	asio::thread_pool workers(3);

	workshop::rb::participant bus(io, "workshop");
	bus.open();

	auto fan = workshop::start_fan(bus, workers.get_executor());
	auto dashboard = workshop::start_dashboard(bus, workers.get_executor());
	auto audit = workshop::start_audit(bus, workers.get_executor());

	auto controller = std::async(std::launch::async,
		workshop::run_operator, std::ref(bus), workers.get_executor()
	);
	controller.get();

	if( dashboard.done.wait_for(workshop::timeout) != std::future_status::ready or
		audit.done.wait_for(workshop::timeout) != std::future_status::ready )
		riwo::runtime_error::loc_throw("Timed out waiting for dashboard and audit tasks");

	dashboard.done.get();
	audit.done.get();

	bus.close();
	// docs:end msgbus.local.workflow
	return 0;
}
catch (const std::exception &error)
{
	std::cerr << "Local msgbus example failed: " << error.what() << '\n';
	return 1;
}
