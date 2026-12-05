// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo/msgbus/backend/interface.h>

namespace riwo::test::msgbus
{
namespace
{

struct probe_state
{
	std::function<void()> publish_started;
	std::function<void()> registration_started;
	rb::start_handler_t pending_start;
	rb::status_handler_t pending_registration;
	std::vector<std::string> subscriptions;
	std::vector<std::string> unsubscriptions;
	std::size_t starts = 0;
	std::size_t registration_cancellations = 0;
	std::size_t backend_closes = 0;
	bool defer_start = false;
	bool defer_registration = false;
	bool wildcard_subscriptions = false;
};

class probe_backend final : public rb::backend
{
public:
	explicit probe_backend(std::shared_ptr<probe_state> probe) : m_probe(std::move(probe)) {}

	void async_start(rb::backend_context context, rb::start_handler_t done) override
	{
		++m_probe->starts;
		m_context = std::move(context);
		m_timer.emplace(m_context.exec);
		if( m_probe->defer_start )
		{
			m_probe->pending_start = std::move(done);
			return;
		}
		std::move(done)(error_code{}, rb::capabilities{
			.max_payload_bytes = 4, .wildcard_subscriptions = m_probe->wildcard_subscriptions});
	}

	void async_subscribe(const std::string &topic, rb::status_handler_t done) override
	{
		m_probe->subscriptions.push_back(topic);
		if( not m_probe->defer_registration )
		{
			std::move(done)(error_code{});
			return;
		}
		auto slot = asio::get_associated_cancellation_slot(done);
		slot.assign([this](asio::cancellation_type type) {
			if( type != asio::cancellation_type::none and m_probe->pending_registration )
			{
				++m_probe->registration_cancellations;
				std::exchange(m_probe->pending_registration, {})(asio::error::operation_aborted);
			}
		});
		m_probe->pending_registration = std::move(done);
		if( auto started = std::exchange(m_probe->registration_started, {}) )
			started();
	}

	void async_unsubscribe(const std::string &topic, rb::status_handler_t done) override
	{
		m_probe->unsubscriptions.push_back(topic);
		std::move(done)(error_code{});
	}

	void async_publish(rb::message value, rb::reliability delivery, rb::publish_options options,
		rb::send_handler_t done) override
	{
		if( not m_probe->publish_started )
		{
			if( value.text() == "bad" )
				value.source.domain = "unrelated";
			auto delivered = m_context.deliver(std::move(value), delivery, options);
			std::move(done)(delivered ? error_code{} : delivered.error(), rb::acknowledgement::backend_accepted);
			return;
		}

		auto slot = asio::get_associated_cancellation_slot(done);
		m_pending = true;
		m_timer->expires_after(5s);
		m_timer->async_wait(asio::bind_cancellation_slot(slot,
			[this, done = std::move(done)](error_code error) mutable {
				m_pending = false;
				std::move(done)(error ? error : error_code(asio::error::timed_out),
					rb::acknowledgement::backend_accepted);
				if( m_close )
					std::exchange(m_close, {})(error_code{});
			}));
		m_probe->publish_started();
	}

	void async_close(rb::status_handler_t done) override
	{
		++m_probe->backend_closes;
		if( m_probe->pending_start )
			std::exchange(m_probe->pending_start, {})(asio::error::operation_aborted, rb::capabilities{});
		if( m_probe->pending_registration )
			std::exchange(m_probe->pending_registration, {})(asio::error::operation_aborted);
		if( m_pending )
		{
			m_close = std::move(done);
			m_timer->cancel();
		}
		else
		{
			std::move(done)(error_code{});
		}
	}

private:
	const std::shared_ptr<probe_state> m_probe;
	rb::backend_context m_context;
	std::optional<asio::steady_timer> m_timer;
	rb::status_handler_t m_close;
	bool m_pending = false;
};

template <typename Subscription>
concept accepts_detached_wait = requires(Subscription &sub) { sub.wait_registered(riwo::detached); };

static_assert(not accepts_detached_wait<rb::subscription>);

asio::awaitable<void> subscription_registration(asio::io_context &io)
{
	auto probe = std::make_shared<probe_state>();
	probe->wildcard_subscriptions = true;
	rb::participant domain(io);
	domain.set_backend(std::make_unique<probe_backend>(probe)).value();
	domain.open(riwo::detached);
	co_await domain.open(use_awaitable);
	RIWO_TEST_CHECK_EQ(probe->starts, std::size_t{1});

	std::size_t deliveries = 0;
	probe->defer_registration = true;
	{
		auto sub = domain.subscribe("detached", [&]([[maybe_unused]] rb::message incoming) { ++deliveries; });
		error_code error;
		co_await sub.wait_registered(riwo::redirect_time(redirect_error(use_awaitable, error), 1ms));
		RIWO_TEST_CHECK(error == asio::error::timed_out);
		RIWO_TEST_CHECK(probe->pending_registration);
		RIWO_TEST_CHECK_EQ(probe->registration_cancellations, std::size_t{0});

		asio::post(domain.get_executor(), [probe] {
			std::exchange(probe->pending_registration, {})(error_code{});
		});
		co_await sub.wait_registered(use_awaitable);
		co_await sub.wait_registered(use_awaitable);
		sub.detach();
	}

	probe->defer_registration = false;
	{
		auto scoped = domain.subscribe("detached", [&]([[maybe_unused]] rb::message incoming) { ++deliveries; });
		co_await scoped.wait_registered(use_awaitable);
	}
	auto pub = domain.publisher("detached").value();
	(void)co_await pub.publish("", use_awaitable);
	RIWO_TEST_CHECK_EQ(deliveries, std::size_t{1});
	RIWO_TEST_CHECK_EQ(probe->subscriptions.size(), std::size_t{1});

	auto star = co_await domain.subscribe("*", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
	auto implicit = domain.subscribe([]([[maybe_unused]] rb::message incoming) {});
	auto hash = co_await domain.subscribe("#", []([[maybe_unused]] rb::message incoming) {}, use_awaitable);
	co_await implicit.wait_registered(use_awaitable);
	RIWO_TEST_CHECK((probe->subscriptions == std::vector<std::string>{"detached", "*", "#"}));
	co_await star.close(use_awaitable);
	RIWO_TEST_CHECK(probe->unsubscriptions.empty());
	co_await hash.close(use_awaitable);
	co_await implicit.close(use_awaitable);
	RIWO_TEST_CHECK((probe->unsubscriptions == std::vector<std::string>{"#", "*"}));

	probe->defer_registration = true;
	auto pending = domain.subscribe("cancelled", []([[maybe_unused]] rb::message incoming) {});
	error_code error;
	co_await pending.wait_registered(riwo::redirect_time(redirect_error(use_awaitable, error), 1ms));
	RIWO_TEST_CHECK(error == asio::error::timed_out);
	co_await pending.close(use_awaitable);
	co_await pending.wait_registered(redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);
	RIWO_TEST_CHECK_EQ(probe->registration_cancellations, std::size_t{1});

	auto timed_out = co_await domain.subscribe("timed", []([[maybe_unused]] rb::message incoming) {},
		riwo::redirect_time(redirect_error(use_awaitable, error), 1ms));
	RIWO_TEST_CHECK(error == asio::error::timed_out and not timed_out.get_executor());
	probe->defer_registration = false;
	auto retried = co_await domain.subscribe("timed", []([[maybe_unused]] rb::message incoming) {},
		riwo::redirect_time(use_awaitable, 500ms));
	RIWO_TEST_CHECK_EQ(probe->registration_cancellations, std::size_t{2});
	co_await retried.close(use_awaitable);
	probe->defer_registration = true;

	auto closing = domain.subscribe("closing", []([[maybe_unused]] rb::message incoming) {});
	co_await closing.wait_registered(riwo::redirect_time(redirect_error(use_awaitable, error), 1ms));
	RIWO_TEST_CHECK(error == asio::error::timed_out);
	co_await domain.close(use_awaitable);
	co_await closing.wait_registered(redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);
}

asio::awaitable<void> cancel_topic_state_open(asio::io_context &io)
{
	namespace ts = rb::topic_state;
	auto probe = std::make_shared<probe_state>();
	rb::participant domain(io);
	domain.set_backend(std::make_unique<probe_backend>(probe)).value();
	co_await domain.open(use_awaitable);

	const ts::binding binding {"config", "device", 1};
	const auto check = [&](auto &endpoint, auto make_options) -> asio::awaitable<void>
	{
		const auto previous_cancellations = probe->registration_cancellations;
		asio::cancellation_signal cancel;
		probe->defer_registration = true;
		probe->registration_started = [&] {
			probe->defer_registration = false;
			asio::post(io, [&cancel] { cancel.emit(asio::cancellation_type::terminal); });
		};
		error_code error;
		co_await endpoint.open(domain.domain(), binding, make_options(),
			asio::bind_cancellation_slot(cancel.slot(), redirect_error(use_awaitable, error)));
		RIWO_TEST_CHECK(error == asio::error::operation_aborted);
		RIWO_TEST_CHECK_EQ(probe->registration_cancellations, previous_cancellations + 1);
		RIWO_TEST_CHECK(not probe->pending_registration);
		co_await endpoint.open(domain.domain(), binding, make_options(), use_awaitable);
		co_await endpoint.close(use_awaitable);
	};

	ts::authority authority;
	auto authority_store = ts::make_memory_store();
	co_await check(authority, [&] { return ts::authority_options{.store = authority_store}; });
	ts::replica replica;
	auto replica_store = ts::make_memory_store();
	co_await check(replica, [&] { return ts::replica_options{.store = replica_store, .replica_id = "panel"}; });
}

asio::awaitable<void> extension_delivery(asio::io_context &io)
{
	auto probe = std::make_shared<probe_state>();
	std::vector<rb::diagnostic_event> diagnostics;
	rb::participant domain(io, "default", {[&](rb::diagnostic_event event) { diagnostics.push_back(std::move(event)); }});
	domain.set_backend(std::make_unique<probe_backend>(probe)).value();
	co_await domain.open(use_awaitable);

	auto unsupported = co_await domain.subscribe([]([[maybe_unused]] rb::message incoming) {}, riwo::as_expected(use_awaitable));
	RIWO_TEST_CHECK(unsupported.error() == make_system_error_code(std::errc::operation_not_supported));
	auto pub = domain.publisher("extension").value();
	std::size_t deliveries = 0;
	auto sub = domain.subscribe("extension", [&]([[maybe_unused]] rb::message incoming) { ++deliveries; });
	auto other = domain.subscribe("extension", []([[maybe_unused]] rb::message incoming) {});
	co_await sub.wait_registered(use_awaitable);
	co_await other.wait_registered(use_awaitable);
	RIWO_TEST_CHECK_EQ(probe->subscriptions.size(), std::size_t{1});
	(void)co_await pub.publish("ok", use_awaitable);
	auto oversized = co_await pub.publish("large", riwo::as_expected(use_awaitable));
	RIWO_TEST_CHECK(oversized.error() == rb::errc::message_too_large);
	auto invalid = co_await pub.publish("bad", riwo::as_expected(use_awaitable));
	RIWO_TEST_CHECK(invalid.error() == rb::errc::invalid_message);

	asio::cancellation_signal signal;
	probe->publish_started = [&] {
		asio::post(io, [&] { signal.emit(asio::cancellation_type::terminal); });
	};
	error_code error;
	(void)co_await pub.publish("", asio::bind_cancellation_slot(signal.slot(), redirect_error(use_awaitable, error)));
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);

	rb::set_domain(domain);
	(void)co_await rb::publish(rb::address{"default", "extension"}, "",
		asio::bind_cancellation_slot(signal.slot(), redirect_error(use_awaitable, error)));
	rb::unset_domain(domain.domain());
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);

	probe->publish_started = [] {};
	(void)co_await pub.publish("", riwo::redirect_time(redirect_error(use_awaitable, error), 10ms));
	RIWO_TEST_CHECK(error == asio::error::timed_out);

	probe->publish_started = [&] { pub.shutdown(); };
	(void)co_await pub.publish("", redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);
	(void)co_await pub.publish("", redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);
	co_await pub.close(use_awaitable);

	auto active = domain.publisher("extension").value();
	probe->publish_started = [&] {
		domain.shutdown();
		domain.shutdown();
	};
	(void)co_await active.publish("", redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::operation_aborted);
	RIWO_TEST_CHECK(domain.publisher("extension").error() == asio::error::operation_aborted);
	co_await domain.close(use_awaitable);
	RIWO_TEST_CHECK_EQ(probe->backend_closes, std::size_t{1});
	RIWO_TEST_CHECK_EQ(deliveries, std::size_t{1});
	RIWO_TEST_CHECK_EQ(diagnostics.size(), std::size_t{1});
	RIWO_TEST_CHECK(diagnostics.front().error == rb::errc::invalid_message);
	RIWO_TEST_CHECK(diagnostics.front().address == (rb::address{"unrelated", "extension"}));
	RIWO_TEST_CHECK(diagnostics.front().id.has_value());
}

void start_with_waiters(error_code start_error, bool shutdown_during_start)
{
	asio::io_context io;
	std::vector<error_code> starts;
	std::vector<error_code> closes;
	auto probe = std::make_shared<probe_state>();
	probe->defer_start = true;
	asio::cancellation_signal cancel;
	rb::participant domain(io, "plant");
	domain.set_backend(std::make_unique<probe_backend>(probe)).value();
	const auto started = [&](error_code error) { starts.push_back(error); };
	const auto closed = [&](error_code error) { closes.push_back(error); };
	domain.open(started);
	domain.open(started);
	domain.open(asio::bind_cancellation_slot(cancel.slot(), started));
	io.poll();
	RIWO_TEST_CHECK_EQ(probe->starts, std::size_t{1});
	RIWO_TEST_CHECK(probe->pending_start and starts.empty());
	RIWO_TEST_CHECK(domain.publisher("status").error() == asio::error::not_connected);
	RIWO_TEST_CHECK(domain.set_backend(std::make_unique<probe_backend>(probe)).error()
		== rb::errc::invalid_configuration);

	cancel.emit(asio::cancellation_type::terminal);
	io.poll();
	RIWO_TEST_CHECK((starts == std::vector<error_code>{asio::error::operation_aborted}));
	RIWO_TEST_CHECK(probe->pending_start);
	if( shutdown_during_start )
	{
		domain.shutdown();
		domain.close(closed);
		domain.close(closed);
	}
	else
	{
		asio::post(domain.get_executor(), [probe, start_error] {
			std::exchange(probe->pending_start, {})(start_error, rb::capabilities{});
		});
	}
	io.run();
	const auto expected = shutdown_during_start ? error_code(asio::error::operation_aborted) : start_error;
	RIWO_TEST_CHECK((starts == std::vector<error_code>{asio::error::operation_aborted, expected, expected}));
	RIWO_TEST_CHECK(not probe->pending_start);

	domain.open(started);
	io.restart();
	io.run();
	RIWO_TEST_CHECK_EQ(starts.size(), std::size_t{4});
	RIWO_TEST_CHECK(starts.back() == expected);
	domain.close(closed);
	io.restart();
	io.run();
	RIWO_TEST_CHECK_EQ(closes.size(), shutdown_during_start ? std::size_t{3} : std::size_t{1});
	for(const auto &error : closes)
		RIWO_TEST_CHECK(not error);
	RIWO_TEST_CHECK_EQ(probe->starts, std::size_t{1});
	RIWO_TEST_CHECK_EQ(probe->backend_closes, std::size_t{1});
}

} //namespace

void extension()
{
	asio::io_context io;
	run(io, extension_delivery(io));
	io.restart();
	run(io, subscription_registration(io));
}

void backend_startup()
{
	start_with_waiters({}, false);
	start_with_waiters(rb::make_error_code(rb::errc::backend_unavailable), false);
	start_with_waiters({}, true);
}

void topic_state_open_cancellation()
{
	asio::io_context io;
	run(io, cancel_topic_state_open(io));
}

} //namespace riwo::test::msgbus
