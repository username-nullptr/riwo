// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <syncstream>
#include <iostream>

namespace workshop
{

observer start_audit(rb::participant &bus, asio::any_io_executor worker)
{
	auto done = std::make_shared<std::promise<void>>();

	auto subscription = bus.subscribe("*",
		rb::subscribe_options{.executor = worker},
		[done, logged = size_t{0}](const rb::message &event) mutable
		{
			std::osyncstream(std::cout) << "[audit] " << event.address.domain << '/'
				<< event.address.topic << " = " << event.text() << '\n';

			if( ++logged == 2 * states.size() )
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
