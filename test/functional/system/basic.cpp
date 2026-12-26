// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"
#include "scoped_environment.h"

#include <riwo/system.h>
#include <riwo/core/jthread.h>

#include <fstream>
#include <future>
#include <thread>

namespace
{

using namespace std::chrono_literals;
namespace fs = std::filesystem;

void environment()
{
	constexpr std::string_view key = "RIWO_TEST_SYSTEM_ENVIRONMENT";
	constexpr std::string_view first = "available/environment-value";

	RIWO_TEST_CHECK(riwo::system::environment::set(key, first));
	RIWO_TEST_CHECK(riwo::system::environment::set(key, "second", false));

	const auto value = riwo::system::environment::get(key);
	RIWO_TEST_CHECK(value and value->has_value());
	if( value and value->has_value() )
		RIWO_TEST_CHECK_EQ(**value, first);

	const auto values = riwo::system::environment::all();
	RIWO_TEST_CHECK(values and values->contains(std::string(key)));

	RIWO_TEST_CHECK(riwo::system::environment::unset(key));
	const auto removed = riwo::system::environment::get(key);
	RIWO_TEST_CHECK(removed and not removed->has_value());
}

void current_user()
{
	RIWO_TEST_CHECK(riwo::system::current_user_name());
	const auto home = riwo::system::home_directory();
	RIWO_TEST_CHECK(home and not home->empty());
	const auto expanded = riwo::system::expand_user_path("~/riwo");
	RIWO_TEST_CHECK(expanded and home and
		*expanded == (*home / "riwo").lexically_normal());
}

void application_directories()
{
	using riwo::system::app_paths;
	RIWO_TEST_CHECK(not app_paths(""));
	RIWO_TEST_CHECK(not app_paths("../riwo"));
	RIWO_TEST_CHECK(not app_paths("foo\\bar"));
	RIWO_TEST_CHECK(not app_paths("NUL.txt"));

#ifndef _WIN32
	riwo::test::scoped_environment saved {
		"HOME", "XDG_CONFIG_HOME", "XDG_DATA_HOME", "XDG_CACHE_HOME", "XDG_STATE_HOME"
	};
	const auto root = riwo::system::temp_directory::create().value();
	RIWO_TEST_CHECK(riwo::system::environment::set("HOME", root.path().string()));
	RIWO_TEST_CHECK(riwo::system::environment::set("XDG_CONFIG_HOME", (root.path() / "config").string()));
	RIWO_TEST_CHECK(riwo::system::environment::set("XDG_CACHE_HOME", "ignored-relative"));
	RIWO_TEST_CHECK(riwo::system::environment::set("XDG_STATE_HOME", (root.path() / "state").string()));
	RIWO_TEST_CHECK(riwo::system::environment::unset("XDG_DATA_HOME"));
#endif
	const auto paths = app_paths("org.riwo-test");
	RIWO_TEST_CHECK(paths);
	RIWO_TEST_CHECK(paths->config.is_absolute() and paths->data.is_absolute());
	RIWO_TEST_CHECK(paths->state.is_absolute() and paths->cache.is_absolute());
#ifdef _WIN32
	RIWO_TEST_CHECK_EQ(paths->config.filename(), fs::path("config"));
	RIWO_TEST_CHECK_EQ(paths->data.filename(), fs::path("data"));
	RIWO_TEST_CHECK_EQ(paths->cache.filename(), fs::path("cache"));
	RIWO_TEST_CHECK_EQ(paths->state.filename(), fs::path("state"));
#else
	RIWO_TEST_CHECK_EQ(paths->config, root.path() / "config/org.riwo-test");
	RIWO_TEST_CHECK_EQ(paths->data, root.path() / ".local/share/org.riwo-test");
	RIWO_TEST_CHECK_EQ(paths->state, root.path() / "state/org.riwo-test");
	RIWO_TEST_CHECK_EQ(paths->cache, root.path() / ".cache/org.riwo-test");
	RIWO_TEST_CHECK(fs::is_empty(root.path()));
#endif
}

void temporary_resources()
{
	using riwo::system::temp_directory;
	using riwo::system::temp_file;
	temp_directory root;
	RIWO_TEST_CHECK(root.path().empty() and root.remove());
	root = temp_directory::create().value();
	const auto root_path = root.path();
	fs::path kept;
	fs::path cleaned;
	{
		temp_file first;
		RIWO_TEST_CHECK(first.path().empty() and first.release().empty());
		first = temp_file::create(root_path).value();
		auto second = temp_file::create(root_path).value();
		const auto first_path = first.path();
		RIWO_TEST_CHECK(first_path.is_absolute() and fs::is_regular_file(first_path));
		RIWO_TEST_CHECK(first_path != second.path());
		cleaned = second.path();
		first = std::move(second);
		RIWO_TEST_CHECK(second.path().empty() and second.release().empty());
		RIWO_TEST_CHECK(not fs::exists(first_path) and fs::exists(cleaned));

		auto directory = temp_directory::create(root_path).value();
		std::ofstream(directory.path() / "nested") << "content";
		temp_directory moved(std::move(directory));
		RIWO_TEST_CHECK(directory.path().empty() and directory.remove());
		kept = moved.release();
		RIWO_TEST_CHECK(moved.path().empty() and moved.remove());
	}
	RIWO_TEST_CHECK(not fs::exists(cleaned));
	RIWO_TEST_CHECK(fs::exists(kept / "nested"));
	RIWO_TEST_CHECK(not temp_file::create(root_path / "missing"));
	RIWO_TEST_CHECK(root.remove());
	RIWO_TEST_CHECK(root.path().empty() and root.remove());
	RIWO_TEST_CHECK(not fs::exists(root_path));
}

void file_lock_ownership()
{
	using riwo::system::file_lock;
	auto root = riwo::system::temp_directory::create().value();
	const auto first = root.path() / "first.lock";
	const auto second = root.path() / "second.lock";

	file_lock lock;
	RIWO_TEST_CHECK(not lock.owns_lock());
	lock.unlock();
	lock = file_lock::try_lock(first).value().value();
	file_lock moved(std::move(lock));
	RIWO_TEST_CHECK(not lock.owns_lock() and moved.owns_lock());
	lock.unlock();

	lock = file_lock::try_lock(second).value().value();
	lock = std::move(moved);
	RIWO_TEST_CHECK(lock.owns_lock() and not moved.owns_lock());
	RIWO_TEST_CHECK(file_lock::try_lock(second).value().has_value());
	RIWO_TEST_CHECK(not file_lock::try_lock(first).value());

	lock.unlock();
	lock.unlock();
	RIWO_TEST_CHECK(not lock.owns_lock());
	RIWO_TEST_CHECK(file_lock::try_lock(first).value().has_value());
}

void empty_filesystem_watcher()
{
	using riwo::system::basic_filesystem_watcher;
	riwo::io_context_t context;
	riwo::system::filesystem_watcher watcher;
	RIWO_TEST_CHECK(not watcher.get_executor());
	watcher.cancel();

	auto result = watcher.wait(riwo::as_expected(riwo::use_sync));
	RIWO_TEST_CHECK(not result and result.error() == std::errc::invalid_argument);

	auto deferred = watcher.wait(riwo::deferred);
	auto root = riwo::system::temp_directory::create().value();
	watcher = riwo::system::filesystem_watcher::open(context).value();
	RIWO_TEST_CHECK(watcher.get_executor() == context.get_executor());
	auto pending = std::move(deferred)(riwo::as_expected(riwo::use_future));
	RIWO_TEST_CHECK(pending.wait_for(1s) == std::future_status::ready);
	auto failed = pending.get();
	RIWO_TEST_CHECK(not failed and failed.error() == std::errc::invalid_argument);

	basic_filesystem_watcher<riwo::io_executor_t> typed;
	static_assert(noexcept(typed.get_executor()));
	RIWO_TEST_CHECK(typed.get_executor() == riwo::get_executor());
	basic_filesystem_watcher<asio::thread_pool::executor_type> unbound;
	static_assert(not noexcept(unbound.get_executor()));
	RIWO_TEST_CHECK_THROWS(unbound.get_executor(), std::system_error);
}

void watch_filesystem_changes()
{
	using riwo::system::filesystem_change_kind;
	using filesystem_watcher = riwo::system::basic_filesystem_watcher<riwo::io_executor_t>;
	auto root = riwo::system::temp_directory::create().value();
	const auto file = root.path() / fs::path(u8"配置.ini");
	riwo::io_context_t context;
	const auto executor = context.get_executor();
	RIWO_TEST_CHECK(not filesystem_watcher::open(executor, 0ms));
	RIWO_TEST_CHECK(not filesystem_watcher::open(executor, -0.5ms));
	auto watcher = filesystem_watcher::open(context, 2.5ms).value();
	RIWO_TEST_CHECK(watcher.add_directory(root.path()));
	static_assert(std::same_as<decltype(watcher.get_executor()),riwo::io_executor_t>);
	RIWO_TEST_CHECK(watcher.get_executor() == context.get_executor());

	auto check_change = [&](filesystem_change_kind kind, const auto &change) {
		change();
		context.restart();
		filesystem_watcher::changes_t changes;
		riwo::error_code error;
		bool completed = false;
		watcher.wait([&](riwo::error_code result, filesystem_watcher::changes_t value) {
			error = result;
			changes = std::move(value);
			completed = true;
		});
		context.run_for(1s);
		if( not completed )
		{
			watcher.cancel();
			context.run();
		}
		RIWO_TEST_CHECK(completed and not error);
		RIWO_TEST_CHECK_EQ(changes.size(), 1U);
		RIWO_TEST_CHECK_EQ(changes.front().kind, kind);
		RIWO_TEST_CHECK_EQ(changes.front().path, file);
	};

	check_change(filesystem_change_kind::created, [&] {
		std::ofstream(file) << "version 1";
	});
	check_change(filesystem_change_kind::modified, [&] {
		const auto modified = fs::last_write_time(file);
		auto staging = riwo::system::temp_file::create(root.path()).value();
		std::ofstream(staging.path()) << "version 2";
		fs::last_write_time(staging.path(), modified);
		fs::rename(staging.path(), file);
	});
	check_change(filesystem_change_kind::removed, [&] {
		fs::remove(file);
	});

	context.restart();
	riwo::error_code wait_error;
	riwo::error_code duplicate_error;
	watcher.wait([&](riwo::error_code error, filesystem_watcher::changes_t) {
		wait_error = error;
	});
	watcher.wait([&](riwo::error_code error, filesystem_watcher::changes_t) {
		duplicate_error = error;
	});
	context.poll();
	std::error_code sync_error;
	const auto busy = watcher.wait(sync_error);
	RIWO_TEST_CHECK(busy.empty() and sync_error == std::errc::device_or_resource_busy);
	watcher.cancel();
	context.run();
	RIWO_TEST_CHECK_EQ(wait_error, asio::error::make_error_code(asio::error::operation_aborted));
	RIWO_TEST_CHECK(duplicate_error == std::errc::device_or_resource_busy);

	check_change(filesystem_change_kind::created, [&] {
		std::ofstream(file) << "version 3";
	});
}

void filesystem_registrations()
{
	using namespace riwo::system;
	using enum filesystem_change_kind;
	auto temp = temp_directory::create().value();
	const auto &root = temp.path();
	const auto left = root / "left";
	const auto right = root / "right";
	const auto dir = left / "nested";
	const auto original = dir / fs::path(u8"配置.txt");
	const auto moved = right / "moved.txt";
	fs::create_directories(dir);
	fs::create_directory(right);

	auto watcher = filesystem_watcher::open().value();
	RIWO_TEST_CHECK(not watcher.add_file({}));
	RIWO_TEST_CHECK(not watcher.add_file(left));
	RIWO_TEST_CHECK(not watcher.add_directory(original));
	RIWO_TEST_CHECK(not watcher.remove(original));
	RIWO_TEST_CHECK(watcher.add_directory(left));
	RIWO_TEST_CHECK(watcher.add_file(original));
	RIWO_TEST_CHECK(watcher.add_file(original));
	std::ofstream(original) << "created";
	std::ofstream(dir / "ignored") << "unwatched";
	auto batch = watcher.wait(1s);
	RIWO_TEST_CHECK(batch.size() == 1 and batch.front().path == original and batch.front().kind == created);
	RIWO_TEST_CHECK(watcher.remove(left));
	RIWO_TEST_CHECK(watcher.add_directory(left, true));
	RIWO_TEST_CHECK(watcher.add_directory(right));
	RIWO_TEST_CHECK(watcher.remove(original));
	fs::rename(original, moved);
	batch = watcher.wait(1s);
	RIWO_TEST_CHECK(batch.size() == 1 and batch.front().kind == renamed);
	RIWO_TEST_CHECK(batch.front().old_path == original and batch.front().path == moved);
	RIWO_TEST_CHECK(watcher.remove(left));
	fs::remove(moved);
	std::ofstream(original) << "ignored";
	batch = watcher.wait(1s);
	RIWO_TEST_CHECK(batch.size() == 1 and batch.front().kind == removed and batch.front().path == moved);
	fs::remove(right);
	RIWO_TEST_CHECK_EQ(watcher.wait(1s).at(0).kind, removed);
	fs::create_directory(right);
	RIWO_TEST_CHECK_EQ(watcher.wait(1s).at(0).kind, created);
}

void filesystem_native_wait()
{
	using namespace riwo::system;
	auto temp = temp_directory::create().value();
	const auto path = temp.path() / "tracked";
	std::ofstream(path) << "old";
	riwo::io_context_t context;
	auto watcher = filesystem_watcher::open(context, 10s).value();
	RIWO_TEST_CHECK(watcher.add_file(path));
	auto pending = watcher.wait(riwo::use_future);
	context.poll();
	fs::remove(path);
	context.run_for(1s);
	RIWO_TEST_CHECK(pending.wait_for(0ms) == std::future_status::ready);
	RIWO_TEST_CHECK_EQ(pending.get().at(0).kind, filesystem_change_kind::removed);

	context.restart();
	pending = watcher.wait(riwo::use_future);
	context.poll();
	RIWO_TEST_CHECK(watcher.remove(path));
	const auto another = temp.path() / "another";
	RIWO_TEST_CHECK(watcher.add_file(another));
	context.poll();
	std::ofstream(path) << "ignored";
	std::ofstream(another) << "new";
	context.run_for(1s);
	RIWO_TEST_CHECK(pending.wait_for(0ms) == std::future_status::ready);
	auto changes = pending.get();
	RIWO_TEST_CHECK(changes.size() == 1 and changes.front().path == another);

	RIWO_TEST_CHECK(watcher.remove(another));
	RIWO_TEST_CHECK(watcher.add_directory(temp.path(), true));
	auto nested = temp.path() / "new-subdirectory";
	auto child = nested / "child";
	auto observe = [&](auto action, const auto &expected, filesystem_change_kind kind) {
		context.restart();
		auto batch = watcher.wait(riwo::use_future);
		context.poll();
		action();
		context.run_for(1s);
		RIWO_TEST_CHECK(batch.wait_for(0ms) == std::future_status::ready);
		auto events = batch.get();
		RIWO_TEST_CHECK(events.size() == 1 and events.front().path == expected and events.front().kind == kind);
	};
	observe([&]{ fs::create_directory(nested); }, nested, filesystem_change_kind::created);
	observe([&]{ std::ofstream(child) << "one"; }, child, filesystem_change_kind::created);
	observe([&]{ std::ofstream(child) << "longer"; }, child, filesystem_change_kind::modified);
	observe([&]{ fs::remove(child); }, child, filesystem_change_kind::removed);
}

void filesystem_fallback()
{
	using namespace riwo::system;
	auto root = temp_directory::create().value();
	const auto path = root.path() / "missing-parent" / "file";
	riwo::io_context_t context;
	auto watcher = filesystem_watcher::open(context, 30ms).value();
	RIWO_TEST_CHECK(watcher.add_file(path));
	auto pending = watcher.wait(riwo::use_future);
	context.poll();
	// No native directory subscription was possible when the wait started.
	fs::create_directory(path.parent_path());
	std::ofstream(path) << "first";
	context.run_for(1s);
	RIWO_TEST_CHECK(pending.wait_for(0ms) == std::future_status::ready);
	RIWO_TEST_CHECK_EQ(pending.get().at(0).kind, filesystem_change_kind::created);
}

void watch_directory_sync()
{
	using riwo::system::filesystem_change_kind;
	using riwo::system::filesystem_watcher;
	using third_millisecond = riwo::duration<int,std::ratio<1,3000>>;
	static_assert(std::same_as<filesystem_watcher,riwo::system::basic_filesystem_watcher<>>);

	auto root = riwo::system::temp_directory::create().value();
	const auto file = root.path() / "config.ini";
	riwo::io_context_t context;
	RIWO_TEST_CHECK(filesystem_watcher::open());
	RIWO_TEST_CHECK(filesystem_watcher::open(0.5ns));
	RIWO_TEST_CHECK(filesystem_watcher::open(std::chrono::steady_clock::duration::max()));
	RIWO_TEST_CHECK(not filesystem_watcher::open(std::chrono::hours::max()));
	auto watcher = filesystem_watcher::open(third_millisecond(6)).value();
	RIWO_TEST_CHECK(watcher.add_directory(root.path()));

	std::ofstream(file) << "initial";
	RIWO_TEST_CHECK_EQ(watcher.wait().at(0).kind, filesystem_change_kind::created);
	std::ofstream(file) << "modified";
	RIWO_TEST_CHECK_EQ(watcher.wait(riwo::use_sync).at(0).kind, filesystem_change_kind::modified);
	fs::remove(file);
	std::error_code error = std::make_error_code(std::errc::io_error);
	const auto removed = watcher.wait(error);
	RIWO_TEST_CHECK(not error);
	RIWO_TEST_CHECK_EQ(removed.at(0).kind, filesystem_change_kind::removed);

	riwo::jthread writer([&] {
		std::this_thread::sleep_for(10ms);
		std::ofstream(file) << "recreated";
	});
	RIWO_TEST_CHECK_EQ(watcher.wait(1s).at(0).path, file);
	writer.join();

	std::ofstream(file) << "longer configuration";
	RIWO_TEST_CHECK_EQ(watcher.wait(std::chrono::steady_clock::now() + 1s).at(0).kind,
		filesystem_change_kind::modified);
	const auto expect_timeout = [&](const auto &timeout) {
		try {
			RIWO_UNUSED(watcher.wait(timeout));
			RIWO_TEST_CHECK(false);
		}
		catch(const std::system_error &exception) {
			RIWO_TEST_CHECK(exception.code() == std::errc::timed_out);
		}
	};
	expect_timeout(8ms);
	expect_timeout(std::chrono::system_clock::now() - 1s);

	fs::remove(file);
	const auto [tuple_error, tuple_changes] = watcher.wait(riwo::as_tuple(riwo::use_sync));
	RIWO_TEST_CHECK(not tuple_error);
	RIWO_TEST_CHECK_EQ(tuple_changes.at(0).kind, filesystem_change_kind::removed);

	std::ofstream(file) << "expected";
	const auto expected = watcher.wait(riwo::as_expected(riwo::use_sync));
	RIWO_TEST_CHECK(expected);
	RIWO_TEST_CHECK_EQ(expected->at(0).kind, filesystem_change_kind::created);

	auto cancel_target = filesystem_watcher::open(context.get_executor(), 10s).value();
	auto pending = std::async(std::launch::async, [&] {
		std::error_code wait_error;
		return cancel_target.wait(wait_error).empty() ? wait_error : std::error_code {};
	});
	while( pending.wait_for(5ms) != std::future_status::ready )
		cancel_target.cancel();
	RIWO_TEST_CHECK_EQ(pending.get(), asio::error::make_error_code(asio::error::operation_aborted));
}

void watch_directory_completion_tokens()
{
	using riwo::system::filesystem_change_kind;
	using riwo::system::filesystem_watcher;
	auto root = riwo::system::temp_directory::create().value();
	const auto file = root.path() / "config.ini";
	riwo::io_context_t context;
	auto watcher = filesystem_watcher::open(context.get_executor(), 2ms).value();
	RIWO_TEST_CHECK(watcher.add_directory(root.path()));

	const auto complete = [&](auto future) {
		context.restart();
		context.run_for(1s);
		RIWO_TEST_CHECK(future.wait_for(0ms) == std::future_status::ready);
		return future.get();
	};
	std::ofstream(file) << "created";
	RIWO_TEST_CHECK_EQ(complete(watcher.wait(riwo::use_future)).at(0).kind, filesystem_change_kind::created);

	std::ofstream(file) << "new contents";
	auto coroutine = asio::co_spawn(context,
		[&]() -> riwo::awaitable<filesystem_watcher::changes_t> {
			co_return co_await watcher.wait(riwo::use_awaitable);
		}, riwo::use_future);
	RIWO_TEST_CHECK_EQ(complete(std::move(coroutine)).at(0).kind, filesystem_change_kind::modified);

	auto deferred = watcher.wait(riwo::deferred);
	watcher.cancel();
	fs::remove(file);
	RIWO_TEST_CHECK_EQ(complete(std::move(deferred)(riwo::use_future)).at(0).kind,
		filesystem_change_kind::removed);

	std::ofstream(file) << "detached";
	watcher.wait(riwo::detached);
	context.restart();
	context.run();
	RIWO_TEST_CHECK_THROWS(watcher.wait(-1ms), std::system_error);

	riwo::error_code timed_error;
	auto timed = watcher.wait(riwo::redirect_time(asio::redirect_error(riwo::use_future, timed_error), 10ms));
	RIWO_TEST_CHECK(complete(std::move(timed)).empty() and timed_error == std::errc::timed_out);

	auto timed_deferred = watcher.wait(riwo::redirect_time(riwo::deferred, 10ms));
	const auto deferred_result = complete(std::move(timed_deferred)(riwo::as_expected(riwo::use_future)));
	RIWO_TEST_CHECK(not deferred_result and deferred_result.error() == std::errc::timed_out);

	asio::cancellation_signal signal;
	context.restart();
	auto cancelled = watcher.wait(asio::bind_cancellation_slot(
		signal.slot(), riwo::as_tuple(riwo::use_future)));
	context.poll();
	signal.emit(asio::cancellation_type::terminal);
	const auto [cancel_error, changes] = complete(std::move(cancelled));
	RIWO_TEST_CHECK_EQ(cancel_error, asio::error::make_error_code(asio::error::operation_aborted));
	RIWO_TEST_CHECK(changes.empty());

	fs::remove(file);
	RIWO_TEST_CHECK_EQ(watcher.wait().at(0).path, file);

	auto replaced = filesystem_watcher::open(context, 10s).value();
	context.restart();
	auto replaced_wait = replaced.wait(riwo::as_expected(riwo::use_future));
	auto transferred_wait = watcher.wait(riwo::use_future);
	context.poll();
	replaced = std::move(watcher);

	RIWO_TEST_CHECK(replaced.get_executor() == context.get_executor());
	RIWO_TEST_CHECK(not watcher.get_executor());
	watcher.cancel();
	std::error_code moved_error;
	RIWO_TEST_CHECK(watcher.wait(moved_error).empty() and moved_error == std::errc::invalid_argument);
	auto moved_wait = watcher.wait(riwo::as_expected(riwo::use_future));

	std::ofstream(file) << "transferred";
	RIWO_TEST_CHECK_EQ(complete(std::move(transferred_wait)).at(0).path, file);
	const auto replaced_result = complete(std::move(replaced_wait));
	RIWO_TEST_CHECK(not replaced_result and replaced_result.error() == asio::error::operation_aborted);
	RIWO_TEST_CHECK(moved_wait.wait_for(1s) == std::future_status::ready);
	const auto moved_result = moved_wait.get();
	RIWO_TEST_CHECK(not moved_result and moved_result.error() == std::errc::invalid_argument);
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"environment", environment},
		{"user", current_user},
		{"application directories", application_directories},
		{"temporary resources", temporary_resources},
		{"file lock ownership", file_lock_ownership},
		{"empty filesystem watcher", empty_filesystem_watcher},
		{"watch filesystem changes", watch_filesystem_changes},
		{"filesystem registrations", filesystem_registrations},
		{"native filesystem wait", filesystem_native_wait},
		{"filesystem fallback", filesystem_fallback},
		{"watch directory synchronously", watch_directory_sync},
		{"watch directory completion tokens", watch_directory_completion_tokens},
	});
}
