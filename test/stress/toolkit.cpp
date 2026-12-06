// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/toolkit/signal_slot.h>

namespace
{

std::atomic_size_t *signal_count = nullptr;

void count_signal(size_t value)
{
	signal_count->fetch_add(value, std::memory_order_relaxed);
}

void low_load_toolkit_lifecycle_repetition()
{
	const size_t signal_rounds = 5'000 * RIWO_STRESS_SCALE;
	size_t signal_received = 0;
	for(size_t round = 0; round < signal_rounds; ++round)
	{
		riwo::toolkit::signal<void(size_t)> signal;
		signal.connect([&](size_t value) { signal_received += value; });
		signal(size_t {1});
		signal.block();
		signal(size_t {1});
		signal.block(false);
		signal.disconnect();
		signal(size_t {1});
	}
	RIWO_TEST_CHECK_EQ(signal_received, signal_rounds);
}

void concurrent_signal_pressure()
{
	riwo::toolkit::signal<void(size_t)> signal;
	std::atomic_size_t received {0};
	signal_count = &received;
	signal.connect(count_signal);
	constexpr size_t emitter_count = 4;
	constexpr size_t mutator_count = 2;
	const size_t emissions_per_thread = 25'000 * RIWO_STRESS_SCALE;
	std::atomic_size_t ready {0};
	std::atomic_bool start {false};
	std::array<std::thread,emitter_count> emitters;
	for(auto &emitter : emitters)
	{
		emitter = std::thread([&]
		{
			ready.fetch_add(1, std::memory_order_release);
			while(not start.load(std::memory_order_acquire))
				std::this_thread::yield();
			for(size_t index = 0; index < emissions_per_thread; ++index)
				signal(size_t {1});
		});
	}
	std::array<std::thread,mutator_count> mutators;
	for(auto &mutator : mutators)
	{
		mutator = std::thread([&]
		{
			ready.fetch_add(1, std::memory_order_release);
			while(not start.load(std::memory_order_acquire))
				std::this_thread::yield();
			for(size_t index = 0; index < emissions_per_thread / 20; ++index)
			{
				signal.disconnect();
				signal.connect(count_signal);
			}
		});
	}
	while(ready.load(std::memory_order_acquire) != emitter_count + mutator_count)
		std::this_thread::yield();
	start.store(true, std::memory_order_release);
	for(auto &emitter : emitters)
		emitter.join();
	for(auto &mutator : mutators)
		mutator.join();
	signal.disconnect();
	const auto before = received.load();
	signal(size_t {1});
	RIWO_TEST_CHECK_EQ(received.load(), before);
	RIWO_TEST_CHECK(before <= emitter_count * emissions_per_thread);
	signal_count = nullptr;
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"low-load Toolkit lifecycle repetition",
			low_load_toolkit_lifecycle_repetition},
		{"concurrent signal pressure", concurrent_signal_pressure},
	});
}
