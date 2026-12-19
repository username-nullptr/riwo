// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/msgbus.h>
#include "msgbus_udp.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <mutex>
#include <set>

namespace
{

namespace rb = riwo::msgbus;
using riwo::use_awaitable;
using namespace std::chrono_literals;

constexpr size_t publisher_count = 4;
constexpr size_t subscriber_count = 4;
constexpr size_t messages_per_publisher = 500 * RIWO_STRESS_SCALE;
constexpr size_t total_messages = publisher_count * messages_per_publisher;
using message_position = std::array<size_t,2>;

struct delivery_log
{
	std::mutex mutex;
	std::array<size_t,publisher_count> next {};
	std::vector<rb::message_id> ids = std::vector<rb::message_id>(total_messages);
	bool invalid = false;

	void record(const rb::message &incoming)
	{
		std::lock_guard lock(mutex);
		message_position position {};
		if( incoming.source.domain != "stress" or incoming.source.topic != "data" or
			incoming.bytes().size() != sizeof(position) )
		{
			invalid = true;
			return;
		}
		std::memcpy(position.data(), incoming.bytes().data(), sizeof(position));
		const auto [publisher, sequence] = position;
		if( publisher >= next.size() or sequence >= messages_per_publisher or sequence != next[publisher] )
		{
			invalid = true;
			return;
		}
		ids[publisher * messages_per_publisher + sequence] = incoming.id;
		++next[publisher];
	}
};

void concurrent_reliable_fanout()
{
	std::array<delivery_log,subscriber_count> received;
	asio::thread_pool io(4);
	asio::thread_pool callbacks(3);
	rb::participant domain(io, "stress");
	domain.open();
	std::vector<rb::subscription> subscribers;
	for(size_t index = 0; index < subscriber_count; ++index)
	{
		const std::string_view topic = index % 2 == 0 ? "data" : "#";
		subscribers.push_back(domain.subscribe(topic,
			{.executor = callbacks.get_executor(), .queue_messages = total_messages},
			[&, index](const rb::message &incoming) { received[index].record(incoming); }, riwo::use_sync));
	}

	std::array<std::future<std::vector<rb::message_id>>,publisher_count> publishers;
	const auto seed = riwo::test::current_seed();
	for(size_t index = 0; index < publisher_count; ++index)
	{
		auto publisher = domain.publisher("data", {.delivery = rb::reliability::reliable}).value();
		publishers[index] = std::async(std::launch::async, [index, seed, publisher = std::move(publisher)]() mutable {
			riwo::test::random_sequence schedule(seed ^ index);
			std::vector<rb::message_id> ids;
			ids.reserve(messages_per_publisher);
			for(size_t sequence = 0; sequence < messages_per_publisher; ++sequence)
			{
				const message_position position{index, sequence};
				const auto receipt = publisher.publish(std::as_bytes(std::span(position)));
				RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::subscribers_enqueued);
				ids.push_back(receipt.id);
				if( schedule.bounded(8) == 0 )
					std::this_thread::yield();
			}
			publisher.close();
			return ids;
		});
	}

	std::vector<rb::message_id> expected;
	expected.reserve(total_messages);
	for(auto &publisher : publishers)
	{
		auto ids = publisher.get();
		expected.insert(expected.end(), ids.begin(), ids.end());
	}
	callbacks.join();
	domain.close();
	const std::set<rb::message_id> distinct(expected.begin(), expected.end());
	RIWO_TEST_CHECK_EQ(distinct.size(), total_messages);
	for(auto &log : received)
	{
		RIWO_TEST_CHECK(not log.invalid);
		for(auto count : log.next)
			RIWO_TEST_CHECK_EQ(count, messages_per_publisher);
		RIWO_TEST_CHECK(log.ids == expected);
	}
	for(const auto &subscriber : subscribers)
		RIWO_TEST_CHECK_EQ(subscriber.dropped_messages(), size_t{0});
}

void backpressure_and_endpoint_churn()
{
	constexpr size_t rounds = 32 * RIWO_STRESS_SCALE;
	constexpr size_t batch_size = 16;
	constexpr size_t capacity = 8;
	asio::thread_pool io(3);
	asio::io_context callbacks;
	std::vector<std::string> received;
	size_t received_after_cancel = 0;
	rb::participant domain(io, "stress");
	domain.open();
	auto slow = domain.subscribe("data", {.executor = callbacks.get_executor(), .queue_messages = capacity},
		[&](const rb::message &incoming) { received.emplace_back(incoming.text()); }, riwo::use_sync);
	auto publisher = domain.publisher("data").value();
	for(size_t round = 0; round < rounds; ++round)
	{
		rb::subscription transient;
		const std::string_view topic = round % 2 == 0 ? "data" : "#";
		transient.open(domain.domain(), topic, {.executor = callbacks.get_executor()},
			[&]([[maybe_unused]] const rb::message &incoming) { ++received_after_cancel; }, riwo::use_sync);
		std::array<std::future<rb::publish_receipt>,batch_size> pending;
		for(auto &send : pending)
			send = publisher.publish("load", riwo::use_future);
		transient.cancel();
		transient.close();
		for(auto &send : pending)
			RIWO_TEST_CHECK(send.get().confirmed == rb::acknowledgement::backend_accepted);
	}
	RIWO_TEST_CHECK_EQ(slow.dropped_messages(), rounds * batch_size - capacity);
	callbacks.poll();
	RIWO_TEST_CHECK_EQ(received.size(), capacity);
	RIWO_TEST_CHECK(std::ranges::all_of(received, [](const std::string &value) { return value == "load"; }));
	RIWO_TEST_CHECK_EQ(received_after_cancel, size_t{0});

	publisher.close();
	publisher.open(domain.domain(), "data", {.delivery = rb::reliability::reliable}).value();
	RIWO_TEST_CHECK(publisher.publish("recovered").confirmed == rb::acknowledgement::subscribers_enqueued);
	callbacks.restart();
	callbacks.poll();
	domain.close();
	RIWO_TEST_CHECK_EQ(received.size(), capacity + 1);
	RIWO_TEST_CHECK_EQ(received.back(), "recovered");
}

void udp_burst_recovery()
{
	using asio::ip::udp;
	constexpr size_t capacity = 8;
	constexpr size_t publish_count = 128 * RIWO_STRESS_SCALE;
	asio::io_context io;
	asio::io_context callbacks;
	udp::socket port(io, udp::v4());
	port.set_option(udp::socket::reuse_address(true));
	port.bind(udp::endpoint(udp::v4(), 0));
	const auto options = riwo::test::local_udp_config({.port = port.local_endpoint().port(), .multicast_hops = 0});
	const std::string payload(4096, 'x');
	size_t received = 0;
	bool invalid = false;
	bool recovered = false;
	auto completed = asio::co_spawn(io, [&]() -> riwo::awaitable<void> {
		rb::participant receiver(io, "stress");
		rb::participant sender(io, "stress");
		receiver.set_backend(rb::udp::make_backend(options)).value();
		sender.set_backend(rb::udp::make_backend(options)).value();
		co_await receiver.open(use_awaitable);
		co_await sender.open(use_awaitable);
		auto subscriber = co_await receiver.subscribe("burst",
			{.executor = callbacks.get_executor(), .queue_messages = capacity},
			[&](const rb::message &incoming) {
				if( incoming.text() == "recovered" )
					recovered = true;
				else
				{
					invalid |= incoming.text() != payload;
					++received;
				}
			}, use_awaitable);
		auto burst = sender.publisher("burst").value();
		for(size_t index = 0; index < publish_count; ++index)
			(void)co_await burst.publish(payload, use_awaitable);

		asio::steady_timer timer(io);
		const auto burst_deadline = std::chrono::steady_clock::now() + 2s;
		while( subscriber.dropped_messages() == 0 and std::chrono::steady_clock::now() < burst_deadline )
		{
			timer.expires_after(2ms);
			co_await timer.async_wait(use_awaitable);
		}
		RIWO_TEST_CHECK(subscriber.dropped_messages() > 0);
		callbacks.poll();
		RIWO_TEST_CHECK_EQ(received, capacity);

		const auto recovery_deadline = std::chrono::steady_clock::now() + 2s;
		while( not recovered and std::chrono::steady_clock::now() < recovery_deadline )
		{
			(void)co_await burst.publish("recovered", use_awaitable);
			timer.expires_after(2ms);
			co_await timer.async_wait(use_awaitable);
			callbacks.restart();
			callbacks.poll();
		}
		co_await receiver.close(use_awaitable);
		co_await sender.close(use_awaitable);
		RIWO_TEST_CHECK(recovered and not invalid);
	}, riwo::use_future);
	io.run();
	completed.get();
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"msgbus concurrent reliable fanout", concurrent_reliable_fanout},
		{"msgbus backpressure and endpoint churn", backpressure_and_endpoint_churn},
		{"msgbus UDP burst and recovery", udp_burst_recovery}
	});
}
