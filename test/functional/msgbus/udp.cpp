// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo/msgbus/backend/udp.h>

#include <algorithm>

namespace riwo::test::msgbus
{

asio::awaitable<void> udp_roundtrip(asio::io_context &io)
{
	asio::ip::udp::socket port(io, asio::ip::udp::v4());
	port.set_option(asio::socket_base::reuse_address(true));
	port.bind(asio::ip::udp::endpoint(asio::ip::udp::v4(), 0));
	rb::udp::config udp_options;
	udp_options.port = port.local_endpoint().port();
	udp_options.datagram_bytes = 256;
	udp_options.max_payload_bytes = 4096;

	rb::participant transmit(io, "plant");
	rb::participant receive(io, "plant");
	rb::participant lab(io, "lab");
	rb::participant different_group(io, "plant");
	transmit.set_backend(rb::udp::make_backend(udp_options)).value();
	receive.set_backend(rb::udp::make_backend(udp_options)).value();
	lab.set_backend(rb::udp::make_backend(udp_options)).value();
	udp_options.multicast_group = asio::ip::make_address_v4("239.255.71.84");
	different_group.set_backend(rb::udp::make_backend(udp_options)).value();
	co_await transmit.open(use_awaitable);
	co_await receive.open(use_awaitable);
	co_await lab.open(use_awaitable);
	co_await different_group.open(use_awaitable);

	error_code error;
	auto unsupported = transmit.publisher("reliable", {.delivery = rb::reliability::reliable});
	RIWO_TEST_CHECK(unsupported.error() == rb::errc::qos_not_supported);
	std::vector<rb::message> received;
	std::vector<rb::address> received_all;
	std::size_t leaked = 0;
	const auto on_all = [&](rb::message value) {
		received_all.push_back(std::move(value.address));
	};
	auto all = co_await receive.subscribe("*", on_all, use_awaitable);
	auto sub = receive.subscribe("data", [&](rb::message value) { received.push_back(std::move(value)); });
	auto wrong_domain = lab.subscribe("#", [&]([[maybe_unused]] rb::message incoming) { ++leaked; });
	auto wrong_group = different_group.subscribe([&]([[maybe_unused]] rb::message incoming) { ++leaked; });
	co_await sub.wait_registered(use_awaitable);
	co_await wrong_domain.wait_registered(use_awaitable);
	co_await wrong_group.wait_registered(use_awaitable);
	auto pub = transmit.publisher("data").value();
	auto other_pub = transmit.publisher("other").value();
	(void)co_await other_pub.publish(std::span<const std::byte>{}, {}, use_awaitable);
	(void)co_await pub.publish(std::string(4097, 'x'), {}, redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == rb::errc::message_too_large);
	const auto empty = co_await pub.publish(std::string_view{}, {}, use_awaitable);
	std::string text(4096, '\0');
	for(std::size_t i = 0; i < text.size(); ++i)
		text[i] = static_cast<char>(i & 0xffU);
	const auto receipt = co_await pub.publish(text, {}, use_awaitable);
	RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::backend_accepted);

	asio::steady_timer timer(io);
	const auto stop = std::chrono::steady_clock::now() + 2s;
	while ((received.size() < 2 or received_all.size() < 3) and std::chrono::steady_clock::now() < stop) {
		timer.expires_after(5ms);
		co_await timer.async_wait(use_awaitable);
	}
	RIWO_TEST_CHECK_EQ(received_all.size(), std::size_t{3});
	co_await all.close(use_awaitable);
	auto hash = co_await receive.subscribe("#", on_all, use_awaitable);
	(void)co_await other_pub.publish("hash", use_awaitable);
	const auto hash_stop = std::chrono::steady_clock::now() + 2s;
	while (received_all.size() < 4 and std::chrono::steady_clock::now() < hash_stop) {
		timer.expires_after(5ms);
		co_await timer.async_wait(use_awaitable);
	}
	co_await receive.close(use_awaitable);
	co_await transmit.close(use_awaitable);
	co_await lab.close(use_awaitable);
	co_await different_group.close(use_awaitable);
	RIWO_TEST_CHECK_EQ(leaked, std::size_t{0});
	RIWO_TEST_CHECK_EQ(received.size(), std::size_t{2});
	RIWO_TEST_CHECK_EQ(received_all.size(), std::size_t{4});
	RIWO_TEST_CHECK_EQ(std::ranges::count(received_all, rb::address{"plant", "other"}), 2);
	RIWO_TEST_CHECK_EQ(std::ranges::count(received_all, rb::address{"plant", "data"}), 2);
	RIWO_TEST_CHECK(received.front().id != received.back().id);
	const auto bytes = std::as_bytes(std::span(text));
	for(const auto &value : received) {
		RIWO_TEST_CHECK(value.address == (rb::address{"plant", "data"}));
		if( value.id == empty.id )
		{
			RIWO_TEST_CHECK(value.bytes().empty() and value.text().empty());
		}
		else
		{
			RIWO_TEST_CHECK(value.id == receipt.id and std::ranges::equal(value.bytes(), bytes));
			RIWO_TEST_CHECK_EQ(value.text(), text);
		}
	}
}

void udp_backend()
{
	asio::io_context io;
	run(io, udp_roundtrip(io));
}

} //namespace riwo::test::msgbus
