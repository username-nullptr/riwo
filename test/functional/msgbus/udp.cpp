// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include "msgbus_udp.h"

#include <algorithm>

namespace riwo::test::msgbus
{
namespace
{

using asio::ip::udp;

// Encode the legacy RBU/1 layout independently of the Msgbus writer.
std::string legacy_fragment(const rb::udp::config &options, char id, char index,
	std::string_view schema, std::string_view data)
{
	std::string packet{"RBU\x01", 4};
	packet += id;
	packet.append(15, '\0');
	packet.append("\0\0\0\5\0\0\0", 7);
	packet += index;
	const auto group = options.multicast_group.to_bytes();
	packet.append(reinterpret_cast<const char *>(group.data()), group.size());
	packet.append("\0\3\0\5\0\6\0", 7);
	packet += static_cast<char>(schema.size());
	packet += "plantlegacy";
	packet += schema;
	packet += data;
	return packet;
}

asio::awaitable<void> wait_until(asio::io_context &io, auto ready,
	std::source_location location = std::source_location::current())
{
	asio::steady_timer timer(io);
	const auto deadline = std::chrono::steady_clock::now() + 2s;
	while( not ready() and std::chrono::steady_clock::now() < deadline )
	{
		timer.expires_after(2ms);
		co_await timer.async_wait(use_awaitable);
	}
	riwo::test::check(ready(), "UDP event arrived before the deadline", location);
}

asio::awaitable<void> udp_roundtrip(asio::io_context &io, std::vector<rb::message> &received,
	std::vector<rb::address> &received_all, std::size_t &leaked)
{
	asio::ip::udp::socket port(io, asio::ip::udp::v4());
	port.set_option(asio::socket_base::reuse_address(true));
	port.bind(asio::ip::udp::endpoint(asio::ip::udp::v4(), 0));
	auto udp_options = local_udp_config();
	udp_options.port = port.local_endpoint().port();
	udp_options.datagram_bytes = 256;
	udp_options.max_payload_bytes = 4096;
	udp_options.max_pending_publishes = 1;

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

	{
		// Backend acceptance does not imply delivery. Receive the queue-limit
		// message before installing the wildcard subscriber below.
		bool delivered = false;
		auto limit_sub = co_await receive.subscribe("send/limit", [&](rb::message value) {
			RIWO_TEST_CHECK_EQ(value.bytes().size(), std::size_t{4096});
			delivered = true;
		}, use_awaitable);
		auto publisher = transmit.publisher("send/limit").value();
		auto first = publisher.publish(std::string(4096, 'x'),
			{.deadline = std::chrono::steady_clock::now() + 2s}, riwo::as_expected(riwo::use_future));
		auto second = publisher.publish("overflow", riwo::as_expected(riwo::use_future));
		co_await wait_until(io, [&] {
			return first.wait_for(0ms) == std::future_status::ready and
				second.wait_for(0ms) == std::future_status::ready;
		});
		RIWO_TEST_CHECK(first.get().value().confirmed == rb::acknowledgement::backend_accepted);
		RIWO_TEST_CHECK(second.get().error() == rb::errc::queue_full);
		co_await wait_until(io, [&] { return delivered; });
		co_await limit_sub.close(use_awaitable);
		co_await publisher.close(use_awaitable);
	}

	error_code error;
	auto unsupported = transmit.publisher("reliable", {.delivery = rb::reliability::reliable});
	RIWO_TEST_CHECK(unsupported.error() == rb::errc::qos_not_supported);
	const auto on_all = [&](rb::message value) {
		received_all.push_back(std::move(value.source));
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

	co_await wait_until(io, [&] { return received.size() >= 2 and received_all.size() >= 3; });
	RIWO_TEST_CHECK_EQ(received_all.size(), std::size_t{3});
	co_await all.close(use_awaitable);
	auto hash = co_await receive.subscribe("#", on_all, use_awaitable);
	(void)co_await other_pub.publish("hash", use_awaitable);
	co_await wait_until(io, [&] { return received_all.size() >= 4; });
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
		RIWO_TEST_CHECK(value.source == (rb::address{"plant", "data"}));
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

asio::awaitable<void> udp_legacy_receive(asio::io_context &io, std::vector<rb::message> &received,
	std::vector<rb::diagnostic_event> &diagnostics)
{
	udp::socket sender(io, udp::endpoint(udp::v4(), 0));
	udp::socket other_sender(io, udp::endpoint(udp::v4(), 0));
	auto options = local_udp_config({}, {&sender, &other_sender});
	{
		udp::socket port(io, udp::endpoint(udp::v4(), 0));
		options.port = port.local_endpoint().port();
	}
	options.multicast_group = asio::ip::make_address_v4("239.255.71.85");
	options.datagram_bytes = 128;
	options.max_reassembly_bytes = 7; // Five payload bytes and two fragment flags.
	options.reassembly_timeout = 500ms;

	rb::participant receiver(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
	receiver.set_backend(rb::udp::make_backend(options)).value();
	co_await receiver.open(use_awaitable);
	auto sub = co_await receiver.subscribe("legacy",
		[&](rb::message value) { received.push_back(std::move(value)); }, use_awaitable);

	const udp::endpoint destination(options.multicast_group, options.port);
	const auto send = [&](udp::socket &socket, std::string_view packet) {
		RIWO_TEST_CHECK_EQ(socket.send_to(asio::buffer(packet), destination), packet.size());
	};
	const auto first = legacy_fragment(options, 'a', 0, "schema", "abc");
	const auto last = legacy_fragment(options, 'a', 1, "schema", "de");
	auto wrong_version = first;
	wrong_version[3] = '\2';
	auto wrong_length = first;
	wrong_length.pop_back();
	for(const std::string_view invalid : {
		std::string_view{"RBU"}, std::string_view{wrong_version}, std::string_view{wrong_length}
	})
		send(sender, invalid);
	co_await wait_until(io, [&] { return diagnostics.size() >= 3; });
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{3});
	for(const auto &event : diagnostics)
		RIWO_TEST_CHECK(event.error == rb::errc::invalid_message and not event.address and not event.id);

	send(sender, last);
	send(sender, legacy_fragment(options, 'a', 1, "schema", "zz"));
	send(sender, legacy_fragment(options, 'a', 0, "other", "abc"));
	// Queue the competing sender before waiting for diagnostics. Yielding here
	// can let the partial assembly become eligible for idle reclamation.
	send(other_sender, first);
	co_await wait_until(io, [&] { return diagnostics.size() >= 5; });
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{5});
	RIWO_TEST_CHECK(diagnostics[3].error == rb::errc::invalid_message);
	RIWO_TEST_CHECK(diagnostics.back().error == rb::errc::reassembly_limit);
	RIWO_TEST_CHECK(received.empty());
	rb::message_id id{};
	id.front() = std::byte{'a'};
	for(std::size_t i = 3; i < 5; ++i) {
		RIWO_TEST_CHECK(diagnostics[i].address == (rb::address{"plant", "legacy"}));
		RIWO_TEST_CHECK(diagnostics[i].id == id);
	}
	send(sender, first);
	co_await wait_until(io, [&] { return not received.empty(); });
	RIWO_TEST_CHECK_EQ(received.size(), std::size_t{1});
	RIWO_TEST_CHECK(received[0].id == id and received[0].text() == "abcde");

	// Leave one incomplete message in the table, then reclaim its budget on expiry.
	send(sender, legacy_fragment(options, 'b', 1, "schema", "de"));
	send(sender, legacy_fragment(options, 'c', 0, "schema", "abc"));
	co_await wait_until(io, [&] { return diagnostics.size() >= 6; });
	RIWO_TEST_CHECK(diagnostics.back().error == rb::errc::reassembly_limit);
	// The cleanup timer may already be scheduled for an earlier assembly.
	asio::steady_timer expiry(io, 2 * options.reassembly_timeout);
	co_await expiry.async_wait(use_awaitable);
	send(sender, legacy_fragment(options, 'c', 0, "schema", "abc"));
	send(sender, legacy_fragment(options, 'c', 1, "schema", "de"));
	co_await wait_until(io, [&] { return received.size() >= 2; });

	// A duplicate fragment does not keep a stalled assembly in the full table.
	const auto stalled = legacy_fragment(options, 'd', 0, "schema", "abc");
	send(sender, stalled);
	// Wait until the receiver has processed the queued fragment before timing
	// its idle period. A malformed datagram from the same sender marks that point.
	send(sender, "RBU");
	co_await wait_until(io, [&] { return diagnostics.size() >= 7; });
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{7});
	RIWO_TEST_CHECK(diagnostics.back().error == rb::errc::invalid_message);
	asio::steady_timer quiet(io, 150ms);
	co_await quiet.async_wait(use_awaitable);
	send(sender, stalled);
	send(sender, legacy_fragment(options, 'e', 1, "schema", "de"));
	send(sender, legacy_fragment(options, 'e', 0, "schema", "abc"));
	co_await wait_until(io, [&] { return received.size() >= 3; });
	co_await receiver.close(use_awaitable);
	RIWO_TEST_CHECK_EQ(received.size(), std::size_t{3});
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{7});
	RIWO_TEST_CHECK(received[1].id.front() == std::byte{'c'} and received[1].text() == "abcde");
	RIWO_TEST_CHECK(received[2].id.front() == std::byte{'e'} and received[2].text() == "abcde");
}

asio::awaitable<void> udp_rate_limit(asio::io_context &io, std::vector<rb::diagnostic_event> &diagnostics)
{
	udp::socket sender(io, udp::endpoint(udp::v4(), 0));
	udp::socket port(io, udp::endpoint(udp::v4(), 0));
	const auto options = local_udp_config({
		.multicast_group = asio::ip::make_address_v4("239.255.71.86"),
		.port = port.local_endpoint().port(),
		.datagram_bytes = 64,
		.receive_bytes_per_second = 1,
		.receive_byte_burst = 64
	}, {&sender});
	port.close();
	rb::participant receiver(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
	receiver.set_backend(rb::udp::make_backend(options)).value();
	co_await receiver.open(use_awaitable);
	auto sub = co_await receiver.subscribe("legacy", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);

	const udp::endpoint destination(options.multicast_group, options.port);
	const std::string invalid(options.datagram_bytes, 'x');
	for(std::size_t i = 0; i < 2; ++i) {
		RIWO_TEST_CHECK_EQ(sender.send_to(asio::buffer(invalid), destination), invalid.size());
		co_await wait_until(io, [&] { return diagnostics.size() > i; });
	}
	co_await receiver.close(use_awaitable);
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{2});
	RIWO_TEST_CHECK(diagnostics[0].error == rb::errc::invalid_message);
	RIWO_TEST_CHECK(diagnostics[1].error == rb::errc::rate_limited);
}

} //namespace

void udp_backend()
{
	asio::io_context io;
	std::vector<rb::message> received;
	std::vector<rb::address> received_all;
	std::size_t leaked = 0;
	run(io, udp_roundtrip(io, received, received_all, leaked));
}

void udp_configuration()
{
	asio::io_context io;
	auto test = [&]() -> asio::awaitable<void> {
		using config = rb::udp::config;
		using mutation = void (*)(config &options);
		const std::array<mutation, 13> invalid{
			[](config &options) { options.multicast_group = asio::ip::address_v4::loopback(); },
			[](config &options) { options.port = 0; },
			[](config &options) { options.multicast_hops = 256; },
			[](config &options) { options.datagram_bytes = 42; },
			[](config &options) { options.datagram_bytes = 65508; },
			[](config &options) { options.max_pending_publishes = 0; },
			[](config &options) { options.max_reassemblies = 0; },
			[](config &options) { options.max_reassembly_bytes = 0; },
			[](config &options) { options.reassembly_timeout = 0ms; },
			[](config &options) { options.receive_datagrams_per_second = 0; },
			[](config &options) { options.receive_datagram_burst = 0; },
			[](config &options) { options.receive_bytes_per_second = 0; },
			[](config &options) { options.receive_byte_burst = options.datagram_bytes - 1; }
		};
		for(const auto mutate : invalid) {
			config options;
			mutate(options);
			rb::participant domain(io, "p");
			domain.set_backend(rb::udp::make_backend(options)).value();
			auto opened = co_await domain.open(riwo::as_expected(use_awaitable));
			RIWO_TEST_CHECK(opened.error() == rb::errc::invalid_configuration);
			co_await domain.close(use_awaitable);
		}

		rb::participant domain(io, "p");
		domain.set_backend(rb::udp::make_backend({.datagram_bytes = 43})).value();
		co_await domain.open(use_awaitable);
		auto too_long = co_await domain.subscribe("ab", []([[maybe_unused]] rb::message incoming) {},
			riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(too_long.error() == rb::errc::message_too_large);
		auto publisher = domain.publisher("ab").value();
		auto sent = co_await publisher.publish("", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(sent.error() == rb::errc::message_too_large);
		co_await domain.close(use_awaitable);
	};
	run(io, test());
}

void udp_wire_compatibility()
{
	asio::io_context io;
	std::vector<rb::message> received;
	std::vector<rb::diagnostic_event> diagnostics;
	run(io, udp_legacy_receive(io, received, diagnostics));
}

void udp_receive_limits()
{
	asio::io_context io;
	std::vector<rb::diagnostic_event> diagnostics;
	run(io, udp_rate_limit(io, diagnostics));
}

} //namespace riwo::test::msgbus
