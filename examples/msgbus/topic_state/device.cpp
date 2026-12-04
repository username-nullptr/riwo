// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <syncstream>
#include <iostream>

namespace topic_state_example
{

ts::authority open_fan(rb::participant &bus)
{
	ts::authority_options options;
	options.store = ts::make_memory_store();
	options.initial_value = encode_speed(30);

	options.validate = [](std::span<const std::byte> value) -> riwo::error_code
	{
		if( value.size() != 1 or std::to_integer<unsigned>(value.front()) > max_speed )
			return asio::error::invalid_argument;
		return {};
	};
	options.apply = [](ts::version version, std::span<const std::byte> requested)
	{
		// The simulated fan applies the requested speed immediately.
		std::osyncstream(std::cout) << "[fan] revision " << version.revision
			<< " applied " << std::to_integer<unsigned>(requested.front()) << '%' << std::endl;

		return ts::apply_report {ts::apply_status::applied,
			ts::value(requested.begin(), requested.end()), {}};
	};
	ts::authority owner;
	owner.open(bus.domain(), fan, std::move(options));
	return owner;
}

void run_device(rb::participant &bus)
{
	auto owner = open_fan(bus);
	std::osyncstream(std::cout)
		<< "[fan] Authority ready. Press Enter to stop." << std::endl;

	std::cin.get();
	owner.close();
}

} //namespace topic_state_example
