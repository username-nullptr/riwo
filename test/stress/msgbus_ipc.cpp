// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/msgbus.h>
#include <riwo/msgbus/backend/dbus.h>
#include <riwo/msgbus/backend/shm.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <future>
#include <mutex>
#include <random>
#include <set>

namespace
{

namespace rb = riwo::msgbus;
using namespace std::chrono_literals;

constexpr size_t writer_count = 4;
constexpr size_t receiver_count = 2;
constexpr size_t batch_size = 32;
constexpr size_t rounds = 8 * RIWO_STRESS_SCALE;
constexpr size_t messages_per_writer = rounds * batch_size;
constexpr size_t total_messages = writer_count * messages_per_writer;
constexpr size_t payload_bytes = 1024;

using position = std::array<uint32_t, 2>;
using payload = std::array<std::byte, payload_bytes>;

std::string make_domain()
{
	std::random_device random;
	return "stress-ipc-" + std::to_string(random()) + "-" + std::to_string(random());
}

payload make_payload(position key)
{
	payload value {};
	std::memcpy(value.data(), key.data(), sizeof(key));
	uint32_t state = key[0] * 16777619U + key[1];
	for(auto &byte : std::span(value).subspan(sizeof(key)))
	{
		state = state * 1664525U + 1013904223U;
		byte = static_cast<std::byte>(state >> 24);
	}
	return value;
}

void wait_until(auto ready, std::string_view failure)
{
	const auto deadline = std::chrono::steady_clock::now() + 5s;
	while( not ready() )
	{
		riwo::test::check(std::chrono::steady_clock::now() < deadline, failure);
		std::this_thread::sleep_for(1ms);
	}
}

rb::message_id publish(rb::publisher &writer, position key)
{
	const auto value = make_payload(key);
	const auto deadline = std::chrono::steady_clock::now() + 5s;
	for(;;)
	{
		auto sent = writer.publish(std::span<const std::byte>(value), riwo::as_expected(riwo::use_sync));
		if( sent )
		{
			RIWO_TEST_CHECK(sent->confirmed == rb::acknowledgement::backend_accepted);
			return sent->id;
		}
		RIWO_TEST_CHECK(sent.error() == rb::errc::queue_full);
		RIWO_TEST_CHECK(std::chrono::steady_clock::now() < deadline);
		std::this_thread::sleep_for(1ms);
	}
}

struct delivery_log
{
	std::mutex mutex;
	std::array<size_t, writer_count> next {};
	std::vector<rb::message_id> ids = std::vector<rb::message_id>(total_messages);
	size_t count = 0;
	bool invalid = false;

	void record(const rb::message &incoming, std::string_view domain)
	{
		std::lock_guard lock(mutex);
		if( incoming.source.domain != domain or incoming.source.topic != "data" or
			incoming.bytes().size() != payload_bytes )
		{
			invalid = true;
			return ;
		}
		position key {};
		std::memcpy(key.data(), incoming.bytes().data(), sizeof(key));
		const auto [writer, sequence] = key;
		if( writer >= writer_count or sequence >= messages_per_writer or sequence != next[writer] or
			not std::ranges::equal(incoming.bytes(), make_payload(key)) )
		{
			invalid = true;
			return ;
		}
		ids[writer * messages_per_writer + sequence] = incoming.id;
		++next[writer];
		++count;
	}

	bool received(size_t expected)
	{
		std::lock_guard lock(mutex);
		riwo::test::check(not invalid, "invalid, missing or duplicate IPC message in writer sequence");
		return count >= expected;
	}
};

void concurrent_fanout(auto make_backend)
{
	const auto domain = make_domain();
	std::array<delivery_log, receiver_count> logs;
	asio::thread_pool io(4);
	std::vector<rb::participant> receivers;
	std::vector<rb::participant> senders;
	std::vector<rb::subscription> subscriptions;
	std::vector<rb::publisher> publishers;
	for(size_t index = 0; index < receiver_count; ++index)
	{
		auto &receiver = receivers.emplace_back(io, domain);
		receiver.set_backend(make_backend()).value();
		receiver.open();
		subscriptions.push_back(receiver.subscribe(index == 0 ? "data" : "#",
			[&, index](const rb::message &incoming) { logs[index].record(incoming, domain); }, riwo::use_sync));
	}
	for(size_t index = 0; index < writer_count; ++index)
	{
		auto &sender = senders.emplace_back(io, domain);
		sender.set_backend(make_backend()).value();
		sender.open();
		publishers.push_back(sender.publisher("data").value());
	}

	std::vector<rb::message_id> expected(total_messages);
	const auto seed = riwo::test::current_seed();
	for(size_t round = 0; round < rounds; ++round)
	{
		std::array<std::future<void>, writer_count> running;
		for(size_t writer = 0; writer < writer_count; ++writer)
		{
			running[writer] = std::async(std::launch::async, [&, writer, round]
			{
				riwo::test::random_sequence schedule(seed ^ (round * writer_count + writer));
				const size_t first = round * batch_size;
				for(size_t sequence = first; sequence < first + batch_size; ++sequence)
				{
					expected[writer * messages_per_writer + sequence] =
						publish(publishers[writer], {static_cast<uint32_t>(writer), static_cast<uint32_t>(sequence)});
					if( schedule.bounded(8) == 0 )
						std::this_thread::yield();
				}
			});
		}
		for(auto &result : running)
			result.get();
		const auto count = (round + 1) * writer_count * batch_size;
		wait_until([&] { return std::ranges::all_of(logs, [&](auto &log) { return log.received(count); }); },
			"both IPC receivers must consume the current batch");
	}
	for(auto &sender : senders)
		sender.close();
	for(auto &receiver : receivers)
		receiver.close();
	const std::set<rb::message_id> distinct(expected.begin(), expected.end());
	RIWO_TEST_CHECK_EQ(distinct.size(), total_messages);
	for(const auto &log : logs)
	{
		RIWO_TEST_CHECK(not log.invalid);
		RIWO_TEST_CHECK_EQ(log.count, total_messages);
		RIWO_TEST_CHECK(log.ids == expected);
	}
	for(const auto &subscription : subscriptions)
		RIWO_TEST_CHECK_EQ(subscription.dropped_messages(), size_t{0});
}

void check_prompt_delivery(const auto &make_backend, std::string_view bytes, std::chrono::milliseconds timeout)
{
	const auto domain = make_domain();
	asio::thread_pool io(2);
	rb::participant sender(io, domain);
	rb::participant receiver(io, domain);
	sender.set_backend(make_backend()).value();
	receiver.set_backend(make_backend()).value();
	sender.open();
	receiver.open();
	auto publisher = sender.publisher("data").value();
	for(size_t round = 0; round < 4; ++round)
	{
		auto delivered = std::make_shared<std::promise<rb::message>>();
		auto result = delivered->get_future();
		auto subscription = receiver.subscribe("data", [delivered](rb::message incoming) {
			delivered->set_value(std::move(incoming));
		}, riwo::use_sync);
		const auto receipt = publisher.publish(bytes);
		RIWO_TEST_CHECK(result.wait_for(timeout) == std::future_status::ready);
		const auto incoming = result.get();
		RIWO_TEST_CHECK(incoming.id == receipt.id and incoming.text() == bytes);
		subscription.close();
	}
	receiver.close();
	sender.close();
}

void shm_fanout()
{
	RIWO_TEST_CHECK(rb::shm::available());
#if defined(_WIN32) && (defined(ASIO_HAS_WINDOWS_OBJECT_HANDLE) || defined(BOOST_ASIO_HAS_WINDOWS_OBJECT_HANDLE))
	// Wait for the named event well before the polling fallback.
	check_prompt_delivery([] {
		return rb::shm::make_backend({
			.max_payload_bytes = payload_bytes, .queue_messages = 16, .poll_interval = 1s
		});
	}, "wake", 500ms);
#endif
	concurrent_fanout([] {
		return rb::shm::make_backend({
			.max_payload_bytes = payload_bytes, .queue_messages = 256, .poll_interval = 1ms
		});
	});
}

void dbus_fanout()
{
	RIWO_TEST_CHECK(rb::dbus::available());
	// A large signal must keep draining while readable, even between complete messages.
	const std::string large(64 * 1024, 'x');
	check_prompt_delivery([&] {
		return rb::dbus::make_backend({.max_payload_bytes = large.size(), .poll_interval = 250ms});
	}, large, 1500ms);
	concurrent_fanout([] {
		return rb::dbus::make_backend({.max_payload_bytes = payload_bytes, .poll_interval = 1ms});
	});
}

void shm_overwrite_and_recovery()
{
	constexpr size_t capacity = 8;
	constexpr size_t burst = capacity * 8;
	const auto domain = make_domain();
	const rb::shm::config options{.max_payload_bytes = payload_bytes, .queue_messages = capacity, .poll_interval = 1ms};
	std::vector<rb::message> received;
	size_t overruns = 0;
	bool other_error = false;
	asio::io_context receive_io;
	asio::thread_pool send_io(2);
	rb::participant sender(send_io, domain);
	rb::participant receiver(receive_io, domain, {.on_diagnostic = [&](rb::diagnostic_event event) {
		if( event.error == rb::errc::queue_full and not event.address )
			++overruns;
		else
			other_error = true;
	}});
	sender.set_backend(rb::shm::make_backend(options)).value();
	receiver.set_backend(rb::shm::make_backend(options)).value();
	sender.open();

	const auto pump_until = [&](auto ready)
	{
		wait_until([&] {
			receive_io.restart();
			receive_io.run_for(2ms);
			return ready();
		}, "shared-memory receiver did not make progress");
	};
	const auto ready = [](auto &result) { return result.wait_for(0ms) == std::future_status::ready; };
	auto opened = receiver.open(riwo::use_future);
	pump_until([&] { return ready(opened); });
	opened.get();
	auto registered = receiver.subscribe("data",
		[&](rb::message value) { received.push_back(std::move(value)); }, riwo::use_future);
	pump_until([&] { return ready(registered); });
	auto sub = registered.get();
	auto writer = sender.publisher("data").value();

	for(size_t round = 0; round < rounds; ++round)
	{
		const auto first = static_cast<uint32_t>(round * (burst + 1));
		std::array<rb::message_id, burst> ids;
		// The receive executor is paused throughout the burst.
		for(uint32_t index = 0; index < burst; ++index)
			ids[index] = publish(writer, {0, first + index});
		pump_until([&] { return received.size() >= capacity and overruns > round; });
		RIWO_TEST_CHECK_EQ(overruns, round + 1);
		RIWO_TEST_CHECK_EQ(received.size(), capacity);
		for(uint32_t index = 0; index < capacity; ++index)
		{
			const auto offset = static_cast<uint32_t>(burst - capacity) + index;
			RIWO_TEST_CHECK(received[index].id == ids[offset]);
			RIWO_TEST_CHECK(std::ranges::equal(received[index].bytes(), make_payload({0, first + offset})));
		}

		const position recovery{0, first + static_cast<uint32_t>(burst)};
		const auto id = publish(writer, recovery);
		pump_until([&] { return received.size() > capacity; });
		RIWO_TEST_CHECK_EQ(received.size(), capacity + 1);
		RIWO_TEST_CHECK(received.back().id == id);
		RIWO_TEST_CHECK(std::ranges::equal(received.back().bytes(), make_payload(recovery)));
		received.clear();
	}

	auto closed = receiver.close(riwo::use_future);
	pump_until([&] { return ready(closed); });
	closed.get();
	sender.close();
	RIWO_TEST_CHECK(not other_error);
	RIWO_TEST_CHECK_EQ(sub.dropped_messages(), size_t{0});
}

} //namespace

int main(int argc, const char *const argv[])
{
#ifndef _WIN32
	const riwo::test::temporary_directory directory;
	if( ::setenv("TMPDIR", directory.path().c_str(), 1) != 0 )
	{
		std::cerr << "Could not set the shared-memory test directory\n";
		return 1;
	}
#endif //_WIN32
	const riwo::test::test_case fanout{"shared memory concurrent fanout", shm_fanout};
	const riwo::test::test_case overwrite{"shared memory ring overwrite and recovery", shm_overwrite_and_recovery};
	if( not rb::dbus::available() )
		return riwo::test::run(argc, argv, {fanout, overwrite});
	return riwo::test::run(argc, argv, {fanout, overwrite, {"D-Bus concurrent fanout", dbus_fanout}});
}
