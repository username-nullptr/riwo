// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

namespace riwo::test::msgbus
{

void simple_registration_lifecycle()
{
	asio::io_context io;
	const rb::address status{"simple-lifecycle", "status"};
	const auto ignore = []([[maybe_unused]] const rb::message &value) {};
	auto check_unavailable = [&](error_code expected) -> asio::awaitable<void> {
		auto result = co_await rb::publish(status, "unavailable", riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(not result and result.error() == expected);
		auto sub = co_await rb::subscribe(status, ignore, riwo::as_expected(use_awaitable));
		RIWO_TEST_CHECK(not sub and sub.error() == expected);
	};

	auto test = [&]() -> asio::awaitable<void> {
		co_await check_unavailable(asio::error::operation_aborted);
		{
			rb::domain bus(io, status.domain);
			rb::set_domain(bus);
			co_await check_unavailable(asio::error::not_connected);
			co_await bus.open(use_awaitable);

			auto invalid = co_await rb::publish({status.domain, "*"}, "invalid", riwo::as_expected(use_awaitable));
			RIWO_TEST_CHECK(not invalid and invalid.error() == rb::errc::invalid_topic);
			auto expired = co_await rb::publish(status, "expired",
				{std::chrono::steady_clock::now() - 1ms}, riwo::as_expected(use_awaitable));
			RIWO_TEST_CHECK(not expired and expired.error() == asio::error::timed_out);
			const auto sent = co_await rb::publish(status, "open", use_awaitable);
			RIWO_TEST_CHECK(sent.confirmed == rb::acknowledgement::backend_accepted);

			co_await bus.close(use_awaitable);
			co_await check_unavailable(asio::error::operation_aborted);
		}
		co_await check_unavailable(asio::error::operation_aborted);

		rb::domain replacement(io, status.domain);
		co_await replacement.open(use_awaitable);
		rb::set_domain(replacement);
		(void)co_await rb::publish(status, "reopened", use_awaitable);
		rb::unset_domain(replacement);
		co_await check_unavailable(asio::error::operation_aborted);
		co_await replacement.close(use_awaitable);
	};
	run(io, test());
}

void simple_deferred_subscription()
{
	asio::io_context io;
	asio::io_context callbacks;
	rb::participant original(io, "simple-deferred");
	rb::participant replacement(io, "simple-deferred");
	const rb::address status{"simple-deferred", "status"};
	std::vector<rb::message> received;

	auto test = [&]() -> asio::awaitable<void> {
		co_await original.open(use_awaitable);
		co_await replacement.open(use_awaitable);
		rb::set_domain(original);

		auto selection = status;
		auto pending = rb::subscribe(selection, {.executor = callbacks.get_executor()},
			[&](rb::message value) { received.push_back(std::move(value)); }, riwo::deferred);
		auto sending = rb::publish(status, "original", riwo::deferred);
		selection.topic = "other";
		auto moved = std::move(original);
		rb::participant owner(io, "simple-move-target");
		owner = std::move(moved);
		rb::set_domain(replacement);

		auto sub = co_await std::move(pending)(use_awaitable);
		(void)co_await rb::publish(status, "replacement", use_awaitable);
		auto other = owner.publisher(selection.topic).value();
		(void)co_await other.publish("other topic", use_awaitable);
		const auto sent = co_await std::move(sending)(use_awaitable);

		callbacks.poll();
		RIWO_TEST_CHECK_EQ(received.size(), std::size_t{1});
		RIWO_TEST_CHECK(received.front().source == status);
		RIWO_TEST_CHECK(received.front().id == sent.id);
		RIWO_TEST_CHECK_EQ(received.front().text(), "original");
		co_await sub.close(use_awaitable);
		rb::unset_domain(replacement.domain());
		co_await owner.close(use_awaitable);
		co_await replacement.close(use_awaitable);
	};
	run(io, test());
}

} //namespace riwo::test::msgbus
