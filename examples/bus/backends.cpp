// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus.h>
#include <riwo/bus/backend/local.h>
#include <riwo/bus/backend/udp.h>

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace
{

namespace rb = riwo::bus;
using namespace std::chrono_literals;

riwo::awaitable<void> run(asio::io_context &io)
{
	rb::domain telemetry(io, "telemetry");
	rb::domain control(io, "control");
	control.set_backend(rb::local::make_backend()).value();
	co_await telemetry.open(riwo::use_awaitable);
	co_await control.open(riwo::use_awaitable);
	auto local = control.publisher("status", {.delivery = rb::reliability::reliable}).value();

	asio::steady_timer arrival(io, 3s);
	bool received = false;
	auto subscriber = telemetry.subscribe("status",
		[&](rb::message value) {
			received = true;
			std::cout << value.address.domain << '/' << value.address.topic << ": " << value.text() << '\n';
			arrival.cancel();
		});
	co_await subscriber.reply(riwo::use_awaitable);
	auto publisher = telemetry.publisher("status").value();
	const auto receipt = co_await publisher.publish("ready", {arrival.expiry()}, riwo::use_awaitable);
	if( receipt.confirmed != rb::acknowledgement::backend_accepted )
		throw std::runtime_error("Expected a backend acknowledgement");

	if( not received )
	{
		riwo::error_code error;
		co_await arrival.async_wait(asio::redirect_error(riwo::use_awaitable, error));
	}
	co_await telemetry.close(riwo::use_awaitable);
	co_await control.close(riwo::use_awaitable);
	if( not received )
		throw std::runtime_error("Timed out waiting for telemetry/status");
}

} //namespace

int main(int argc, const char *argv[])
try {
	const std::string_view transport = argc > 1 ? argv[1] : "local";
	if( argc > 2 or (transport != "local" and transport != "udp") )
	{
		std::cerr << "Usage: backends [local|udp]\n";
		return 2;
	}
	if( transport == "udp" )
		rb::set_default_backend([] { return rb::udp::make_backend(); }).value();

	asio::io_context io;
	auto done = asio::co_spawn(io, run(io), riwo::use_future);
	io.run();
	done.get();
	return 0;
} catch (const std::exception &error) {
	std::cerr << "Bus backends example failed: " << error.what() << '\n';
	return 1;
}
