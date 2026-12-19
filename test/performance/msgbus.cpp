// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "benchmark.h"
#include "test.h"

#include <riwo/msgbus.h>
#include "msgbus_udp.h"

#include <algorithm>
#include <array>

namespace
{

namespace rb = riwo::msgbus;
using clock_t = std::chrono::steady_clock;
using duration_t = clock_t::duration;
using riwo::use_awaitable;
using namespace std::chrono_literals;

#ifdef NDEBUG
constexpr size_t small_iterations = 10'000 * riwo::test::performance_scale;
constexpr size_t large_iterations = 1'024 * riwo::test::performance_scale;
constexpr size_t lifecycle_iterations = 1'000 * riwo::test::performance_scale;
#else
constexpr size_t small_iterations = 1'000 * riwo::test::performance_scale;
constexpr size_t large_iterations = 128 * riwo::test::performance_scale;
constexpr size_t lifecycle_iterations = 100 * riwo::test::performance_scale;
#endif

void report_median(std::string_view name, size_t iterations, const auto &measure,
	std::string_view unit = "message")
{
	std::array<duration_t,3> samples {};
	for(auto &sample : samples)
		sample = measure(iterations);
	std::ranges::sort(samples);
	riwo::test::print_performance_result(name, iterations, samples[1], unit);
}

duration_t measure_local(size_t iterations, size_t payload_size, size_t subscriber_count)
{
	asio::io_context io;
	asio::io_context callbacks;
	std::vector<size_t> received(subscriber_count);
	const std::string payload(payload_size, 'x');
	auto measured = asio::co_spawn(io, [&]() -> riwo::awaitable<duration_t> {
		rb::participant domain(io, "performance");
		co_await domain.open(use_awaitable);
		std::vector<rb::subscription> subscribers;
		for(size_t index = 0; index < subscriber_count; ++index)
		{
			const std::string_view topic = index % 2 == 0 ? "data" : "#";
			subscribers.push_back(co_await domain.subscribe(topic, {.executor = callbacks.get_executor()},
				[&, index](const rb::message &incoming) {
					if( incoming.text().size() == payload.size() and incoming.text().back() == payload.back() )
						++received[index];
				}, use_awaitable));
		}
		const auto delivery = subscriber_count ? rb::reliability::reliable : rb::reliability::best_effort;
		const auto acknowledgement = subscriber_count ? rb::acknowledgement::subscribers_enqueued :
			rb::acknowledgement::backend_accepted;
		auto publisher = domain.publisher("data", {.delivery = delivery}).value();
		const auto publish_batch = [&](size_t count) -> riwo::awaitable<void> {
			for(size_t index = 0; index < count; ++index)
			{
				auto receipt = co_await publisher.publish(payload, use_awaitable);
				RIWO_TEST_CHECK(receipt.confirmed == acknowledgement);
			}
			if( subscriber_count )
			{
				callbacks.restart();
				callbacks.poll();
			}
		};
		constexpr size_t batch_size = 32;
		co_await publish_batch(batch_size);
		const auto begin = clock_t::now();
		for(size_t published = 0; published < iterations;)
		{
			const auto count = std::min(batch_size, iterations - published);
			co_await publish_batch(count);
			published += count;
		}
		const auto elapsed = clock_t::now() - begin;
		co_await domain.close(use_awaitable);
		for(auto count : received)
			RIWO_TEST_CHECK_EQ(count, iterations + batch_size);
		co_return elapsed;
	}, riwo::use_future);
	io.run();
	return measured.get();
}

duration_t measure_registration(size_t iterations)
{
	asio::io_context io;
	auto measured = asio::co_spawn(io, [&]() -> riwo::awaitable<duration_t> {
		rb::participant domain(io, "performance");
		co_await domain.open(use_awaitable);
		const auto cycle = [&]() -> riwo::awaitable<void> {
			auto subscriber = co_await domain.subscribe("data",
				[]([[maybe_unused]] const rb::message &incoming) {}, use_awaitable);
			co_await subscriber.close(use_awaitable);
		};
		co_await cycle();
		const auto begin = clock_t::now();
		for(size_t index = 0; index < iterations; ++index)
			co_await cycle();
		const auto elapsed = clock_t::now() - begin;
		co_await domain.close(use_awaitable);
		co_return elapsed;
	}, riwo::use_future);
	io.run();
	return measured.get();
}

duration_t measure_memory_commits(size_t iterations)
{
	asio::io_context io;
	auto measured = asio::co_spawn(io, [&]() -> riwo::awaitable<duration_t> {
		rb::participant bus(io, "performance");
		co_await bus.open(use_awaitable);
		const rb::topic_state::binding target {"config"};
		auto owner = co_await bus.authority_state(target, {}, use_awaitable);
		auto writer = co_await bus.replica_state(target, {.replica_id = "writer"}, use_awaitable);
		const auto initial = co_await writer.refresh(use_awaitable);
		auto revision = initial.confirmed.value().config_revision;
		std::array<std::byte, 1024> data {};
		const auto commit = [&]() -> riwo::awaitable<void> {
			data.front() ^= std::byte{1};
			writer.set(data).value();
			const auto result = co_await writer.commit(use_awaitable);
			RIWO_TEST_CHECK(result.status == rb::topic_state::commit_status::committed);
			++revision;
			RIWO_TEST_CHECK_EQ(result.version.revision, revision);
		};
		for(size_t i = 0; i < 32; ++i)
			co_await commit();
		const auto begin = clock_t::now();
		for(size_t i = 0; i < iterations; ++i)
			co_await commit();
		const auto elapsed = clock_t::now() - begin;
		co_await writer.close(use_awaitable);
		co_await owner.close(use_awaitable);
		co_await bus.close(use_awaitable);
		co_return elapsed;
	}, riwo::use_future);
	io.run();
	return measured.get();
}

duration_t measure_udp(size_t iterations, size_t payload_size)
{
	using asio::ip::udp;
	asio::io_context io;
	udp::socket port(io, udp::v4());
	port.set_option(udp::socket::reuse_address(true));
	port.bind(udp::endpoint(udp::v4(), 0));
	const auto options = riwo::test::local_udp_config({.port = port.local_endpoint().port(), .multicast_hops = 0});
	asio::steady_timer arrival(io);
	rb::message received;
	const std::string payload(payload_size, 'x');
	auto measured = asio::co_spawn(io, [&]() -> riwo::awaitable<duration_t> {
		rb::participant receiver(io, "performance");
		rb::participant sender(io, "performance");
		receiver.set_backend(rb::udp::make_backend(options)).value();
		sender.set_backend(rb::udp::make_backend(options)).value();
		co_await receiver.open(use_awaitable);
		co_await sender.open(use_awaitable);
		auto subscriber = co_await receiver.subscribe("data", [&](rb::message incoming) {
			received = std::move(incoming);
			arrival.cancel();
		}, use_awaitable);
		auto publisher = sender.publisher("data").value();
		const auto exchange = [&]() -> riwo::awaitable<void> {
			received = {};
			const auto receipt = co_await publisher.publish(payload, use_awaitable);
			if( received.bytes().empty() )
			{
				arrival.expires_after(2s);
				riwo::error_code error;
				co_await arrival.async_wait(asio::redirect_error(use_awaitable, error));
			}
			RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::backend_accepted);
			RIWO_TEST_CHECK(received.id == receipt.id and received.text() == payload);
		};
		for(size_t index = 0; index < 8; ++index)
			co_await exchange();
		const auto begin = clock_t::now();
		for(size_t index = 0; index < iterations; ++index)
			co_await exchange();
		const auto elapsed = clock_t::now() - begin;
		co_await receiver.close(use_awaitable);
		co_await sender.close(use_awaitable);
		co_return elapsed;
	}, riwo::use_future);
	io.run();
	return measured.get();
}

void local_workloads()
{
	report_median("msgbus/local best effort without subscribers, 64 B (median of 3)", small_iterations,
		[](size_t count) { return measure_local(count, 64, 0); });
	report_median("msgbus/local reliable delivery, one subscriber, 64 B (median of 3)", small_iterations,
		[](size_t count) { return measure_local(count, 64, 1); });
	report_median("msgbus/local reliable delivery, four exact/wildcard subscribers, 64 B (median of 3)",
		small_iterations, [](size_t count) { return measure_local(count, 64, 4); });
	report_median("msgbus/local reliable delivery, four exact/wildcard subscribers, 64 KiB (median of 3)",
		large_iterations, [](size_t count) { return measure_local(count, 64 * 1024, 4); });
	report_median("msgbus/local subscribe and close (median of 3)", lifecycle_iterations, measure_registration, "cycle");
	report_median("msgbus/local in-memory topic state, 1 KiB (median of 3)",
		large_iterations, measure_memory_commits, "commit");
}

void udp_workloads()
{
	report_median("msgbus/UDP send to receive, 64 B (median of 3)", 128 * riwo::test::performance_scale,
		[](size_t count) { return measure_udp(count, 64); });
	report_median("msgbus/UDP send to reassembly, 16 KiB (median of 3)", 64 * riwo::test::performance_scale,
		[](size_t count) { return measure_udp(count, 16 * 1024); });
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"msgbus local performance", local_workloads},
		{"msgbus UDP performance", udp_workloads}
	});
}
