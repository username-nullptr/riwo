// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace
{

namespace rb = riwo::bus;

riwo::awaitable<void> transfer(asio::io_context &io)
{
	constexpr std::array packet{std::byte{0x01}, std::byte{0x00}, std::byte{0x80}, std::byte{0xff}};
	rb::participant participant(io);
	co_await participant.open(riwo::use_awaitable);
	asio::steady_timer arrival(io, std::chrono::seconds(2));
	rb::message received;
	auto subscriber = co_await participant.subscribe("frame", [&](rb::message value) {
		received = std::move(value);
		arrival.cancel();
	}, riwo::use_awaitable);
	auto publisher = participant.publisher("frame").value();

	// Moving the vector transfers ownership of its bytes to the operation.
	auto payload = std::vector<std::byte>(packet.begin(), packet.end());
	const auto receipt = co_await publisher.publish(std::move(payload), riwo::use_awaitable);
	if( received.bytes().empty() )
	{
		riwo::error_code error;
		co_await arrival.async_wait(asio::redirect_error(riwo::use_awaitable, error));
	}
	co_await participant.close(riwo::use_awaitable);

	// The received message owns its bytes independently of the subscription.
	const auto bytes = received.bytes();
	if( received.id != receipt.id or not std::ranges::equal(bytes, packet) )
		throw std::runtime_error("Expected the original binary packet");
	std::cout << "Received";
	for(const auto byte : bytes)
		std::cout << ' ' << std::hex << std::setw(2) << std::setfill('0') << std::to_integer<unsigned>(byte);
	std::cout << '\n';
}

} //namespace

int main()
try {
	asio::io_context io;
	auto done = asio::co_spawn(io, transfer(io), riwo::use_future);
	io.run();
	done.get();
	return 0;
} catch (const std::exception &error) {
	std::cerr << "Binary bus example failed: " << error.what() << '\n';
	return 1;
}
