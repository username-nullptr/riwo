// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo/core/jthread.h>

namespace riwo::test::msgbus
{

void callback_results()
{
	asio::io_context io;
	auto exercise = []() -> riwo::awaitable<void>
	{
		using handler_t = rb::callback_handler<int(int)>;
		static_assert(not handler_t::is_handler_v<std::function<void(int)>>);
		static_assert(not handler_t::is_handler_v<std::function<riwo::awaitable<void>(int)>>);
		const handler_t empty_async(std::function<riwo::awaitable<int>(int)>{});
		RIWO_TEST_CHECK(not empty_async);

		handler_t sync = [](int value) -> short { return static_cast<short>(value + 1); };
		RIWO_TEST_CHECK((co_await sync(4)) == 5);

		handler_t async = [](const int &value) -> riwo::awaitable<short>
		{
			co_await asio::post(use_awaitable);
			co_return static_cast<short>(value + 2);
		};
		auto result = async(4);
		RIWO_TEST_CHECK((co_await std::move(result)) == 6);

		using pointer_t = std::unique_ptr<int>;
		rb::callback_handler<pointer_t(pointer_t)> move_only = [](pointer_t value) { return value; };
		auto pending_pointer = move_only(std::make_unique<int>(7));
		co_await asio::post(use_awaitable);
		const auto pointer = co_await std::move(pending_pointer);
		RIWO_TEST_CHECK(pointer and *pointer == 7);

		rb::callback_handler<std::string(std::string)> copy_value = [](const std::string &value) { return value; };
		const std::string expected(128, 'a');
		auto source = expected;
		auto pending_value = copy_value(source);
		source.assign(128, 'b');
		co_await asio::post(use_awaitable);
		RIWO_TEST_CHECK_EQ(co_await std::move(pending_value), expected);

		rb::callback_handler<int(int&)> update_reference = [](int &value) { return ++value; };
		int number = 7;
		auto pending_reference = update_reference(number);
		number = 10;
		RIWO_TEST_CHECK_EQ(co_await std::move(pending_reference), 11);
		RIWO_TEST_CHECK_EQ(number, 11);
	};
	run(io, exercise());
}

void completion_tokens()
{
	asio::io_context io;
	asio::io_context callbacks;
	asio::io_context completions;
	auto work = asio::make_work_guard(io);
	riwo::jthread worker([&](riwo::stop_token stop) {
		riwo::stop_callback stop_io(stop, [&] { io.stop(); });
		io.run();
	});

	std::vector<rb::message> received;
	rb::participant domain(io, "plant");
	domain.open();
	auto sub = domain.subscribe("status", {.executor = callbacks.get_executor()},
		[&](rb::message value) { received.push_back(std::move(value)); }, riwo::use_sync);
	auto pub = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
	const auto receipt = pub.publish("sync");
	RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::subscribers_enqueued);
	const auto [expired, failed_receipt] = pub.publish("expired",
		{std::chrono::steady_clock::now() - 1ms}, riwo::as_tuple(riwo::use_sync));
	RIWO_TEST_CHECK(expired == asio::error::timed_out);
	RIWO_TEST_CHECK(failed_receipt.id == rb::message_id{});

	std::array borrowed{std::byte{'a'}, std::byte{0}, std::byte{0xff}};
	auto pending_send = pub.publish(std::span<const std::byte>{borrowed}, riwo::deferred);
	borrowed.fill(std::byte{'x'});
	auto future = std::move(pending_send)(riwo::use_future);
	RIWO_TEST_CHECK(future.wait_for(2s) == std::future_status::ready);
	const auto deferred_receipt = future.get();

	auto completed = asio::make_work_guard(completions);
	const auto completion_strand = asio::make_strand(completions);
	std::size_t completion_count = 0;
	rb::publish_receipt callback_receipt;
	error_code callback_error;
	bool correct_executor = false;
	pub.publish("callback", asio::bind_executor(completion_strand,
		[&](error_code error, rb::publish_receipt value) {
			callback_error = error;
			callback_receipt = value;
			correct_executor = completion_strand.running_in_this_thread();
			++completion_count;
			completed.reset();
		}));
	RIWO_TEST_CHECK_EQ(completion_count, std::size_t{0});
	completions.run_for(2s);
	RIWO_TEST_CHECK_EQ(completion_count, std::size_t{1});
	RIWO_TEST_CHECK(not callback_error and correct_executor);

	callbacks.poll();
	RIWO_TEST_CHECK_EQ(received.size(), std::size_t{3});
	RIWO_TEST_CHECK(received[0].id == receipt.id and received[0].text() == "sync");
	RIWO_TEST_CHECK(received[1].id == deferred_receipt.id);
	RIWO_TEST_CHECK_EQ(received[1].text(), (std::string_view{"a\0\xff", 3}));
	RIWO_TEST_CHECK(received[2].id == callback_receipt.id and received[2].text() == "callback");
	auto retained = received[1];
	const auto view = retained.bytes();
	RIWO_TEST_CHECK(view.data() == received[1].bytes().data());
	received.clear();

	sub.close();
	error_code error;
	(void)pub.publish("unmatched", error);
	RIWO_TEST_CHECK(error == rb::errc::no_subscribers);
	RIWO_TEST_CHECK_THROWS(pub.publish("unmatched"), riwo::system_error);
	domain.close();
	RIWO_TEST_CHECK_EQ(retained.text(), (std::string_view{"a\0\xff", 3}));
	RIWO_TEST_CHECK(view[2] == std::byte{0xff});
}

void domain_shutdown()
{
	asio::io_context io;
	asio::io_context callbacks;
	asio::steady_timer release(callbacks, asio::steady_timer::time_point::max());
	std::vector<std::string> handled;
	rb::participant domain(io, "plant");
	rb::subscription sub;
	rb::publisher pub;
	auto setup = [&]() -> asio::awaitable<void> {
		co_await domain.open(use_awaitable);
		sub = co_await domain.subscribe("status", {.executor = callbacks.get_executor()},
			[&](rb::message value) -> riwo::awaitable<void> {
				handled.emplace_back(value.text());
				error_code error;
				co_await release.async_wait(redirect_error(use_awaitable, error));
				handled.emplace_back("finished");
			}, use_awaitable);
		pub = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
		(void)co_await pub.publish("active", use_awaitable);
		(void)co_await pub.publish("queued", use_awaitable);
	};
	run(io, setup());
	callbacks.poll();
	RIWO_TEST_CHECK(handled == std::vector<std::string>{"active"});

	std::vector<error_code> close_results;
	const auto closed = [&](error_code error) { close_results.push_back(error); };
	domain.shutdown();
	domain.shutdown();
	domain.close(closed);
	domain.close(closed);
	auto stopped = pub.publish("late", riwo::as_expected(riwo::use_future));
	io.restart();
	io.poll();
	RIWO_TEST_CHECK(stopped.wait_for(2s) == std::future_status::ready);
	RIWO_TEST_CHECK(stopped.get().error() == asio::error::operation_aborted);
	RIWO_TEST_CHECK(close_results.empty());

	release.cancel();
	callbacks.poll();
	io.run();
	RIWO_TEST_CHECK((handled == std::vector<std::string>{"active", "finished"}));
	RIWO_TEST_CHECK_EQ(close_results.size(), std::size_t{2});
	RIWO_TEST_CHECK(not close_results[0] and not close_results[1]);
}

} //namespace riwo::test::msgbus
