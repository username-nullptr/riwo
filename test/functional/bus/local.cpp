// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo/bus/backend/local.h>

#include <algorithm>

namespace riwo::test::bus
{

void configuration()
{
	asio::io_context io;
	RIWO_TEST_CHECK_THROWS((rb::domain{io.get_executor(), "Bad"}), riwo::system_error);
	RIWO_TEST_CHECK_THROWS((rb::domain{asio::any_io_executor{}}), riwo::system_error);
	RIWO_TEST_CHECK(rb::set_default_backend({}).error() == rb::errc::invalid_configuration);
	rb::basic_domain<asio::io_context::executor_type> typed(io);
	RIWO_TEST_CHECK(typed.get_executor() == io.get_executor());

	auto configured = [&]() -> asio::awaitable<void> {
		rb::domain original(io);
		RIWO_TEST_CHECK(original.publisher("status").error() == asio::error::not_connected);
		auto unopened = original.subscribe("status", [](rb::message) {});
		auto unopened_reply = co_await unopened.reply(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(unopened_reply.error() == asio::error::not_connected);
		rb::set_default_backend([] { return std::unique_ptr<rb::backend>{}; }).value();
		rb::domain unavailable(io);
		rb::domain overridden(io);
		rb::set_default_backend(rb::local::make_backend).value();
		overridden.set_backend(rb::local::make_backend()).value();

		co_await original.open(use_awaitable);
		co_await overridden.open(use_awaitable);
		auto pub = original.publisher("status").value();
		auto second = overridden.publisher("status").value();
		auto failed = co_await unavailable.open(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(failed.error() == rb::errc::backend_unavailable);
		RIWO_TEST_CHECK(original.set_backend(rb::local::make_backend()).error() == rb::errc::invalid_configuration);
		co_await original.close(use_awaitable);
		co_await overridden.close(use_awaitable);
		co_await unavailable.close(use_awaitable);
		co_await typed.close(use_awaitable);
	};
	run(io, configured());
}

void default_domain_name()
{
	auto &io = riwo::io_context();
	io.restart();
	const auto initial = rb::default_domain();
	RIWO_TEST_CHECK_EQ(initial, "default");
	rb::domain original(io);

	std::string name = "plant";
	rb::set_default_domain(name);
	name.clear();
	rb::domain configured(io);
	rb::domain with_default_executor;
	rb::domain explicit_name(io, "control");
	RIWO_TEST_CHECK_THROWS(rb::set_default_domain({}), std::invalid_argument);
	RIWO_TEST_CHECK_THROWS(rb::set_default_domain("Bad"), std::invalid_argument);
	const auto current = rb::default_domain();
	rb::set_default_domain(initial);
	RIWO_TEST_CHECK_EQ(current, "plant");

	auto check_address = [](rb::domain &domain, std::string_view expected) -> asio::awaitable<void> {
		asio::io_context callbacks;
		std::string received;
		co_await domain.open(use_awaitable);
		auto sub = domain.subscribe("status", {.executor = callbacks.get_executor()},
			[&](rb::message value) { received = std::move(value.address.domain); });
		co_await sub.reply(use_awaitable);
		auto pub = domain.publisher("status").value();
		(void)co_await pub.publish("ready", use_awaitable);
		callbacks.poll();
		RIWO_TEST_CHECK_EQ(received, expected);
		co_await domain.close(use_awaitable);
	};
	auto test = [&]() -> asio::awaitable<void> {
		co_await check_address(original, initial);
		co_await check_address(configured, "plant");
		co_await check_address(with_default_executor, "plant");
		co_await check_address(explicit_name, "control");
	};
	run(io, test());
}

asio::awaitable<void> local_delivery(asio::io_context &io, asio::io_context &callbacks)
{
	std::vector<rb::diagnostic_event> diagnostics;
	rb::domain domain(io);
	rb::domain plant(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
	rb::domain other_domain(io);
	co_await domain.open(use_awaitable);
	co_await plant.open(use_awaitable);
	co_await other_domain.open(use_awaitable);
	auto pub = domain.publisher("metrics", {.delivery = rb::reliability::reliable}).value();
	error_code error;
	(void)co_await pub.publish(std::span<const std::byte>{}, {}, redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == rb::errc::no_subscribers);

	std::vector<rb::message> first;
	std::vector<rb::message> second;
	rb::subscribe_options limits;
	limits.executor = callbacks.get_executor();
	limits.queue_messages = 1;
	auto a = domain.subscribe("metrics", limits, [&](rb::message value) { first.push_back(std::move(value)); });
	limits.queue_messages = 3;
	auto b = domain.subscribe("metrics", limits, [&](rb::message value) { second.push_back(std::move(value)); });
	std::size_t cross_domain = 0;
	auto c = plant.subscribe("metrics", limits, [&](rb::message) { ++cross_domain; });
	auto d = other_domain.subscribe("metrics", limits, [&](rb::message) { ++cross_domain; });
	co_await a.reply(use_awaitable);
	co_await b.reply(use_awaitable);
	co_await c.reply(use_awaitable);
	co_await d.reply(use_awaitable);
	const std::array payload{std::byte{42}};
	auto owned = std::vector<std::byte>(payload.begin(), payload.end());
	const auto *storage = owned.data();
	const auto receipt = co_await pub.publish(std::move(owned), {}, use_awaitable);
	RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::subscribers_enqueued);
	(void)co_await pub.publish(payload, {}, redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == rb::errc::queue_full);
	(void)co_await pub.publish(payload, {std::chrono::steady_clock::now() - 1ms}, redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::timed_out);
	callbacks.poll();
	RIWO_TEST_CHECK_EQ(first.size(), std::size_t{1});
	RIWO_TEST_CHECK_EQ(second.size(), std::size_t{1});
	RIWO_TEST_CHECK_EQ(cross_domain, std::size_t{0});
	RIWO_TEST_CHECK(first.front().id == receipt.id and second.front().id == receipt.id);
	RIWO_TEST_CHECK(first.front().bytes().data() == storage);
	RIWO_TEST_CHECK(second.front().bytes().data() == storage);

	auto plant_pub = plant.publisher("metrics").value();
	const auto best = co_await plant_pub.publish(payload, {}, use_awaitable);
	RIWO_TEST_CHECK(best.confirmed == rb::acknowledgement::backend_accepted);
	RIWO_TEST_CHECK(best.id != receipt.id);
	(void)co_await plant_pub.publish(std::vector<std::byte>(limits.queue_bytes + 1),
		{}, use_awaitable);
	RIWO_TEST_CHECK_EQ(c.dropped_messages(), std::size_t{1});
	callbacks.restart();
	callbacks.poll();
	RIWO_TEST_CHECK_EQ(cross_domain, std::size_t{1});

	a.cancel();
	co_await a.close(use_awaitable);
	(void)co_await pub.publish(payload, {}, use_awaitable);
	co_await domain.close(use_awaitable);
	co_await plant.close(use_awaitable);
	co_await other_domain.close(use_awaitable);
	callbacks.restart();
	callbacks.poll();
	RIWO_TEST_CHECK_EQ(first.size(), std::size_t{1});
	RIWO_TEST_CHECK_EQ(second.size(), std::size_t{1});
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{1});
	RIWO_TEST_CHECK(diagnostics.front().error == rb::errc::queue_full);
}

void local_backend()
{
	asio::io_context io;
	asio::io_context callbacks;
	run(io, local_delivery(io, callbacks));
}

void typed_executor()
{
	asio::io_context io;
	const auto strand = asio::make_strand(io);
	using executor_t = std::remove_cv_t<decltype(strand)>;
	using domain_t = rb::basic_domain<executor_t>;
	static_assert(std::same_as<domain_t::executor_type, executor_t>);
	static_assert(std::same_as<domain_t::publisher_t, rb::basic_publisher<executor_t>>);
	static_assert(std::same_as<domain_t::subscription_t, rb::basic_subscription<executor_t>>);

	domain_t domain(strand);
	RIWO_TEST_CHECK(domain.get_executor() == strand);
	auto test = [&]() -> asio::awaitable<void> {
		auto blocked = domain.open(riwo::as_expected(riwo::use_sync));
		RIWO_TEST_CHECK(blocked.error() == make_system_error_code(std::errc::operation_would_block));

		auto pending = domain.open(use_awaitable);
		auto moved = std::move(domain);
		co_await std::move(pending);
		auto sub = moved.subscribe("typed", [](rb::message) {});
		co_await sub.reply(use_awaitable);
		auto pub = moved.publisher("typed").value();
		static_assert(std::same_as<decltype(sub), domain_t::subscription_t>);
		static_assert(std::same_as<decltype(pub), domain_t::publisher_t>);
		RIWO_TEST_CHECK(sub.get_executor() == strand and pub.get_executor() == strand);

		(void)co_await pub.publish("value", use_awaitable);
		co_await pub.close(use_awaitable);
		co_await sub.close(use_awaitable);
		co_await moved.close(use_awaitable);
	};
	auto result = asio::co_spawn(strand, test(), asio::use_future);
	io.run();
	result.get();
}

void text_delivery()
{
	asio::io_context io;
	asio::io_context callbacks;
	auto test = [&]() -> asio::awaitable<void> {
		rb::domain domain(io);
		co_await domain.open(use_awaitable);
		rb::subscribe_options subscription_options;
		subscription_options.executor = callbacks.get_executor();

		std::vector<rb::message> received;
		auto sub = domain.subscribe("text", subscription_options,
			[&](rb::message value) { received.push_back(std::move(value)); });
		co_await sub.reply(use_awaitable);
		auto pub = domain.publisher("text", {.delivery = rb::reliability::reliable}).value();

		const std::string original{"hello\0\xff\x80", 8};
		auto source = original;
		auto pending = pub.publish(source, {}, use_awaitable);
		source.front() = 'X';
		const auto receipt = co_await std::move(pending);
		RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::subscribers_enqueued);
		const auto raw = co_await pub.publish(std::array{std::byte{'x'}, std::byte{0}, std::byte{0xff}},
			{}, use_awaitable);
		const std::u16string wide{u'A', u'\0', u'\u03a9'};
		(void)co_await pub.publish(std::u16string_view(wide), use_awaitable);
		struct custom_traits : std::char_traits<char> {};
		(void)co_await pub.publish(std::basic_string_view<char, custom_traits>(original.data(), original.size()),
			use_awaitable);

		callbacks.poll();
		RIWO_TEST_CHECK_EQ(received.size(), std::size_t{4});
		RIWO_TEST_CHECK_EQ(received[0].text(), original);
		RIWO_TEST_CHECK_EQ(received[1].text(), (std::string_view{"x\0\xff", 3}));
		RIWO_TEST_CHECK(std::ranges::equal(received[2].bytes(), std::as_bytes(std::span(wide))));
		RIWO_TEST_CHECK_EQ(received[3].text(), original);
		RIWO_TEST_CHECK(received[0].id == receipt.id and received[1].id == raw.id);
		for(const auto &value : received) {
			RIWO_TEST_CHECK(value.address == (rb::topic_address{"default", "text"}));
			RIWO_TEST_CHECK(value.text().data() == reinterpret_cast<const char *>(value.bytes().data()));
		}
		RIWO_TEST_CHECK(std::ranges::equal(received[0].bytes(), std::as_bytes(std::span(original))));

		error_code error;
		auto invalid = domain.subscribe("text", {}, {});
		co_await invalid.reply(redirect_error(use_awaitable, error));
		RIWO_TEST_CHECK(error == rb::errc::invalid_configuration);
		co_await domain.close(use_awaitable);
	};
	run(io, test());
}

asio::awaitable<void> cancel_active_callback(asio::io_context &io)
{
	asio::thread_pool callbacks(1);
	auto entered = std::make_shared<std::promise<void>>();
	std::promise<void> release;
	auto callback_started = entered->get_future();
	auto callback_released = release.get_future().share();
	auto count = std::make_shared<std::atomic_size_t>(0);
	rb::domain domain(io);
	co_await domain.open(use_awaitable);
	rb::subscribe_options options;
	options.executor = callbacks.get_executor();
	auto sub = domain.subscribe("topic", options, [entered, callback_released, count](rb::message) {
		if( count->fetch_add(1) == 0 )
		{
			entered->set_value();
			callback_released.wait();
		}
	});
	co_await sub.reply(use_awaitable);
	auto pub = domain.publisher("topic").value();
	(void)co_await pub.publish(std::span<const std::byte>{}, {}, use_awaitable);
	const auto started = callback_started.wait_for(2s);
	bool cancelled = false;
	sub.cancel();
	sub.close([&](error_code) { cancelled = true; });
	(void)co_await pub.publish(std::span<const std::byte>{}, {}, use_awaitable);
	const auto completed_early = cancelled;
	release.set_value();
	co_await sub.close(use_awaitable);
	co_await domain.close(use_awaitable);
	RIWO_TEST_CHECK(started == std::future_status::ready);
	RIWO_TEST_CHECK(not completed_early and cancelled);
	RIWO_TEST_CHECK_EQ(count->load(), std::size_t{1});
}

void cancellation()
{
	asio::io_context io;
	run(io, cancel_active_callback(io));
}

} //namespace riwo::test::bus
