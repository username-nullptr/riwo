// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus.h>

#include <iostream>
#include <stdexcept>
#include <thread>

namespace rb = riwo::bus;

int main()
try {
	asio::io_context io;
	asio::io_context callbacks;
	auto work = asio::make_work_guard(io);
	std::jthread runner([&](std::stop_token stop) {
		std::stop_callback shutdown(stop, [&] { io.stop(); });
		io.run();
	});

	rb::participant participant(io);
	participant.open();
	rb::message received;
	rb::subscribe_options options;
	options.executor = callbacks.get_executor();
	auto subscriber = participant.subscribe("status", options, [&](rb::message value) {
		received = std::move(value);
		std::cout << received.address.domain << '/' << received.address.topic << ": " << received.text() << '\n';
	}, riwo::use_sync);
	auto publisher = participant.publisher("status", {.delivery = rb::reliability::reliable}).value();
	const auto receipt = publisher.publish("ready");
	if( receipt.confirmed != rb::acknowledgement::subscribers_enqueued )
		throw std::runtime_error("Expected a subscription queue acknowledgement");
	std::cout << "Message enqueued for all matching subscribers\n";

	callbacks.poll();
	participant.close(riwo::as_expected(riwo::use_sync)).value();
	if( received.id != receipt.id or received.text() != "ready" )
		throw std::runtime_error("Expected the status message");
	return 0;
} catch (const std::exception &error) {
	std::cerr << "Local bus example failed: " << error.what() << '\n';
	return 1;
}
