// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo/msgbus/backend/local.h>

#include <algorithm>
#include <string_view>

namespace riwo::test::msgbus
{

void address_validation()
{
	asio::io_context io;
	const std::array invalid_domains{
		std::string{}, std::string(129, 'a'), std::string{"Upper"}, std::string{"a/b"},
		std::string{"a b"}, std::string{"a\0b", 3}, std::string{"\xff"}
	};
	for(const auto &name : invalid_domains) {
		try {
			rb::participant invalid(io, name);
			RIWO_TEST_CHECK(false);
		}
		catch(const riwo::system_error &error) {
			RIWO_TEST_CHECK(error.code() == rb::errc::invalid_configuration);
		}
	}

	const std::string domain_name = "plant-0._" + std::string(119, 'a');
	const std::string longest_topic = "Sensor/Raw-0._/" + std::string(1009, 'a');
	rb::participant domain(io, domain_name);
	RIWO_TEST_CHECK(domain.set_backend({}).error() == rb::errc::invalid_configuration);
	auto test = [&]() -> asio::awaitable<void> {
		co_await domain.open(use_awaitable);
		const auto ignore = []([[maybe_unused]] rb::message incoming) {};
		const std::array invalid_topics{
			std::string{}, std::string(1025, 'a'), std::string{"/first"}, std::string{"last/"},
			std::string{"two//parts"}, std::string{"a/#"}, std::string{"a/*"},
			std::string{"a b"}, std::string{"a\0b", 3}, std::string{"\xff"}
		};
		for(const auto &topic : invalid_topics) {
			RIWO_TEST_CHECK(domain.publisher(topic).error() == rb::errc::invalid_topic);
			auto result = co_await domain.subscribe(topic, ignore, riwo::as_expected(use_awaitable));
			RIWO_TEST_CHECK(result.error() == rb::errc::invalid_topic);
		}
		const std::array invalid_options{
			rb::subscribe_options{.executor = asio::any_io_executor{}},
			rb::subscribe_options{.queue_messages = 0},
			rb::subscribe_options{.queue_bytes = 0}
		};
		for(const auto &options : invalid_options) {
			auto result = co_await domain.subscribe(longest_topic, options, ignore, riwo::as_expected(use_awaitable));
			RIWO_TEST_CHECK(result.error() == rb::errc::invalid_configuration);
		}
		RIWO_TEST_CHECK(domain.publisher(longest_topic, {.delivery = static_cast<rb::reliability>(2)}).error()
			== rb::errc::invalid_configuration);

		asio::io_context callbacks;
		std::vector<rb::address> received;
		auto sub = co_await domain.subscribe(longest_topic, {.executor = callbacks.get_executor()},
			[&](rb::message value) { received.push_back(std::move(value.source)); }, use_awaitable);
		auto pub = domain.publisher(longest_topic, {.delivery = rb::reliability::reliable}).value();
		auto different_case = longest_topic;
		different_case.front() = 's';
		auto other = domain.publisher(different_case, {.delivery = rb::reliability::reliable}).value();
		auto unmatched = co_await other.publish("", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(unmatched.error() == rb::errc::no_subscribers);
		(void)co_await pub.publish("", use_awaitable);
		callbacks.poll();
		RIWO_TEST_CHECK((received == std::vector<rb::address>{{domain_name, longest_topic}}));
		co_await domain.close(use_awaitable);
	};
	run(io, test());
}

void configuration()
{
	asio::io_context io;
	RIWO_TEST_CHECK_THROWS((rb::participant{io.get_executor(), "Bad"}), riwo::system_error);
	RIWO_TEST_CHECK_THROWS((rb::participant{asio::any_io_executor{}}), riwo::system_error);
	RIWO_TEST_CHECK(rb::set_default_backend({}).error() == rb::errc::invalid_configuration);
	rb::basic_participant<asio::io_context::executor_type> typed(io);
	RIWO_TEST_CHECK(typed.get_executor() == io.get_executor());

	auto configured = [&]() -> asio::awaitable<void> {
		rb::participant original(io);
		RIWO_TEST_CHECK(original.publisher("status").error() == asio::error::not_connected);
		auto unopened = original.subscribe("status", []([[maybe_unused]] rb::message incoming) {});
		auto unopened_registration = co_await unopened.wait_registered(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(unopened_registration.error() == asio::error::not_connected);
		rb::set_default_backend([] { return std::unique_ptr<rb::backend>{}; }).value();
		rb::participant unavailable(io);
		rb::participant overridden(io);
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
	rb::participant original(io);

	rb::set_default_domain('p');
	RIWO_TEST_CHECK_EQ(rb::default_domain(), "p");
	std::string name = "plant";
	rb::set_default_domain(name);
	name.clear();
	rb::participant configured(io);
	rb::participant with_default_executor;
	rb::participant explicit_name(io, "control");
	rb::participant short_name('c');
	RIWO_TEST_CHECK_THROWS(rb::set_default_domain({}), std::invalid_argument);
	RIWO_TEST_CHECK_THROWS(rb::set_default_domain("Bad"), std::invalid_argument);
	const auto current = rb::default_domain();
	rb::set_default_domain(initial);
	RIWO_TEST_CHECK_EQ(current, "plant");

	auto check_address = [](rb::participant &domain, std::string_view expected) -> asio::awaitable<void> {
		asio::io_context callbacks;
		std::string received;
		co_await domain.open(use_awaitable);
		auto sub = domain.subscribe("status", {.executor = callbacks.get_executor()},
			[&](rb::message value) { received = std::move(value.source.domain); });
		co_await sub.wait_registered(use_awaitable);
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
		co_await check_address(short_name, "c");
	};
	run(io, test());
}

void simple_interface()
{
	asio::io_context io;
	asio::io_context callbacks;
	rb::domain default_bus(io);
	rb::participant named(io, "simple-named");
	rb::participant replacement(io, "simple-named");
	const rb::address default_address{.topic = "status"};
	const rb::address named_address{.domain = "simple-named", .topic = "status"};
	const rb::subscribe_options options{.executor = callbacks.get_executor()};
	std::vector<rb::message> default_messages;
	std::vector<rb::message> original_messages;
	std::vector<rb::message> replacement_messages;

	auto test = [&]() -> asio::awaitable<void> {
		co_await default_bus.open(use_awaitable);
		co_await named.open(use_awaitable);
		co_await replacement.open(use_awaitable);
		rb::set_domain(default_bus);
		rb::set_domain(named);

		auto all = rb::subscribe(options,
			[&](rb::message value) { default_messages.push_back(std::move(value)); });
		co_await all.wait_registered(use_awaitable);
		auto original = co_await rb::subscribe(named_address, options,
			[&](rb::message value) { original_messages.push_back(std::move(value)); }, use_awaitable);
		auto current = co_await replacement.subscribe("status", options,
			[&](rb::message value) { replacement_messages.push_back(std::move(value)); }, use_awaitable);

		const auto sent = co_await rb::publish(default_address, "default", use_awaitable);
		rb::publisher direct;
		direct.open(default_bus, "other").value();
		(void)co_await direct.publish("direct", use_awaitable);

		std::string original_payload = "original";
		auto pending = rb::publish(named_address, std::string_view(original_payload), riwo::deferred);
		original_payload.front() = 'X';
		rb::set_domain(replacement);
		rb::unset_domain(named.domain());
		(void)co_await std::move(pending)(use_awaitable);
		(void)co_await rb::publish(named_address, "replacement", rb::publish_options{}, use_awaitable);

		const auto initial_default = rb::default_domain();
		rb::set_default_domain(named_address.domain);
		auto new_default = rb::publish(default_address, "new default", riwo::deferred);
		rb::set_default_domain(initial_default);
		(void)co_await std::move(new_default)(use_awaitable);

		callbacks.poll();
		RIWO_TEST_CHECK_EQ(default_messages.size(), 2U);
		RIWO_TEST_CHECK_EQ(default_messages.front().source.domain, initial_default);
		RIWO_TEST_CHECK(default_messages.front().id == sent.id);
		RIWO_TEST_CHECK_EQ(default_messages.back().text(), "direct");
		RIWO_TEST_CHECK_EQ(original_messages.size(), 1U);
		RIWO_TEST_CHECK_EQ(original_messages.front().text(), "original");
		RIWO_TEST_CHECK_EQ(replacement_messages.size(), 2U);
		RIWO_TEST_CHECK_EQ(replacement_messages.front().text(), "replacement");
		RIWO_TEST_CHECK_EQ(replacement_messages.back().text(), "new default");

		rb::unset_domain(named_address.domain);
		rb::unset_domain(std::string_view{});
		auto missing = co_await rb::publish(default_address, "missing", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(missing.error() == asio::error::operation_aborted);
		auto unsubscribed = rb::subscribe(named_address, [](rb::message) {});
		auto registration = co_await unsubscribed.wait_registered(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(registration.error() == asio::error::operation_aborted);

		co_await default_bus.close(use_awaitable);
		co_await named.close(use_awaitable);
		co_await replacement.close(use_awaitable);
	};
	run(io, test());
}

asio::awaitable<void> local_delivery(asio::io_context &io, asio::io_context &callbacks)
{
	std::vector<rb::diagnostic_event> diagnostics;
	rb::participant domain(io);
	rb::participant plant(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
	rb::participant other_domain(io);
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
	auto c = plant.subscribe("metrics", limits, [&]([[maybe_unused]] rb::message incoming) { ++cross_domain; });
	auto d = other_domain.subscribe("metrics", limits, [&]([[maybe_unused]] rb::message incoming) { ++cross_domain; });
	co_await a.wait_registered(use_awaitable);
	co_await b.wait_registered(use_awaitable);
	co_await c.wait_registered(use_awaitable);
	co_await d.wait_registered(use_awaitable);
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

void queue_limits()
{
	asio::io_context io;
	asio::io_context callbacks;
	std::vector<rb::diagnostic_event> diagnostics;
	auto test = [&]() -> asio::awaitable<void> {
		std::vector<rb::message> small_queue;
		std::vector<rb::message> large_queue;
		std::array<std::vector<rb::message_id>,8> other_queues;
		rb::participant domain(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
		co_await domain.open(use_awaitable);
		auto best = domain.publisher("status").value();
		const auto unmatched = co_await best.publish("no subscribers", use_awaitable);
		RIWO_TEST_CHECK(unmatched.confirmed == rb::acknowledgement::backend_accepted);

		auto small = co_await domain.subscribe("#",
			{.executor = callbacks.get_executor(), .queue_messages = 2, .queue_bytes = 3},
			[&](rb::message value) { small_queue.push_back(std::move(value)); }, use_awaitable);
		auto large = co_await domain.subscribe("status", {.executor = callbacks.get_executor()},
			[&](rb::message value) { large_queue.push_back(std::move(value)); }, use_awaitable);
		// Put the constrained wildcard after enough exact matches to exercise the overflow path.
		std::vector<rb::subscription> other_subscribers;
		other_subscribers.reserve(other_queues.size());
		for(auto &queue : other_queues)
		{
			other_subscribers.push_back(co_await domain.subscribe("status", {.executor = callbacks.get_executor()},
				[&queue](const rb::message &value) { queue.push_back(value.id); }, use_awaitable));
		}
		auto reliable = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
		const auto full = co_await reliable.publish("123", use_awaitable);
		auto rejected_bytes = co_await reliable.publish("x", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(rejected_bytes.error() == rb::errc::queue_full);
		RIWO_TEST_CHECK_EQ(small.dropped_messages(), std::size_t{0});
		const auto dropped = co_await best.publish("x", use_awaitable);
		RIWO_TEST_CHECK(dropped.confirmed == rb::acknowledgement::backend_accepted);
		const auto empty = co_await reliable.publish("", use_awaitable);
		auto rejected_count = co_await reliable.publish("", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(rejected_count.error() == rb::errc::queue_full);
		RIWO_TEST_CHECK_EQ(small.dropped_messages(), std::size_t{1});
		RIWO_TEST_CHECK_EQ(large.dropped_messages(), std::size_t{0});
		RIWO_TEST_CHECK(small_queue.empty() and large_queue.empty());

		callbacks.poll();
		RIWO_TEST_CHECK_EQ(small_queue.size(), std::size_t{2});
		RIWO_TEST_CHECK_EQ(large_queue.size(), std::size_t{3});
		RIWO_TEST_CHECK(small_queue[0].id == full.id and large_queue[0].id == full.id);
		RIWO_TEST_CHECK(large_queue[1].id == dropped.id);
		RIWO_TEST_CHECK(small_queue[1].id == empty.id and large_queue[2].id == empty.id);
		RIWO_TEST_CHECK(small_queue[1].bytes().empty());

		const auto recovered = co_await reliable.publish("456", use_awaitable);
		callbacks.restart();
		callbacks.poll();
		RIWO_TEST_CHECK_EQ(small_queue.size(), std::size_t{3});
		RIWO_TEST_CHECK_EQ(large_queue.size(), std::size_t{4});
		RIWO_TEST_CHECK_EQ(small_queue.back().text(), "456");
		const std::vector expected{full.id, dropped.id, empty.id, recovered.id};
		for(const auto &queue : other_queues)
			RIWO_TEST_CHECK(queue == expected);
		co_await domain.close(use_awaitable);
		RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{1});
		RIWO_TEST_CHECK(diagnostics[0].error == rb::errc::queue_full);
		RIWO_TEST_CHECK(diagnostics[0].address == (rb::address{"plant", "status"}));
		RIWO_TEST_CHECK(diagnostics[0].id == dropped.id);
	};
	run(io, test());
}

void wildcard_subscription()
{
	asio::io_context io;
	asio::io_context callbacks;
	auto test = [&]() -> asio::awaitable<void> {
		rb::participant domain(io, "plant");
		rb::participant isolated(io, "plant");
		co_await domain.open(use_awaitable);
		co_await isolated.open(use_awaitable);
		RIWO_TEST_CHECK(domain.publisher("*").error() == rb::errc::invalid_topic);
		RIWO_TEST_CHECK(domain.publisher("#").error() == rb::errc::invalid_topic);
		auto empty = domain.subscribe(std::string_view{}, []([[maybe_unused]] rb::message incoming) {});
		auto invalid = co_await empty.wait_registered(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(invalid.error() == rb::errc::invalid_topic);

		const rb::subscribe_options options{.executor = callbacks.get_executor(), .queue_messages = 1};
		std::size_t exact_count = 0;
		std::vector<std::string> star_topics;
		std::vector<std::string> hash_topics;
		auto exact = co_await domain.subscribe("metrics", options, [&]([[maybe_unused]] rb::message incoming) { ++exact_count; }, use_awaitable);
		auto star = co_await domain.subscribe(options,
			[&](rb::message value) { star_topics.push_back(std::move(value.source.topic)); }, use_awaitable);
		auto hash = co_await domain.subscribe('#', options,
			[&](rb::message value) { hash_topics.push_back(std::move(value.source.topic)); }, use_awaitable);

		auto separate = isolated.publisher("metrics").value();
		(void)co_await separate.publish("isolated", use_awaitable);
		auto metrics = domain.publisher("metrics", {.delivery = rb::reliability::reliable}).value();
		auto status = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
		(void)co_await metrics.publish("first", use_awaitable);
		auto full = co_await status.publish("full", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(full.error() == rb::errc::queue_full);
		callbacks.poll();
		RIWO_TEST_CHECK_EQ(exact_count, std::size_t{1});
		RIWO_TEST_CHECK(star_topics == std::vector<std::string>{"metrics"});
		RIWO_TEST_CHECK(hash_topics == star_topics);

		co_await star.close(use_awaitable);
		const auto receipt = co_await status.publish("second", use_awaitable);
		RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::subscribers_enqueued);
		callbacks.restart();
		callbacks.poll();
		RIWO_TEST_CHECK_EQ(exact_count, std::size_t{1});
		RIWO_TEST_CHECK(star_topics == std::vector<std::string>{"metrics"});
		RIWO_TEST_CHECK((hash_topics == std::vector<std::string>{"metrics", "status"}));

		co_await hash.close(use_awaitable);
		auto unmatched = co_await status.publish("unmatched", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(unmatched.error() == rb::errc::no_subscribers);
		co_await domain.close(use_awaitable);
		co_await isolated.close(use_awaitable);
	};
	run(io, test());
}

void typed_executor()
{
	asio::io_context io;
	const auto strand = asio::make_strand(io);
	using executor_t = std::remove_cv_t<decltype(strand)>;
	using participant_t = rb::basic_participant<executor_t>;
	static_assert(std::same_as<participant_t::executor_type, executor_t>);
	static_assert(std::same_as<participant_t::publisher_t, rb::basic_publisher<executor_t>>);
	static_assert(std::same_as<participant_t::subscription_t, rb::basic_subscription<executor_t>>);

	participant_t participant(strand);
	RIWO_TEST_CHECK(participant.get_executor() == strand);
	auto test = [&]() -> asio::awaitable<void> {
		auto blocked = participant.open(riwo::as_expected(riwo::use_sync));
		RIWO_TEST_CHECK(blocked.error() == make_system_error_code(std::errc::operation_would_block));

		auto pending = participant.open(use_awaitable);
		auto moved = std::move(participant);
		RIWO_TEST_CHECK(participant.get_executor() == strand);
		co_await participant.close(use_awaitable);
		co_await std::move(pending);
		auto registration = moved.subscribe(std::string_view{"typed"}, []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
		const auto other_strand = asio::make_strand(io);
		participant_t owner(other_strand, "previous");
		co_await owner.open(use_awaitable);
		auto previous = owner.publisher("typed").value();
		owner = std::move(moved);
		RIWO_TEST_CHECK(owner.get_executor() == strand and moved.get_executor() == strand);
		auto replaced = co_await previous.publish("value", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(replaced.error() == asio::error::operation_aborted);
		auto sub = co_await std::move(registration);
		participant_t::publisher_t pub;
		RIWO_TEST_CHECK(pub.open(moved.domain(), "typed").error() == asio::error::operation_aborted);
		participant_t::subscription_t unopened;
		auto failed = co_await unopened.open(moved.domain(), "typed", []([[maybe_unused]] rb::message incoming) {},
			riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(failed.error() == asio::error::operation_aborted);
		auto blocked_registration = owner.subscribe("typed", []([[maybe_unused]] rb::message incoming) {}, riwo::as_expected(riwo::use_sync));
		RIWO_TEST_CHECK(blocked_registration.error() == make_system_error_code(std::errc::operation_would_block));
		pub.open(owner.domain(), "typed", {.delivery = rb::reliability::reliable}).value();
		static_assert(std::same_as<decltype(sub), participant_t::subscription_t>);
		static_assert(std::same_as<decltype(pub), participant_t::publisher_t>);
		RIWO_TEST_CHECK(sub.get_executor() == strand and pub.get_executor() == strand);

		auto sending = pub.publish("value", use_awaitable);
		auto moved_pub = std::move(pub);
		auto moved_sub = std::move(sub);
		RIWO_TEST_CHECK(sub.get_executor() == strand and pub.get_executor() == strand);
		pub.open(owner.domain(), "replacement").value();
		co_await sub.open(owner.domain(), "replacement", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
		pub = std::move(moved_pub);
		sub = std::move(moved_sub);
		RIWO_TEST_CHECK(moved_sub.get_executor() == strand and moved_pub.get_executor() == strand);
		co_await moved_sub.close(use_awaitable);
		co_await moved_pub.close(use_awaitable);
		const auto receipt = co_await std::move(sending);
		RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::subscribers_enqueued);
		co_await owner.close(use_awaitable);
		auto stopped = co_await pub.publish("value", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(stopped.error() == asio::error::operation_aborted);
	};
	auto result = asio::co_spawn(strand, test(), asio::use_future);
	io.run();
	result.get();
}

void direct_endpoints()
{
	asio::io_context io;
	asio::io_context callbacks;
	rb::domain domain(io, 'p');
	rb::publisher pub;
	RIWO_TEST_CHECK(pub.open(domain, "status").error() == asio::error::not_connected);

	auto test = [&]() -> asio::awaitable<void> {
		co_await domain.open(use_awaitable);
		std::string received;
		std::string received_domain;
		rb::subscription sub;
		std::string topic = "status";
		auto opening = sub.open(domain, std::string_view{topic}, {.executor = callbacks.get_executor()},
			[&](rb::message value) -> riwo::awaitable<void> {
				co_await asio::post(use_awaitable);
				received = value.text();
				received_domain = std::move(value.source.domain);
			}, use_awaitable);
		topic.front() = 'x';
		auto not_started = co_await sub.wait_registered(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(not_started.error() == asio::error::operation_aborted);
		co_await std::move(opening);
		RIWO_TEST_CHECK(pub.open(domain, {}).error() == rb::errc::invalid_topic);
		pub.open(domain, std::string_view{"status"}, {.delivery = rb::reliability::reliable}).value();
		RIWO_TEST_CHECK(pub.open(domain, "status").error() == asio::error::already_open);
		auto already_open = co_await sub.open(domain, "status", []([[maybe_unused]] rb::message incoming) {}, riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(already_open.error() == asio::error::already_open);
		(void)co_await pub.publish("ready", use_awaitable);
		callbacks.poll();
		RIWO_TEST_CHECK_EQ(received, "ready");
		RIWO_TEST_CHECK_EQ(received_domain, "p");
		co_await pub.close(use_awaitable);
		pub.open(domain, 's', {.delivery = rb::reliability::reliable}).value();
		co_await sub.close(use_awaitable);
		sub.open(domain, "s", []([[maybe_unused]] rb::message incoming) {}, riwo::detached);
		co_await sub.wait_registered(use_awaitable);
		(void)co_await pub.publish("reopened", use_awaitable);
		co_await domain.close(use_awaitable);
		RIWO_TEST_CHECK(pub.open(domain, "status").error() == asio::error::operation_aborted);
	};
	run(io, test());
}

void endpoint_lifetime()
{
	asio::io_context io;
	rb::publisher pub;
	rb::subscription sub;
	rb::subscription rejected;
	std::weak_ptr<int> domain_lifetime;
	auto bind = [&]() -> asio::awaitable<void> {
		auto lifetime = std::make_shared<int>();
		domain_lifetime = lifetime;
		rb::domain domain(io, "plant", {[lifetime]([[maybe_unused]] rb::diagnostic_event event) { (void)lifetime; }});
		co_await domain.open(use_awaitable);
		pub.open(domain, "status").value();
		co_await sub.open(domain, "status", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
		auto invalid = co_await rejected.open(domain, "", []([[maybe_unused]] rb::message incoming) {}, riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(invalid.error() == rb::errc::invalid_topic);
	};
	run(io, bind());
	RIWO_TEST_CHECK(domain_lifetime.expired());

	io.restart();
	auto rebind = [&]() -> asio::awaitable<void> {
		auto stopped = co_await pub.publish("stopped", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(stopped.error() == asio::error::operation_aborted);
		co_await pub.close(use_awaitable);
		co_await sub.close(use_awaitable);
		co_await sub.wait_registered(use_awaitable);
		auto invalid = co_await rejected.wait_registered(riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(invalid.error() == rb::errc::invalid_topic);
		co_await rejected.close(use_awaitable);
		co_await rejected.close(use_awaitable);

		rb::domain domain(io);
		co_await domain.open(use_awaitable);
		pub.open(domain, "status").value();
		co_await sub.open(domain, "status", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
		co_await rejected.open(domain, "status", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
		co_await domain.close(use_awaitable);
	};
	run(io, rebind());
}

void text_delivery()
{
	asio::io_context io;
	asio::io_context callbacks;
	auto test = [&]() -> asio::awaitable<void> {
		rb::participant domain(io);
		co_await domain.open(use_awaitable);
		rb::subscribe_options subscription_options;
		subscription_options.executor = callbacks.get_executor();

		std::vector<rb::message> received;
		auto sub = domain.subscribe("text", subscription_options,
			[&](rb::message value) { received.push_back(std::move(value)); });
		co_await sub.wait_registered(use_awaitable);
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
			RIWO_TEST_CHECK(value.source == (rb::address{"default", "text"}));
			RIWO_TEST_CHECK(value.text().data() == reinterpret_cast<const char *>(value.bytes().data()));
		}
		RIWO_TEST_CHECK(std::ranges::equal(received[0].bytes(), std::as_bytes(std::span(original))));

		error_code error;
		(void)co_await domain.subscribe("text", {}, {}, redirect_error(use_awaitable, error));
		RIWO_TEST_CHECK(error == rb::errc::invalid_configuration);
		co_await domain.close(use_awaitable);
	};
	run(io, test());
}

void coroutine_subscription()
{
	asio::io_context io;
	asio::io_context callbacks;
	auto test = [&]() -> asio::awaitable<void> {
		std::vector<rb::diagnostic_event> diagnostics;
		rb::participant domain(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
		co_await domain.open(use_awaitable);

		asio::steady_timer resume(callbacks, asio::steady_timer::time_point::max());
		std::vector<std::string> events;
		bool executor_matched = true;
		auto sub = co_await domain.subscribe("status", {.executor = callbacks.get_executor(), .queue_messages = 1},
			[&, prefix = std::string("done:")](const rb::message &value) -> riwo::awaitable<int> {
				const auto executor = co_await asio::this_coro::executor;
				executor_matched &= executor == callbacks.get_executor();
				events.emplace_back(value.text());
				if( value.text() != "second" )
				{
					error_code error;
					co_await resume.async_wait(redirect_error(use_awaitable, error));
				}
				events.push_back(prefix + std::string(value.text()));
				if( value.text() == "first" )
					throw std::runtime_error("callback failed after suspension");
				co_return 0;
			}, use_awaitable);
		auto pub = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
		const auto first = co_await pub.publish("first", use_awaitable);
		callbacks.poll();
		(void)co_await pub.publish("second", use_awaitable);
		callbacks.poll();
		RIWO_TEST_CHECK(events == (std::vector<std::string>{"first"}));
		auto overflow = co_await pub.publish("overflow", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(overflow.error() == rb::errc::queue_full);
		resume.cancel();
		callbacks.poll();
		RIWO_TEST_CHECK(events == (std::vector<std::string>{"first", "done:first", "second", "done:second"}));

		(void)co_await pub.publish("closing", use_awaitable);
		callbacks.restart();
		callbacks.poll();
		(void)co_await pub.publish("discarded", use_awaitable);
		bool closed = false;
		sub.close([&](error_code error) { closed = not error; });
		auto stopped = co_await pub.publish("stopped", riwo::as_expected(use_awaitable));
		const auto closed_early = closed;
		resume.cancel();
		callbacks.poll();
		co_await sub.close(use_awaitable);
		co_await domain.close(use_awaitable);
		RIWO_TEST_CHECK(stopped.error() == rb::errc::no_subscribers);
		RIWO_TEST_CHECK(executor_matched and closed and not closed_early);
		RIWO_TEST_CHECK(events == (std::vector<std::string>{"first", "done:first", "second", "done:second",
			"closing", "done:closing"}));
		RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{1});
		RIWO_TEST_CHECK(diagnostics.front().error == rb::errc::callback_failed);
		RIWO_TEST_CHECK(diagnostics.front().address == (rb::address{"plant", "status"}));
		RIWO_TEST_CHECK(diagnostics.front().id == first.id);
	};
	run(io, test());
}

void sync_subscription_drain()
{
	asio::io_context io;
	asio::io_context callbacks;
	auto test = [&]() -> asio::awaitable<void> {
		std::vector<rb::diagnostic_event> diagnostics;
		std::vector<std::string> received;
		rb::participant domain(io, "plant", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
		co_await domain.open(use_awaitable);
		rb::subscription sub;
		sub = co_await domain.subscribe("status", {.executor = callbacks.get_executor()},
			[&](const rb::message &value) {
				received.emplace_back(value.text());
				if( value.text() == "0" )
					throw std::runtime_error("first callback failed");
				if( value.text() == "cancel" )
					sub.cancel();
			}, use_awaitable);
		auto pub = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
		constexpr size_t count = 128;
		const auto first = co_await pub.publish("0", use_awaitable);
		for(size_t sequence = 1; sequence < count; ++sequence)
			(void)co_await pub.publish(std::to_string(sequence), use_awaitable);

		size_t received_before_other_work = 0;
		asio::post(callbacks, [&] { received_before_other_work = received.size(); });
		callbacks.poll();
		RIWO_TEST_CHECK(received_before_other_work > 0 and received_before_other_work < count);
		RIWO_TEST_CHECK_EQ(received.size(), count);
		for(size_t sequence = 0; sequence < count; ++sequence)
			RIWO_TEST_CHECK_EQ(received[sequence], std::to_string(sequence));

		(void)co_await pub.publish("cancel", use_awaitable);
		(void)co_await pub.publish("discarded", use_awaitable);
		callbacks.restart();
		callbacks.poll();
		co_await sub.close(use_awaitable);
		co_await domain.close(use_awaitable);
		RIWO_TEST_CHECK_EQ(received.size(), count + 1);
		RIWO_TEST_CHECK_EQ(received.back(), "cancel");
		RIWO_TEST_CHECK_EQ(diagnostics.size(), size_t{1});
		RIWO_TEST_CHECK(diagnostics.front().error == rb::errc::callback_failed);
		RIWO_TEST_CHECK(diagnostics.front().id == first.id);
	};
	run(io, test());
}

void sync_staged_queue_limits()
{
	std::vector<std::string> received;
	asio::thread_pool io(2);
	asio::io_context callbacks;
	rb::participant domain(io, "plant");
	domain.open();
	auto pub = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
	bool accepted = false;
	bool rejected = false;
	auto sub = domain.subscribe("status",
		{.executor = callbacks.get_executor(), .queue_messages = 3, .queue_bytes = 3},
		[&](const rb::message &value) {
			received.emplace_back(value.text());
			if( value.text() == "1" )
			{
				auto next = pub.publish("4", riwo::as_expected(riwo::use_sync));
				accepted = next and next->confirmed == rb::acknowledgement::subscribers_enqueued;
				auto overflow = pub.publish("5", riwo::as_expected(riwo::use_sync));
				rejected = not overflow and overflow.error() == rb::errc::queue_full;
			}
		}, riwo::use_sync);

	for(const auto text : {"1", "2", "3"})
		(void)pub.publish(text);
	callbacks.poll();
	sub.close();
	domain.close();

	RIWO_TEST_CHECK(accepted and rejected);
	RIWO_TEST_CHECK(received == (std::vector<std::string>{"1", "2", "3", "4"}));
}

asio::awaitable<void> cancel_active_callback(asio::io_context &io)
{
	asio::thread_pool callbacks(1);
	auto entered = std::make_shared<std::promise<void>>();
	std::promise<void> release;
	auto callback_started = entered->get_future();
	auto callback_released = release.get_future().share();
	auto count = std::make_shared<std::atomic_size_t>(0);
	rb::participant domain(io);
	co_await domain.open(use_awaitable);
	rb::subscribe_options options;
	options.executor = callbacks.get_executor();
	auto sub = domain.subscribe("topic", options, [entered, callback_released, count]([[maybe_unused]] rb::message incoming) {
		if( count->fetch_add(1) == 0 )
		{
			entered->set_value();
			callback_released.wait();
		}
	});
	co_await sub.wait_registered(use_awaitable);
	auto pub = domain.publisher("topic").value();
	(void)co_await pub.publish(std::span<const std::byte>{}, {}, use_awaitable);
	const auto started = callback_started.wait_for(2s);
	bool cancelled = false;
	sub.cancel();
	sub.close([&]([[maybe_unused]] error_code close_error) { cancelled = true; });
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

} //namespace riwo::test::msgbus
