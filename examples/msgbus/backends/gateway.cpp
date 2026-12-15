// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <riwo/core/cxx/exception.h>
#include <iostream>

namespace telemetry_example
{

riwo::awaitable<rb::subscription> gateway::subscribe(rb::participant &telemetry, rb::participant &control)
{
	auto alarm = std::make_shared<rb::publisher>(
		control.publisher(alarm_topic, {.delivery = rb::reliability::reliable}).value()
	);
	co_return co_await telemetry.subscribe(temperature_topic,
	[received = m_received, alarm, alarm_active = false](rb::message sample) mutable -> riwo::awaitable<void>
	{
		auto bytes = sample.bytes();
		if( bytes.size() != 1 )
			riwo::runtime_error::loc_throw("Expected one byte per temperature reading");

		auto temperature = std::to_integer<int>(bytes.front());
		received->push_back(temperature);

		std::cout << "[gateway] " << sample.source.domain << '/' << sample.source.topic
			<< " = " << temperature << " C\n";

		constexpr int alarm_threshold = 30;
		bool active = temperature >= alarm_threshold;

		if( std::exchange(alarm_active, active) != active )
			co_await alarm->publish(active ? "raised" : "cleared", riwo::use_awaitable);
	},
	riwo::use_awaitable);
}

void gateway::verify() const
{
	if( not std::ranges::equal(*m_received, temperatures) )
		riwo::runtime_error::loc_throw("Expected the gateway to receive all temperature readings");
}

} //namespace telemetry_example
