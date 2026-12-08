// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "benchmark.h"
#include "test.h"

#include <riwo/msgbus.h>
#include <riwo/msgbus/backend/dbus.h>
#include <riwo/msgbus/backend/local.h>
#include <riwo/msgbus/backend/shm.h>

#include <algorithm>
#include <array>
#include <future>
#include <optional>
#include <random>

namespace
{

namespace rb = riwo::msgbus;
using clock_t = std::chrono::steady_clock;
using riwo::use_awaitable;
using namespace std::chrono_literals;

constexpr size_t largest_payload = 64 * 1024;

struct workload
{
	size_t payload_bytes;
	size_t subscribers;
	size_t window;
	size_t iterations;
};

constexpr std::array workloads {
	workload{64, 1, 1, 128},
	workload{64, 4, 64, 4096},
	workload{4096, 4, 64, 2048},
	workload{largest_payload, 1, 16, 512}
};

struct observation
{
	clock_t::time_point started {};
	clock_t::time_point delivered {};
	rb::message_id received {};
};

struct sample
{
	clock_t::duration elapsed {};
	std::vector<clock_t::duration> latencies;
};

sample measure(const std::string &domain, workload load, const auto &make_backend, bool in_process)
{
	asio::io_context io;
	asio::steady_timer arrived(io);
	const std::string payload(load.payload_bytes, 'x');
	const auto count = load.iterations * riwo::test::performance_scale;
	const auto warmup = load.window;
	std::vector<observation> log(count + warmup);
	std::vector<rb::message_id> receipts(log.size());
	std::vector<size_t> next(load.subscribers);
	size_t callbacks = 0;
	size_t target = 0;
	bool invalid = false;
	sample result;
	result.latencies.reserve(count);

	auto done = asio::co_spawn(io, [&]() -> riwo::awaitable<void> {
		rb::participant receiver(io, domain);
		receiver.set_backend(make_backend()).value();
		co_await receiver.open(use_awaitable);
		std::optional<rb::participant> remote;
		if( not in_process )
		{
			remote.emplace(io, domain);
			remote->set_backend(make_backend()).value();
			co_await remote->open(use_awaitable);
		}

		std::vector<rb::subscription> subscriptions;
		for(size_t index = 0; index < load.subscribers; ++index)
		{
			subscriptions.push_back(co_await receiver.subscribe(index % 2 == 0 ? "data" : "#",
				[&, index](const rb::message &message)
				{
					const auto position = next[index]++;
					if( position >= log.size() or message.source.domain != domain or
						message.source.topic != "data" or message.bytes().size() != payload.size() or
						message.text().front() != payload.front() or message.text().back() != payload.back() )
						invalid = true;
					else
					{
						auto &seen = log[position];
						invalid |= seen.started == clock_t::time_point{} or
							(seen.delivered != clock_t::time_point{} and seen.received != message.id);
						seen.received = message.id;
						seen.delivered = clock_t::now();
					}
					if( ++callbacks == target or invalid )
						arrived.cancel();
				}, use_awaitable));
		}
		auto publisher = (remote ? *remote : receiver).publisher("data").value();
		const auto exchange = [&](size_t first, size_t end) -> riwo::awaitable<void> {
			target = end * load.subscribers;
			for(auto index = first; index < end; ++index)
			{
				log[index].started = clock_t::now();
				const auto receipt = co_await publisher.publish(payload, use_awaitable);
				RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::backend_accepted);
				receipts[index] = receipt.id;
			}
			if( callbacks < target and not invalid )
			{
				arrived.expires_after(3s);
				riwo::error_code error;
				co_await arrived.async_wait(asio::redirect_error(use_awaitable, error));
			}
			RIWO_TEST_CHECK(not invalid);
			RIWO_TEST_CHECK_EQ(callbacks, target);
		};

		co_await exchange(0, warmup);
		const auto begin = clock_t::now();
		for(size_t first = warmup; first < log.size();)
		{
			const auto end = first + std::min(load.window, log.size() - first);
			co_await exchange(first, end);
			first = end;
		}
		result.elapsed = clock_t::now() - begin;
		if( remote )
			co_await remote->close(use_awaitable);
		co_await receiver.close(use_awaitable);
		RIWO_TEST_CHECK(not invalid);
		RIWO_TEST_CHECK_EQ(callbacks, target);
		for(const auto &subscription : subscriptions)
			RIWO_TEST_CHECK_EQ(subscription.dropped_messages(), size_t{0});
		for(size_t index = 0; index < log.size(); ++index)
		{
			RIWO_TEST_CHECK(log[index].received == receipts[index]);
			if( index >= warmup )
				result.latencies.push_back(log[index].delivered - log[index].started);
		}
	}, riwo::use_future);
	io.run();
	done.get();
	return result;
}

void benchmarks(std::string_view backend, const auto &make_backend, bool in_process = false)
{
	std::random_device random;
	const auto domain = "perf-ipc-" + std::to_string(random()) + "-" + std::to_string(random());
	for(const auto load : workloads)
	{
		std::array<sample, 3> samples;
		for(auto &sample : samples)
			sample = measure(domain, load, make_backend, in_process);
		std::ranges::sort(samples, {}, &sample::elapsed);
		auto &median = samples[1];
		std::ranges::sort(median.latencies);
		const auto count = median.latencies.size();
		const auto label = std::string("msgbus/") + std::string(backend) + " " +
			std::to_string(load.payload_bytes) + " B, " + std::to_string(load.subscribers) +
			" subscribers, window " + std::to_string(load.window);
		riwo::test::print_performance_result(label + " (median of 3)", count, median.elapsed, "publish");
		const auto seconds = std::chrono::duration<double>(median.elapsed).count();
		const auto delivery_rate = static_cast<double>(count * load.subscribers) / seconds;
		const auto mib_per_second = delivery_rate * static_cast<double>(load.payload_bytes) / (1024.0 * 1024.0);
		const auto latency_us = [&](size_t percentile) {
			const auto rank = ((count - 1) / 100) * percentile + ((count - 1) % 100) * percentile / 100;
			return std::chrono::duration<double, std::micro>(median.latencies[rank]).count();
		};
		std::cout << "[PERF] " << label << ": " << delivery_rate << " deliveries/s, " << mib_per_second
			<< " delivered MiB/s, last-callback latency p50/p95/p99 "
			<< latency_us(50) << '/' << latency_us(95) << '/' << latency_us(99) << " us\n" << std::flush;
	}
}

void local_performance()
{
	benchmarks("local", rb::local::make_backend, true);
}

void shm_performance()
{
	RIWO_TEST_CHECK(rb::shm::available());
	benchmarks("shm", [] {
		return rb::shm::make_backend({
			.max_payload_bytes = largest_payload, .queue_messages = 128, .poll_interval = 1ms
		});
	});
}

void dbus_performance()
{
	benchmarks("dbus", [] {
		return rb::dbus::make_backend({.max_payload_bytes = largest_payload, .poll_interval = 1ms});
	});
}

} //namespace

int main(int argc, const char *const argv[])
{
#ifndef _WIN32
	const riwo::test::temporary_directory directory;
	if( ::setenv("TMPDIR", directory.path().c_str(), 1) != 0 )
	{
		std::cerr << "Could not set the shared-memory benchmark directory\n";
		return 1;
	}
#endif //_WIN32
	const riwo::test::test_case local{"IPC local baseline", local_performance};
	const riwo::test::test_case shm{"shared memory IPC performance", shm_performance};
	if( not rb::dbus::available() )
		return riwo::test::run(argc, argv, {local, shm});
	return riwo::test::run(argc, argv, {local, shm, {"D-Bus IPC performance", dbus_performance}});
}
