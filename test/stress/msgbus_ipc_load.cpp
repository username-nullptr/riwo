// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/msgbus.h>
#include <riwo/msgbus/backend/dbus.h>
#include <riwo/msgbus/backend/shm.h>

#include <algorithm>
#include <array>
#include <cstring>

namespace
{

namespace rb = riwo::msgbus;
using namespace std::chrono_literals;

constexpr size_t payload_bytes = 512;
constexpr std::string_view probe_payload = "recovered after saturation";
using position = std::array<uint32_t, 2>;
using payload = std::array<std::byte, payload_bytes>;

payload make_payload(position key)
{
	payload bytes {};
	std::memcpy(bytes.data(), key.data(), sizeof(key));
	uint32_t value = key[0] * 16777619U + key[1];
	for(auto &byte : std::span(bytes).subspan(sizeof(key)))
	{
		value = value * 1664525U + 1013904223U;
		byte = static_cast<std::byte>(value >> 24);
	}
	return bytes;
}

rb::backend_ptr make_backend(std::string_view backend)
{
	if( backend == "shm" )
		return rb::shm::make_backend({
			.max_payload_bytes = payload_bytes, .queue_messages = 256, .poll_interval = 1ms
		});
	RIWO_TEST_CHECK(backend == "dbus");
	return rb::dbus::make_backend({.max_payload_bytes = payload_bytes, .poll_interval = 1ms});
}

void expect_command(std::string_view expected)
{
	std::string command;
	std::getline(std::cin, command);
	riwo::test::check(command == expected, "unexpected IPC load runner command");
}

void send(std::string_view backend, const std::string &domain, uint32_t writer, uint32_t messages, uint64_t seed)
{
	asio::thread_pool io(1);
	rb::participant peer(io, domain);
	peer.set_backend(make_backend(backend)).value();
	peer.open();
	auto publisher = peer.publisher("data").value();
	std::cout << "READY" << std::endl;
	expect_command("GO");

	riwo::test::random_sequence schedule(seed ^ writer);
	size_t accepted = 0;
	size_t rejected = 0;
	for(uint32_t index = 0; index < messages; ++index)
	{
		const auto bytes = make_payload({writer, index});
		const auto receipt = publisher.publish(std::span<const std::byte>(bytes), riwo::as_expected(riwo::use_sync));
		if( receipt )
		{
			RIWO_TEST_CHECK(receipt->confirmed == rb::acknowledgement::backend_accepted);
			++accepted;
		}
		else
		{
			riwo::test::check(receipt.error() == rb::errc::queue_full, receipt.error().message());
			++rejected;
		}
		if( schedule.bounded(64) == 0 )
			std::this_thread::yield();
	}
	std::cout << "PUBLISHED " << accepted << ' ' << rejected << std::endl;
	// Give the transport's pending writes a chance to drain before closing the peer.
	std::this_thread::sleep_for(100ms);
	peer.close();
}

struct delivery_log
{
	std::vector<uint32_t> next;
	uint32_t messages_per_writer;
	size_t count = 0;
	bool invalid = false;

	void record(const rb::message &message, std::string_view domain)
	{
		if( message.source.domain != domain or message.source.topic != "data" or
			message.bytes().size() != payload_bytes )
		{
			invalid = true;
			return ;
		}
		position key {};
		std::memcpy(key.data(), message.bytes().data(), sizeof(key));
		const auto [writer, index] = key;
		if( writer >= next.size() or index >= messages_per_writer or index < next[writer] or
			not std::ranges::equal(message.bytes(), make_payload(key)) )
		{
			invalid = true;
			return ;
		}
		next[writer] = index + 1;
		++count;
	}
};

void receive(std::string_view backend, const std::string &domain, size_t writers, uint32_t messages)
{
	delivery_log active{std::vector<uint32_t>(writers), messages};
	delivery_log stalled{std::vector<uint32_t>(writers), messages};
	std::atomic_bool active_recovered = false;
	std::atomic_bool transport_failed = false;
	bool stalled_recovered = false;
	size_t transport_overruns = 0;
	riwo::error_code unexpected_error;
	asio::io_context callbacks;
	asio::thread_pool io(1);
	rb::participant peer(io, domain, {.on_diagnostic = [&](rb::diagnostic_event event) {
		if( event.error != rb::errc::queue_full )
		{
			unexpected_error = event.error;
			transport_failed = true;
		}
		else if( not event.address )
			++transport_overruns;
	}});
	peer.set_backend(make_backend(backend)).value();
	peer.open();
	auto exact = peer.subscribe("data", [&](const rb::message &message) { active.record(message, domain); }, riwo::use_sync);
	auto wildcard = peer.subscribe("#", {
		.executor = callbacks.get_executor(), .queue_messages = 8
	}, [&](const rb::message &message)
	{
		if( message.source.topic == "probe" and message.text() == probe_payload )
			stalled_recovered = true;
		else
			stalled.record(message, domain);
	}, riwo::use_sync);
	auto recovery = peer.subscribe("probe", [&](const rb::message &message) {
		active_recovered = message.text() == probe_payload;
	}, riwo::use_sync);
	std::cout << "READY" << std::endl;

	expect_command("DRAIN");
	RIWO_TEST_CHECK(wildcard.dropped_messages() > 0);
	callbacks.poll();
	std::cout << "DRAINED" << std::endl;

	const auto started = std::chrono::steady_clock::now();
	// A recovery signal on D-Bus can be behind traffic already queued at the broker.
	const auto deadline = started + (backend == "dbus" ? 40s : 5s);
	while( (not active_recovered.load() or not stalled_recovered) and not transport_failed.load() )
	{
		if( std::chrono::steady_clock::now() >= deadline )
			break;
		callbacks.restart();
		callbacks.poll();
		std::this_thread::sleep_for(1ms);
	}
	const auto recovery_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
		std::chrono::steady_clock::now() - started
	).count();
	peer.close();
	riwo::test::check(not unexpected_error, unexpected_error.message());
	RIWO_TEST_CHECK(active_recovered.load() and stalled_recovered);
	RIWO_TEST_CHECK(not active.invalid and not stalled.invalid);
	RIWO_TEST_CHECK(active.count > 0 and stalled.count > 0);
	std::cout << "RECEIVED " << active.count << ' ' << stalled.count << ' ' << exact.dropped_messages() << ' '
		<< wildcard.dropped_messages() << ' ' << transport_overruns << ' ' << recovery_ms << std::endl;
}

void probe(std::string_view backend, const std::string &domain)
{
	asio::thread_pool io(1);
	rb::participant peer(io, domain);
	peer.set_backend(make_backend(backend)).value();
	peer.open();
	auto publisher = peer.publisher("probe").value();
	RIWO_TEST_CHECK(publisher.publish(probe_payload).confirmed == rb::acknowledgement::backend_accepted);
	peer.close();
}

} //namespace

int main(int argc, char *argv[])
{
	if( argc != 7 )
		return 2;
	try
	{
		const std::string_view role = argv[1];
		if( role == "probe" )
			probe(argv[2], argv[3]);
		else
		{
			const auto index = static_cast<uint32_t>(std::stoul(argv[4]));
			const auto messages = static_cast<uint32_t>(std::stoul(argv[5]));
			if( role == "send" )
				send(argv[2], argv[3], index, messages, std::stoull(argv[6]));
			else
			{
				RIWO_TEST_CHECK(role == "receive");
				receive(argv[2], argv[3], index, messages);
			}
		}
	}
	catch(const std::exception &error)
	{
		std::cerr << error.what() << '\n';
		return 1;
	}
}
