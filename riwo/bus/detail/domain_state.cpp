// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "domain_state.h"
#include "address.h"
#include "publisher_state.h"
#include "queue.h"
#include "subscription_state.h"

#include <random>

namespace riwo::bus::detail
{

domain_state::domain_state(strand executor, std::string_view domain_name,
	domain_options options, backend_factory create) :
	serial(std::move(executor)), name(domain_name),
	queues(std::make_shared<queue_group>()), diagnostic(std::move(options.on_diagnostic)), factory(std::move(create))
{
	std::random_device random;
	for(auto &byte : id_prefix)
		byte = static_cast<std::byte>(random() & 0xffU);
}

result<void> domain_state::set_backend(std::unique_ptr<backend> value)
{
	std::lock_guard lock(config_mutex);
	if( queues->stopping.load() )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	if( frozen or not value )
		return sys_unexpected(make_error_code(errc::invalid_configuration));
	implementation.swap(value);
	return {};
}

void domain_state::open(asio::cancellation_slot slot, completion<> done)
{
	{
		std::lock_guard lock(config_mutex);
		frozen = true;
	}
	auto op = make_request(std::move(done), serial, slot);
	asio::post(serial, [self = shared_from_this(), op = std::move(op)] {
		if( op->cancelled )
			op->finish(asio::error::operation_aborted);
		else
			self->open_on_strand([op](error_code error) {
				op->finish(op->cancelled ? error_code(asio::error::operation_aborted) : error);
			});
	});
}

void domain_state::open_on_strand(completion<> done)
{
	if( queues->stopping.load() )
	{
		std::move(done)(asio::error::operation_aborted);
		return;
	}
	if( start_error )
	{
		std::move(done)(*start_error);
		return;
	}
	start_waiters.push_back(std::move(done));
	if( std::exchange(starting, true) )
		return;

	if( not implementation )
	{
		try {
			implementation = factory();
		} catch (...) {
			finish_start(make_error_code(errc::backend_unavailable));
			return;
		}
		if( not implementation )
		{
			finish_start(make_error_code(errc::backend_unavailable));
			return;
		}
	}
	factory = {};
	backend_closed = false;
	implementation->async_start({serial, name,
		[weak = weak_from_this()](message value, reliability delivery, publish_options options) -> result<void> {
			if( auto self = weak.lock() )
				return self->deliver(std::move(value), delivery, options);
			return sys_unexpected(error_code(asio::error::operation_aborted));
		}, reporter()}, [self = shared_from_this()](error_code error, capabilities value) {
			asio::post(self->serial, [self, error, value] { self->finish_start(error, value); });
		});
}

void domain_state::finish_start(error_code error, capabilities value)
{
	{
		std::lock_guard lock(config_mutex);
		start_error = error;
		supported = value;
	}
	for(auto &waiter : std::exchange(start_waiters, {}))
		std::move(waiter)(queues->stopping.load() ? error_code(asio::error::operation_aborted) : error);
	finish_close();
}

error_code domain_state::open_status() const
{
	if( queues->stopping.load() )
		return asio::error::operation_aborted;
	return start_error.value_or(error_code(asio::error::not_connected));
}

result<publisher_ptr> domain_state::make_publisher(std::string topic, publisher_options options)
{
	std::lock_guard lock(config_mutex);
	if( auto error = open_status() )
		return sys_unexpected(error);
	if( not valid_topic(topic) )
		return sys_unexpected(make_error_code(errc::invalid_topic));
	if( options.delivery != reliability::best_effort and options.delivery != reliability::reliable )
		return sys_unexpected(make_error_code(errc::invalid_configuration));
	if( options.delivery == reliability::reliable and not supported.reliable_delivery )
		return sys_unexpected(make_error_code(errc::qos_not_supported));
	auto endpoint = std::make_shared<publisher_state>(shared_from_this(), std::move(topic), options.delivery);
	endpoints.insert(endpoint);
	return endpoint;
}

error_code domain_state::prepare_publish(message &value, const std::string &topic,
	const publish_options &options)
{
	if( queues->stopping.load() )
		return asio::error::operation_aborted;
	if( supported.max_payload_bytes and value.bytes().size() > *supported.max_payload_bytes )
		return make_error_code(errc::message_too_large);
	if( options.deadline and std::chrono::steady_clock::now() >= *options.deadline )
		return asio::error::timed_out;
	value.id = next_id();
	value.address = {name, topic};
	return {};
}

void domain_state::async_publish(message value, reliability delivery, publish_options options, send_handler done)
{
	implementation->async_publish(std::move(value), delivery, options, std::move(done));
}

subscription_ptr domain_state::subscribe(std::string topic, subscribe_options options, message_handler handler)
{
	auto executor = options.executor.value_or(asio::any_io_executor(serial));
	auto queue = std::make_shared<queue_state>(queues, std::move(executor), std::move(options),
		std::move(handler), reporter());
	auto subscriber = std::make_shared<subscription_state>(shared_from_this(), std::move(topic), std::move(queue));
	asio::post(serial, [self = shared_from_this(), subscriber] {
		self->subscribe_on_strand(subscriber);
	});
	return subscriber;
}

void domain_state::subscribe_on_strand(const std::shared_ptr<subscription_state> &subscriber)
{
	auto error = open_status();
	if( subscriber->closing )
		error = asio::error::operation_aborted;
	if( error )
	{
		subscriber->finish_registration(error);
		return;
	}
	if( not valid_topic(subscriber->topic) )
	{
		subscriber->finish_registration(make_error_code(errc::invalid_topic));
		return;
	}
	const auto &queue = *subscriber->queue;
	if( not queue.handler or not queue.limits.queue_messages or not queue.limits.queue_bytes or not queue.executor )
	{
		subscriber->finish_registration(make_error_code(errc::invalid_configuration));
		return;
	}
	queue_topic(subscriber->topic, [this, subscriber] { register_subscription(subscriber); });
}

void domain_state::queue_topic(const std::string &topic, topic_operation action)
{
	auto &entry = topics[topic];
	if( entry.busy )
	{
		entry.waiting.push_back(std::move(action));
		return;
	}
	entry.busy = true;
	std::move(action)();
}

void domain_state::finish_topic(const std::string &topic)
{
	auto entry = topics.find(topic);
	if( not entry->second.waiting.empty() )
	{
		auto next = std::move(entry->second.waiting.front());
		entry->second.waiting.pop_front();
		asio::post(serial, [self = shared_from_this(), next = std::move(next)]() mutable { std::move(next)(); });
		return;
	}
	entry->second.busy = false;
	if( entry->second.subscribers.empty() and not entry->second.registered )
		topics.erase(entry);
	finish_close();
}

void domain_state::register_subscription(const std::shared_ptr<subscription_state> &subscriber)
{
	auto complete = [this, subscriber](error_code error) {
		auto &entry = topics.at(subscriber->topic);
		if( not error )
			entry.registered = true;
		if( subscriber->closing or queues->stopping.load() )
			error = asio::error::operation_aborted;
		if( not error )
		{
			entry.subscribers.insert(subscriber);
			{
				std::lock_guard lock(config_mutex);
				endpoints.insert(subscriber);
			}
			subscriber->finish_registration({});
			finish_topic(subscriber->topic);
			return;
		}
		remove_registration(subscriber->topic, [this, subscriber, error](error_code cleanup_error) {
			remember_error(cleanup_error);
			subscriber->finish_registration(error);
			finish_topic(subscriber->topic);
		});
	};

	if( subscriber->closing or queues->stopping.load() )
	{
		complete(asio::error::operation_aborted);
		return;
	}
	if( topics.at(subscriber->topic).registered )
	{
		complete({});
		return;
	}

	implementation->async_subscribe(subscriber->topic, asio::bind_cancellation_slot(subscriber->registration_cancel.slot(),
		[self = shared_from_this(), complete = std::move(complete)](error_code error) mutable {
			asio::post(self->serial, [self, complete = std::move(complete), error]() mutable { complete(error); });
		}));
}

void domain_state::remove_registration(const std::string &topic, completion<> done)
{
	auto &entry = topics.at(topic);
	if( not entry.subscribers.empty() or not std::exchange(entry.registered, false) or queues->stopping.load() )
	{
		std::move(done)(error_code{});
		return;
	}
	implementation->async_unsubscribe(topic, [self = shared_from_this(), done = std::move(done)](error_code error) mutable {
		asio::post(self->serial, [self, done = std::move(done), error]() mutable { std::move(done)(error); });
	});
}

void domain_state::unsubscribe(const std::shared_ptr<subscription_state> &subscriber,
	completion<> done)
{
	queue_topic(subscriber->topic, [this, subscriber, done = std::move(done)]() mutable {
		topics.at(subscriber->topic).subscribers.erase(subscriber);
		remove_registration(subscriber->topic, [this, subscriber, done = std::move(done)](error_code error) mutable {
			std::move(done)(error);
			finish_topic(subscriber->topic);
		});
	});
}

result<void> domain_state::deliver(message value, reliability delivery, publish_options options)
{
	if( queues->stopping.load() )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	if( value.address.domain != name or not valid_topic(value.address.topic) )
	{
		const auto error = make_error_code(errc::invalid_message);
		reporter()(error, std::move(value.address), value.id);
		return sys_unexpected(error);
	}
	const auto size = value.bytes().size();
	if( supported.max_payload_bytes and size > *supported.max_payload_bytes )
	{
		const auto error = make_error_code(errc::message_too_large);
		reporter()(error, std::move(value.address), value.id);
		return sys_unexpected(error);
	}
	const auto expired = [&] {
		return options.deadline and std::chrono::steady_clock::now() >= *options.deadline;
	};
	if( expired() )
		return sys_unexpected(error_code(asio::error::timed_out));

	const auto found = topics.find(value.address.topic);
	if( delivery == reliability::best_effort )
	{
		if( found != topics.end() )
		{
			auto shared = std::make_shared<const message>(std::move(value));
			for(const auto &subscriber : found->second.subscribers)
				subscriber->queue->enqueue(shared);
		}
		return {};
	}
	if( found == topics.end() )
		return sys_unexpected(make_error_code(errc::no_subscribers));

	std::lock_guard lock(queues->mutex);
	if( queues->stopping.load() )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	std::vector<queue_state *> matching;
	for(const auto &subscriber : found->second.subscribers) {
		auto &queue = *subscriber->queue;
		if( queue.accepting() )
		{
			if( not queue.has_space(size) )
				return sys_unexpected(make_error_code(errc::queue_full));
			matching.push_back(&queue);
		}
	}
	if( matching.empty() )
		return sys_unexpected(make_error_code(errc::no_subscribers));

	auto shared = std::make_shared<const message>(std::move(value));
	std::vector<queue_state::items> prepared(matching.size());
	for(std::size_t i = 0; i < matching.size(); ++i) {
		prepared[i].push_back(shared);
		matching[i]->schedule();
	}
	if( expired() )
		return sys_unexpected(error_code(asio::error::timed_out));
	for(std::size_t i = 0; i < matching.size(); ++i)
		matching[i]->commit(prepared[i], size);
	return {};
}

backend_diagnostic domain_state::reporter()
{
	return [weak = weak_from_this()](error_code error,
		std::optional<topic_address> address, std::optional<message_id> id) {
		if( auto self = weak.lock(); self and self->diagnostic )
			asio::post(self->serial, [self, event = diagnostic_event{error, std::move(address), id}]() mutable {
				if( not self->closed )
				{
					try {
						self->diagnostic(std::move(event));
					} catch (...) {
						// Diagnostics cannot affect I/O completion.
					}
				}
			});
	};
}

message_id domain_state::next_id()
{
	message_id id{};
	std::ranges::copy(id_prefix, id.begin());
	auto value = ++sequence;
	for(auto it = id.rbegin(); it != id.rbegin() + 8; ++it) {
		*it = static_cast<std::byte>(value & 0xffU);
		value >>= 8;
	}
	return id;
}

void domain_state::request_close(completion<> done)
{
	bool first;
	{
		std::lock_guard lock(queues->mutex);
		first = not queues->stopping.exchange(true);
	}
	if( first or done )
		asio::post(serial, [self = shared_from_this(), done = std::move(done)]() mutable {
			self->begin_close(std::move(done));
		});
}

void domain_state::begin_close(completion<> done)
{
	if( closed )
	{
		if( done )
			std::move(done)(close_error);
		return;
	}
	if( done )
		close_waiters.push_back(std::move(done));
	if( not std::exchange(closing, true) )
	{
		{
			std::lock_guard lock(config_mutex);
			for(const auto &endpoint : endpoints)
				endpoint->close();
		}
		if( not backend_closed )
			implementation->async_close([self = shared_from_this()](error_code error) {
				asio::post(self->serial, [self, error] {
					self->remember_error(error);
					self->backend_closed = true;
					self->finish_close();
				});
			});
	}
	finish_close();
}

void domain_state::remember_error(error_code error)
{
	if( error and not close_error )
		close_error = error;
}

void domain_state::release_endpoint(const std::shared_ptr<endpoint_state> &endpoint, error_code error)
{
	remember_error(error);
	{
		std::lock_guard lock(config_mutex);
		endpoints.erase(endpoint);
	}
	finish_close();
}

void domain_state::finish_close()
{
	if( not closing or closed or not backend_closed or (starting and not start_error) or not topics.empty() )
		return;
	{
		std::lock_guard lock(config_mutex);
		if( not endpoints.empty() )
			return;
	}
	closed = true;
	for(auto &done : std::exchange(close_waiters, {}))
		std::move(done)(close_error);
}

} //namespace riwo::bus::detail
