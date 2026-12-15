// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus.h>
#include <iostream>

namespace
{

// docs:begin msgbus.publish-subscribe.flow
namespace rb = riwo::msgbus;

[[nodiscard]] riwo::awaitable<void> run(asio::io_context &io)
{
	asio::io_context callbacks;

	rb::participant default_bus(io);
	rb::participant control_bus(io, "control");

	co_await default_bus.open(riwo::use_awaitable);
	co_await control_bus.open(riwo::use_awaitable);

	rb::set_domain(default_bus);
	rb::set_domain(control_bus);

	const rb::address default_status {
		.topic = "device/status"
	};
	const rb::address control_status {
		.domain = "control", .topic = "device/status"
	};
	const rb::subscribe_options options {
		.executor = callbacks.get_executor()
	};
	const auto print = [](const rb::message &value)
	{
		std::cout << value.source.domain << '/' << value.source.topic
			<< " = " << value.text() << '\n';
	};
	// Wait for registration before publishing. Omitting the address selects all default-domain topics.
	auto all = co_await rb::subscribe(options, print, riwo::use_awaitable);
	auto status = co_await rb::subscribe(control_status, options, print, riwo::use_awaitable);

	co_await rb::publish(default_status, "ready", riwo::use_awaitable);
	co_await rb::publish(control_status, "enabled", riwo::use_awaitable);

	// The local backend queues delivery before completing each publish.
	callbacks.poll();

	rb::unset_domain(default_status.domain);
	rb::unset_domain(control_status.domain);

	co_await default_bus.close(riwo::use_awaitable);
	co_await control_bus.close(riwo::use_awaitable);
}
// docs:end msgbus.publish-subscribe.flow

} //namespace

int main()
try {
	asio::io_context io;
	auto done = asio::co_spawn(io, run(io), riwo::use_future);

	io.run();
	done.get();
	return 0;
}
catch (const std::exception &error)
{
	std::cerr << "Simple msgbus example failed: " << error.what() << '\n';
	return 1;
}
