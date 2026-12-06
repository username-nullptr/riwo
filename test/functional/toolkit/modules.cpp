// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/toolkit/modules.h>

namespace
{

using modules = riwo::toolkit::modules;

void rollback()
{
	std::mutex mutex;
	std::vector<std::string> order;
	size_t skipped_stops = 0;
	riwo::toolkit::modules::reg_init("database", [&]
	{
		std::scoped_lock lock(mutex);
		order.emplace_back("database");
		return true;
	});
	riwo::toolkit::modules::reg_init("service", {
		.parents = {"database"}
	}, [&](const riwo::string_vector &arguments)
	{
		RIWO_TEST_CHECK_EQ(arguments.size(), 2U);
		std::scoped_lock lock(mutex);
		order.emplace_back("service");
	});
	riwo::toolkit::modules::reg_init("failing", [] { return false; });
	riwo::toolkit::modules::reg_init("blocked", {
		.parents = {"failing"}
	}, [] {});
	riwo::toolkit::modules::reg_init("orphan", {
		.parents = {"missing-parent"}
	}, [] {});
	modules::reg_init("throws", {.parents = {"service"}}, [] {
		throw std::runtime_error("startup error");
	});
	modules::reg_deinit("database", [&] { order.emplace_back("stop database"); });
	modules::reg_deinit("service", [&] {
		order.emplace_back("stop service");
		throw std::runtime_error("cleanup error");
	});
	modules::reg_deinit("throws", [&] { ++skipped_stops; });
	modules::reg_deinit("failing", [&] { ++skipped_stops; });
	modules::reg_deinit("blocked", [&] { ++skipped_stops; });
	modules::reg_deinit("standalone", [&] { ++skipped_stops; });
	RIWO_TEST_CHECK_THROWS(
		riwo::toolkit::modules::reg_init("database", [] {}),
		riwo::runtime_error
	);
	RIWO_TEST_CHECK_THROWS(
		riwo::toolkit::modules::reg_init("", [] {}),
		riwo::runtime_error
	);

	const auto graph = riwo::toolkit::modules::sprint();
	RIWO_TEST_CHECK(graph.find("database") != std::string::npos);
	RIWO_TEST_CHECK(graph.find("service") != std::string::npos);
	auto unexpected = riwo::toolkit::modules::do_init(
		riwo::string_vector {"--test", "value"}
	);
	RIWO_TEST_CHECK_EQ(unexpected.failures, (std::vector<std::string>{"failing", "throws"}));
	RIWO_TEST_CHECK_EQ(unexpected.unregistered,
		std::vector<std::string> {"missing-parent"});
	std::ranges::sort(unexpected.children);
	RIWO_TEST_CHECK_EQ(unexpected.children,
		(std::vector<std::string> {"blocked", "orphan"}));
	RIWO_TEST_CHECK_EQ(unexpected.rollback_failures, std::vector<std::string>{"service"});
	RIWO_TEST_CHECK_EQ(skipped_stops, 0U);
	RIWO_TEST_CHECK_THROWS(std::rethrow_exception(unexpected.startup_exceptions.at("throws")), std::runtime_error);
	RIWO_TEST_CHECK_EQ(order, (std::vector<std::string>{"database", "service", "stop service", "stop database"}));
	RIWO_TEST_CHECK(modules::do_stop().failures.empty());
}

void shutdown()
{
	RIWO_TEST_CHECK(modules::do_init().failures.empty());
	RIWO_TEST_CHECK(not modules::do_stop().busy);
	std::promise<void> database_started;
	std::promise<void> release_database;
	auto start_signal = database_started.get_future();
	auto release_signal = release_database.get_future();
	std::vector<std::string> stopped;
	bool cache_ready = false;
	modules::reg_deinit("database", [&] { stopped.emplace_back("database"); });
	modules::reg_init("database", {.children = {"service", "flush"}}, [&] {
		database_started.set_value();
		release_signal.wait();
	});
	modules::reg_init("cache", [&] { cache_ready = true; });
	modules::reg_init("service", {.parents = {"database", "cache", "flush"}}, [&] {
		RIWO_TEST_CHECK(cache_ready);
	});
	modules::reg_deinit("flush", [&] { stopped.emplace_back("flush"); });
	modules::reg_deinit("service", [&] {
		RIWO_TEST_CHECK(modules::do_stop().busy);
		stopped.emplace_back("service");
	});
	auto startup = modules::do_init(riwo::use_future);
	const auto busy = start_signal.wait_for(std::chrono::seconds(5)) == std::future_status::ready and
		modules::do_stop().busy;
	release_database.set_value();
	RIWO_TEST_CHECK(busy);
	const auto started = startup.get();
	RIWO_TEST_CHECK(started.failures.empty());
	RIWO_TEST_CHECK(started.unregistered.empty());
	RIWO_TEST_CHECK(started.children.empty());
	RIWO_TEST_CHECK(stopped.empty());
	RIWO_TEST_CHECK(modules::do_stop().failures.empty());
	RIWO_TEST_CHECK(modules::do_stop().failures.empty());
	RIWO_TEST_CHECK_EQ(stopped, (std::vector<std::string>{"service", "flush", "database"}));
}

void standalone_deinit()
{
	bool started = false;
	std::vector<std::string> stopped;
	modules::reg_init("paired", [&] { started = true; });
	modules::reg_deinit("paired", [&] { stopped.emplace_back("paired"); });
	modules::reg_deinit("standalone", [&] { stopped.emplace_back("standalone"); });
	RIWO_TEST_CHECK_THROWS(modules::reg_deinit("standalone", [] {}), riwo::runtime_error);
	RIWO_TEST_CHECK(modules::sprint().find("standalone [Deinit]") != std::string::npos);
	const auto shutdown = modules::do_stop();
	RIWO_TEST_CHECK(not shutdown.busy);
	RIWO_TEST_CHECK(shutdown.failures.empty());
	RIWO_TEST_CHECK(not started);
	RIWO_TEST_CHECK_EQ(stopped, std::vector<std::string>{"standalone"});
	RIWO_TEST_CHECK(modules::do_stop().failures.empty());
	RIWO_TEST_CHECK_EQ(stopped, std::vector<std::string>{"standalone"});
}

void circular_dependencies()
{
	modules::reg_init("first", {.parents = {"second"}}, [] { RIWO_TEST_CHECK(false); });
	modules::reg_init("second", {.parents = {"first"}}, [] { RIWO_TEST_CHECK(false); });
	RIWO_TEST_CHECK(modules::sprint().find("Circular") != std::string::npos);
	RIWO_TEST_CHECK_THROWS(modules::do_init(), riwo::runtime_error);
}

} //namespace

int main(int argc, const char *const argv[])
{
	if( argc > 1 and std::string_view(argv[1]) == "shutdown" )
		shutdown();
	else if( argc > 1 and std::string_view(argv[1]) == "deinit-only" )
		standalone_deinit();
	else if( argc > 1 and std::string_view(argv[1]) == "cycle" )
		circular_dependencies();
	else
		rollback();
	return 0;
}
