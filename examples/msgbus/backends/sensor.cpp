// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <riwo/core/cxx/exception.h>
#include <iostream>

namespace telemetry_example
{

using namespace std::chrono_literals;

riwo::awaitable<void> send_readings(rb::participant &telemetry)
{
	auto samples = telemetry.publisher(temperature_topic).value();

	asio::steady_timer cadence(co_await asio::this_coro::executor);
	auto deadline = std::chrono::steady_clock::now() + 3s;

	for(const auto temperature : temperatures)
	{
		cadence.expires_after(100ms);
		co_await cadence.async_wait(riwo::use_awaitable);

		std::cout << "[sensor] " << temperature << " C\n";

		std::array payload {static_cast<std::byte>(temperature)};
		auto receipt = co_await samples.publish(payload, {deadline}, riwo::use_awaitable);

		if( receipt.confirmed != rb::acknowledgement::backend_accepted )
			riwo::runtime_error::loc_throw("Expected telemetry backend acknowledgement");
	}
}

} //namespace telemetry_example
