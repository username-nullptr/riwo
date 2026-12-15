// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <riwo/core/cxx/exception.h>
#include <syncstream>
#include <iostream>

namespace workshop
{

void run_operator(rb::participant &bus, asio::any_io_executor worker)
{
	auto command = bus.publisher(command_topic, reliable).value();
	auto replies = std::make_shared<std::array<std::promise<std::string>, states.size()>>();

	auto feedback = bus.subscribe(state_topic,
		rb::subscribe_options{.executor = worker},
		[replies, next = size_t{0}](const rb::message &update) mutable
		{
			if( next < replies->size() )
				(*replies)[next++].set_value(std::string(update.text()));
		},
		riwo::use_sync
	);
	for(size_t round=0; round<states.size(); round++)
	{
		auto expected = states[round];
		auto status = (*replies)[round].get_future();

		std::osyncstream(std::cout) << "[operator] toggle\n";
		if( command.publish(toggle).confirmed != rb::acknowledgement::subscribers_enqueued )
			riwo::runtime_error::loc_throw("Expected a command queue acknowledgement");

		// Advance the operator task only when the fan publishes its new state.
		if( status.wait_for(timeout) != std::future_status::ready or status.get() != expected )
			riwo::runtime_error::loc_throw("Expected fan state " + std::string(expected));

		std::osyncstream(std::cout) << "[operator] confirmed " << expected << '\n';
	}
	feedback.close();
}

} //namespace workshop
