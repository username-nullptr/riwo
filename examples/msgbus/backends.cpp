// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "backends/modules.h"
#include <riwo/msgbus/backend/local.h>
#include <riwo/msgbus/backend/udp.h>
#include <iostream>

namespace
{

namespace rb = telemetry_example::rb;
using namespace asio::experimental::awaitable_operators;

void configure_udp(asio::io_context &io)
{
	// Pick a port for this run. Multicast stays on the sending host.
	using asio::ip::udp;
	udp::socket port(io, udp::endpoint(udp::v4(), 0));

	rb::udp::config config;
	config.port = port.local_endpoint().port();
	config.multicast_hops = 0;

	rb::set_default_backend([config]{
		return rb::udp::make_backend(config);
	}).value();
}

riwo::awaitable<void> run(asio::io_context &io, bool use_udp)
{
	if( use_udp )
		configure_udp(io);

	rb::participant sensor_bus(io, "telemetry");
	riwo::optional<rb::participant> receiver;

	if( use_udp )
		receiver.emplace(io, "telemetry");

	auto &gateway_bus = receiver ?
		*receiver : sensor_bus;

	rb::participant control_bus(io, "control");
	control_bus.set_backend(rb::local::make_backend()).value();

	co_await sensor_bus.open(riwo::use_awaitable);
	if( receiver )
		co_await receiver->open(riwo::use_awaitable);

	co_await control_bus.open(riwo::use_awaitable);

	telemetry_example::panel screen(io);
	telemetry_example::gateway bridge;

	auto alarms = co_await screen.subscribe(control_bus);
	auto readings = co_await bridge.subscribe(gateway_bus, control_bus);

	// Run the periodic publisher and the panel's completion task concurrently.
	// The bus schedules the gateway coroutine as each reading arrives.
	co_await (telemetry_example::send_readings(sensor_bus) and screen.wait());

	co_await readings.close(riwo::use_awaitable);
	if( receiver )
		co_await receiver->close(riwo::use_awaitable);

	co_await sensor_bus.close(riwo::use_awaitable);
	co_await control_bus.close(riwo::use_awaitable);
	bridge.verify();
}

} //namespace

int main(int argc, const char *argv[])
try {
	// docs:begin msgbus.backends.transport
	const std::string_view transport =
		argc > 1 ? argv[1] : "local";

	if( argc > 2 or (transport != "local" and transport != "udp") )
	{
		std::cerr << "Usage: backends [local|udp]\n";
		return 2;
	}
	asio::io_context io;
	auto done = asio::co_spawn(io,
		run(io, transport == "udp"), riwo::use_future
	);
	io.run();
	done.get();
	// docs:end msgbus.backends.transport
	return 0;
}
catch (const std::exception &error)
{
	std::cerr << "Msgbus backends example failed: " << error.what() << '\n';
	return 1;
}
