// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo/bus/backend/udp.h>

#include <algorithm>

namespace riwo::test::bus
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

	rb::domain transmit(io, "plant");
	rb::domain receive(io, "plant");
	rb::domain lab(io, "lab");
	rb::domain different_group(io, "plant");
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
	std::size_t leaked = 0;
	auto sub = receive.subscribe("data", [&](rb::message value) { received.push_back(std::move(value)); });
	auto wrong_domain = lab.subscribe("data", [&](rb::message) { ++leaked; });
	auto wrong_group = different_group.subscribe("other", [&](rb::message) { ++leaked; });
	co_await sub.reply(use_awaitable);
	co_await wrong_domain.reply(use_awaitable);
	co_await wrong_group.reply(use_awaitable);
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
	while (received.size() < 2 and std::chrono::steady_clock::now() < stop) {
		timer.expires_after(5ms);
		co_await timer.async_wait(use_awaitable);
	}
	co_await receive.close(use_awaitable);
	co_await transmit.close(use_awaitable);
	co_await lab.close(use_awaitable);
	co_await different_group.close(use_awaitable);
	RIWO_TEST_CHECK_EQ(leaked, std::size_t{0});
	RIWO_TEST_CHECK_EQ(received.size(), std::size_t{2});
	RIWO_TEST_CHECK(received.front().id != received.back().id);
	const auto bytes = std::as_bytes(std::span(text));
	for(const auto &value : received) {
		RIWO_TEST_CHECK(value.address == (rb::topic_address{"plant", "data"}));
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

} //namespace riwo::test::bus
