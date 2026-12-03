// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <syncstream>
#include <iostream>

namespace workshop
{

rb::subscription start_fan(rb::participant &bus, asio::any_io_executor worker)
{
	auto state = std::make_shared<rb::publisher>
		(bus.publisher(state_topic, reliable).value());

	return bus.subscribe(command_topic,
		rb::subscribe_options{.executor = worker},
		[state, running = false](const rb::message &request) mutable
		{
			if( request.text() == toggle )
			{
				running = not running;
				const auto status = running ? "running" : "stopped";

				std::osyncstream(std::cout) << "[fan] switched to " << status << '\n';
				state->publish(status);
			}
		},
		riwo::use_sync
	);
}

} //namespace workshop
