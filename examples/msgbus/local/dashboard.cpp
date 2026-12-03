// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <syncstream>
#include <iostream>

namespace workshop
{

observer start_dashboard(rb::participant &bus, asio::any_io_executor worker)
{
	auto done = std::make_shared<std::promise<void>>();

	auto subscription = bus.subscribe(state_topic,
		rb::subscribe_options{.executor = worker},
		[done, displayed = size_t{0}](const rb::message &update) mutable
		{
			std::osyncstream(std::cout) << "[dashboard] fan is " << update.text() << '\n';
			if( ++displayed == states.size() )
				done->set_value();
		},
		riwo::use_sync
	);
	return {
		.subscription = std::move(subscription),
		.done = done->get_future()
	};
}

} //namespace workshop
