// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "domain_state.h"
#include "publisher_state.h"
#include "subscription_state.h"

#include "request.h"
#include "address.h"
#include "queue.h"

#include <random>

namespace riwo::msgbus::detail
{

domain_state::domain_state
(strand_t exec, std::string_view dom, domain_options options, backend_factory create) :
	serial(std::move(exec)), m_name(dom), m_queues(std::make_shared<queue_group>()),
	m_diagnostic(std::move(options.on_diagnostic)), m_factory(std::move(create))
{
	std::random_device random;
	for(auto &byte : m_id_prefix)
		byte = static_cast<std::byte>(random() & 0xffU);
}

void domain_state::open(asio::cancellation_slot slot, completion_t<> done)
{
	{
		std::lock_guard lock(m_config_mutex);
		m_frozen = true;
	}
	auto op = make_request(std::move(done), serial, slot);
	asio::post(serial, [self = shared_from_this(), op = std::move(op)]
	{
		if( op->cancelled )
			op->finish(asio::error::operation_aborted);
		else
		{
			self->open_on_strand([op](error_code error) {
				op->finish(op->cancelled ? error_code(asio::error::operation_aborted) : error);
			});
		}
	});
}

void domain_state::request_close(completion_t<> done)
{
	bool first;
	{
		std::lock_guard lock(m_queues->mutex);
		first = not m_queues->stopping.exchange(true);
	}
	if( first or done )
	{
		asio::post(serial,
		[self = shared_from_this(), done = std::move(done)]() mutable {
			self->begin_close(std::move(done));
		});
	}
}

void domain_state::request_close
(domain_state_ptr owner, const publisher_state_ptr &publisher, completion_t<> done)
{
	request_endpoint_close(std::move(owner), publisher, std::move(done));
}

void domain_state::request_close
(domain_state_ptr owner, const subscription_state_ptr &subscriber, completion_t<> done)
{
	subscriber->queue->stop();
	request_endpoint_close(std::move(owner), subscriber, std::move(done));
}

void domain_state::publish(const publisher_state_ptr &publisher, message value,
	publish_options options, asio::cancellation_slot slot, completion_t<publish_receipt> done)
{
	if( not options.deadline and publisher->delivery == reliability::reliable )
		options.deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);

	auto op = make_request(std::move(done), serial, slot);
	asio::post(serial, [self = shared_from_this(),
		publisher, value = std::move(value), options, op = std::move(op)
	]() mutable {
		self->send(publisher, std::move(value), options, op);
	});
}

sys_expected<publisher_state_ptr>
domain_state::make_publisher(std::string topic, publisher_options options)
{
	std::lock_guard lock(m_config_mutex);
	if( auto error = open_status() )
		return sys_unexpected(error);

	if( not valid_topic(topic) )
		return sys_unexpected(make_error_code(errc::invalid_topic));

	if( options.delivery != reliability::best_effort and options.delivery != reliability::reliable )
		return sys_unexpected(make_error_code(errc::invalid_configuration));

	if( options.delivery == reliability::reliable and not m_supported.reliable_delivery )
		return sys_unexpected(make_error_code(errc::qos_not_supported));

	auto publisher = std::make_shared<publisher_state>(serial, std::move(topic), options.delivery);
	m_publishers.emplace(publisher);
	return publisher;
}

subscription_state_ptr domain_state::subscribe
(std::string topic, subscribe_options options, message_handler handler)
{
	auto executor = options.executor.value_or(asio::any_io_executor(serial));
	auto queue = std::make_shared<queue_state>(m_queues,
		std::move(executor), std::move(options), std::move(handler), reporter()
	);
	auto subscriber = std::make_shared<subscription_state>
		(serial, std::move(topic), std::move(queue));

	asio::post(serial, [self = shared_from_this(), subscriber]{
		self->subscribe_on_strand(subscriber);
	});
	return subscriber;
}

sys_expected<void> domain_state::set_backend(std::unique_ptr<backend> value)
{
	std::lock_guard lock(m_config_mutex);
	if( m_queues->stopping.load() )
		return sys_unexpected(error_code(asio::error::operation_aborted));

	if( m_frozen or not value )
		return sys_unexpected(make_error_code(errc::invalid_configuration));

	m_backend.swap(value);
	return {};
}

error_code domain_state::open_status() const
{
	if( m_queues->stopping.load() )
		return asio::error::operation_aborted;
	return m_start_error.value_or(error_code(asio::error::not_connected));
}

void domain_state::open_on_strand(completion_t<> done)
{
	if( m_queues->stopping.load() )
	{
		std::move(done)(asio::error::operation_aborted);
		return ;
	}
	if( m_start_error )
	{
		std::move(done)(*m_start_error);
		return ;
	}
	m_start_waiters.push_back(std::move(done));
	if( std::exchange(m_starting, true) )
		return ;

	if( not m_backend )
	{
		try {
			m_backend = m_factory();
		}
		catch (...)
		{
			finish_start(make_error_code(errc::backend_unavailable));
			return ;
		}
		if( not m_backend )
		{
			finish_start(make_error_code(errc::backend_unavailable));
			return ;
		}
	}
	m_factory = {};
	m_backend_closed = false;

	m_backend->async_start (
		{
			.exec = serial,
			.domain = m_name,
			.deliver = [weak = weak_from_this()]
			(message value, reliability delivery, publish_options options) -> sys_expected<void>
			{
				if( auto self = weak.lock() )
					return self->deliver(std::move(value), delivery, options);
				return sys_unexpected(error_code(asio::error::operation_aborted));
			},
			.report = reporter()
		},
		[self = shared_from_this()](error_code error, capabilities value)
		{
			asio::post(self->serial, [self, error, value]{
				self->finish_start(error, value);
			});
		}
	);
}

void domain_state::begin_close(completion_t<> done)
{
	if( m_closed )
	{
		if( done )
			std::move(done)(m_close_error);
		return ;
	}
	if( done )
		m_close_waiters.push_back(std::move(done));

	if( not std::exchange(m_closing, true) )
	{
		auto self = shared_from_this();
		{
			std::lock_guard lock(m_config_mutex);
			for(auto &publisher : m_publishers)
				request_close(self, publisher, {});
		}
		for(auto &subscriber : m_subscriptions)
			request_close(self, subscriber, {});

		if( not m_backend_closed )
		{
			m_backend->async_close([self](error_code error)
			{
				asio::post(self->serial, [self, error]
				{
					self->remember_error(error);
					self->m_backend_closed = true;
					self->finish_close();
				});
			});
		}
	}
	finish_close();
}

void domain_state::remember_error(error_code error)
{
	if( error and not m_close_error )
		m_close_error = error;
}

template <typename State>
void domain_state::request_endpoint_close
(domain_state_ptr owner, const std::shared_ptr<State> &state, completion_t<> done)
{
	if( auto &endpoint = state->endpoint; not endpoint.closing.exchange(true) or done )
	{
		asio::post(endpoint.serial,
		[owner = std::move(owner), state, done = std::move(done)]() mutable
		{
			if( not state->endpoint.begin_close(std::move(done)) )
				return ;

			if( owner )
				owner->close_endpoint(state);

			else // A handle with an expired domain has already closed or never became active.
				state->endpoint.finish({});
		});
	}
}

void domain_state::close_endpoint(const publisher_state_ptr &publisher)
{
	if( publisher->active.empty() )
	{
		finish_publisher_close(publisher);
		return ;
	}
	for(auto &op : publisher->active)
		op->cancel();
}

void domain_state::close_endpoint(const subscription_state_ptr &subscriber)
{
	if( not subscriber->registration_error )
	{
		subscriber->registration_cancel.emit(asio::cancellation_type::terminal);
		return ;
	}
	auto wait_for_callback = [this, subscriber](error_code error)
	{
		subscriber->queue->on_idle([self = shared_from_this(), subscriber, error]
		{
			asio::post(self->serial, [self, subscriber, error]
			{
				subscriber->endpoint.finish(error);
				self->remember_error(error);

				self->m_subscriptions.erase(subscriber);
				self->finish_close();
			});
		});
	};
	if( *subscriber->registration_error )
	{
		wait_for_callback({});
		return ;
	}
	queue_topic(subscriber->endpoint.topic,
	[this, subscriber, done = std::move(wait_for_callback)]() mutable
	{
		const auto &topic = subscriber->endpoint.topic;
		m_topics.at(topic).subscribers.erase(subscriber->queue);

		remove_registration(topic,
		[this, subscriber, done = std::move(done)](error_code error)
		{
			done(error);
			finish_topic(subscriber->endpoint.topic);
		});
	});
}

void domain_state::finish_publisher_close(const publisher_state_ptr &publisher)
{
	publisher->endpoint.finish({});
	{
		std::lock_guard lock(m_config_mutex);
		m_publishers.erase(publisher);
	}
	finish_close();
}

void domain_state::finish_close()
{
	if( not m_closing or m_closed or not m_backend_closed or (m_starting and not m_start_error) or
		not m_topics.empty() or not m_subscriptions.empty() )
		return ;
	{
		std::lock_guard lock(m_config_mutex);
		if( not m_publishers.empty() )
			return ;
	}
	m_closed = true;
	for(auto &done : std::exchange(m_close_waiters, {}))
		std::move(done)(m_close_error);
}

void domain_state::send(const publisher_state_ptr &publisher, message value,
	publish_options options, const std::shared_ptr<request<publish_receipt>> &op)
{
	if( publisher->endpoint.closing or op->cancelled )
	{
		op->finish(asio::error::operation_aborted, {});
		return ;
	}
	if( auto error = prepare_publish(value, publisher->endpoint.topic, options) )
	{
		op->finish(error, {});
		return ;
	}
	op->cancel_wait = {};
	publisher->active.insert(op);

	auto done = [self = shared_from_this(), publisher, op, id = value.id]
	(error_code outcome, acknowledgement confirmed)
	{
		asio::post(self->serial, [self, publisher, op, id, outcome, confirmed]
		{
			publisher->active.erase(op);
			op->finish(outcome, outcome ? publish_receipt{} : publish_receipt{id, confirmed});

			if( publisher->endpoint.close_started and publisher->active.empty() )
				self->finish_publisher_close(publisher);
		});
	};
	m_backend->async_publish(std::move(value), publisher->delivery, options,
		asio::bind_cancellation_slot(op->signal.slot(), std::move(done))
	);
}

error_code domain_state::prepare_publish
(message &value, const std::string &topic, const publish_options &options)
{
	if( m_queues->stopping.load() )
		return asio::error::operation_aborted;

	if( m_supported.max_payload_bytes and value.bytes().size() > *m_supported.max_payload_bytes )
		return make_error_code(errc::message_too_large);

	if( options.deadline and std::chrono::steady_clock::now() >= *options.deadline )
		return asio::error::timed_out;

	value.id = next_id();
	value.address = {.domain = m_name, .topic = topic};
	return {};
}

void domain_state::register_subscription(const subscription_state_ptr &subscriber)
{
	auto complete = [this, subscriber](error_code error)
	{
		const auto &topic = subscriber->endpoint.topic;
		auto &entry = m_topics.at(topic);

		if( not error )
			entry.registered = true;

		if( subscriber->endpoint.closing or m_queues->stopping.load() )
			error = asio::error::operation_aborted;

		if( not error )
		{
			entry.subscribers.insert(subscriber->queue);
			m_subscriptions.insert(subscriber);

			finish_registration(subscriber, {});
			finish_topic(topic);
			return ;
		}
		remove_registration(topic, [this, subscriber, error](error_code cleanup_error)
		{
			remember_error(cleanup_error);
			finish_registration(subscriber, error);
			finish_topic(subscriber->endpoint.topic);
		});
	};

	if( subscriber->endpoint.closing or m_queues->stopping.load() )
	{
		complete(asio::error::operation_aborted);
		return ;
	}
	const auto &topic = subscriber->endpoint.topic;
	if( m_topics.at(topic).registered )
	{
		complete({});
		return ;
	}
	m_backend->async_subscribe(topic, asio::bind_cancellation_slot (
		subscriber->registration_cancel.slot(),
		[self = shared_from_this(), complete = std::move(complete)](error_code error) mutable
		{
			asio::post(self->serial,
			[self, complete = std::move(complete), error]() mutable {
				complete(error);
			});
		}
	));
}

void domain_state::remove_registration(const std::string &topic, completion_t<> done)
{
	if( auto &entry = m_topics.at(topic);
		not entry.subscribers.empty() or
		not std::exchange(entry.registered, false) or m_queues->stopping.load() )
	{
		std::move(done)(error_code{});
		return ;
	}
	m_backend->async_unsubscribe(topic,
	[self = shared_from_this(), done = std::move(done)](error_code error) mutable
	{
		asio::post(self->serial,
		[self, done = std::move(done), error]() mutable {
			std::move(done)(error);
		});
	});
}

void domain_state::subscribe_on_strand(const subscription_state_ptr &subscriber)
{
	auto error = open_status();
	if( subscriber->endpoint.closing )
		error = asio::error::operation_aborted;

	if( error )
	{
		finish_registration(subscriber, error);
		return ;
	}
	const auto &topic = subscriber->endpoint.topic;
	const auto wildcard = is_all_topics(topic);

	if( not wildcard and not valid_topic(topic) )
	{
		finish_registration(subscriber, make_error_code(errc::invalid_topic));
		return ;
	}
	if( auto &queue = *subscriber->queue;
		not queue.handler or not queue.limits.queue_messages or
		not queue.limits.queue_bytes or not queue.exec )
	{
		finish_registration(subscriber, make_error_code(errc::invalid_configuration));
		return ;
	}
	if( wildcard and not m_supported.wildcard_subscriptions )
	{
		finish_registration(subscriber, make_system_error_code(std::errc::operation_not_supported));
		return ;
	}
	queue_topic(topic, [this, subscriber]{
		register_subscription(subscriber);
	});
}

void domain_state::queue_topic(const std::string &topic, topic_operation_t action)
{
	auto &entry = m_topics[topic];
	if( entry.busy )
	{
		entry.waiting.push_back(std::move(action));
		return ;
	}
	entry.busy = true;
	std::move(action)();
}

void domain_state::finish_start(error_code error, const capabilities &value)
{
	{
		std::lock_guard lock(m_config_mutex);
		m_start_error = error;
		m_supported = value;
	}
	for(auto &waiter : std::exchange(m_start_waiters, {}))
	{
		std::move(waiter)(m_queues->stopping.load() ?
			error_code(asio::error::operation_aborted) : error
		);
	}
	finish_close();
}

void domain_state::finish_topic(const std::string &topic)
{
	auto entry = m_topics.find(topic);
	if( not entry->second.waiting.empty() )
	{
		auto next = std::move(entry->second.waiting.front());
		entry->second.waiting.pop_front();

		asio::post(serial,
		[self = shared_from_this(), next = std::move(next)]() mutable {
			std::move(next)();
		});
		return ;
	}
	entry->second.busy = false;
	if( entry->second.subscribers.empty() and not entry->second.registered )
		m_topics.erase(entry);
	finish_close();
}

void domain_state::finish_registration(const subscription_state_ptr &subscriber, error_code error)
{
	subscriber->finish_registration(error);
	if( subscriber->endpoint.close_started )
		close_endpoint(subscriber);
}

sys_expected<void> domain_state::deliver(message value, reliability delivery, publish_options options)
{
	if( m_queues->stopping.load() )
		return sys_unexpected(error_code(asio::error::operation_aborted));

	if( value.address.domain != m_name or not valid_topic(value.address.topic) )
	{
		const auto error = make_error_code(errc::invalid_message);
		reporter()(error, std::move(value.address), value.id);
		return sys_unexpected(error);
	}
	const auto size = value.bytes().size();
	if( m_supported.max_payload_bytes and size > *m_supported.max_payload_bytes )
	{
		const auto error = make_error_code(errc::message_too_large);
		reporter()(error, std::move(value.address), value.id);
		return sys_unexpected(error);
	}
	const auto expired = [&]{
		return options.deadline and std::chrono::steady_clock::now() >= *options.deadline;
	};
	if( expired() )
		return sys_unexpected(error_code(asio::error::timed_out));

	const std::array candidates {
		m_topics.find(value.address.topic),
		m_topics.find(all_topics_star),
		m_topics.find(all_topics_sharp)
	};
	if( delivery == reliability::best_effort )
	{
		std::shared_ptr<const message> shared;
		for(auto &found : candidates)
		{
			if( found == m_topics.end() or found->second.subscribers.empty() )
				continue;

			if( not shared )
				shared = std::make_shared<const message>(std::move(value));

			for(auto &queue : found->second.subscribers)
				queue->enqueue(shared);
		}
		return {};
	}
	std::lock_guard lock(m_queues->mutex);
	if( m_queues->stopping.load() )
		return sys_unexpected(error_code(asio::error::operation_aborted));

	std::array<queue_state*,8> inline_matches {};
	std::vector<queue_state*> overflow {};
	size_t inline_count = 0;

	for(auto &found : candidates)
	{
		if( found == m_topics.end() )
			continue;

		for(auto &queue : found->second.subscribers)
		{
			if( not queue->accepting() )
				continue;

			if( not queue->has_space(size) )
				return sys_unexpected(make_error_code(errc::queue_full));

			if( inline_count < inline_matches.size() )
				inline_matches[inline_count++] = queue.get();
			else
				overflow.push_back(queue.get());
		}
	}
	if( inline_count == 0 )
		return sys_unexpected(make_error_code(errc::no_subscribers));

	const auto matching = std::span(inline_matches).first(inline_count);
	auto shared = std::make_shared<const message>(std::move(value));

	// Prepare every node and schedule the drains before committing to any queue.
	queue_state::items_t prepared(matching.size() + overflow.size(), shared);

	for(auto *queue : matching)
		queue->schedule();

	for(auto *queue : overflow)
		queue->schedule();

	if( expired() )
		return sys_unexpected(error_code(asio::error::timed_out));

	for(auto *queue : matching)
		queue->commit_one(prepared, size);

	for(auto *queue : overflow)
		queue->commit_one(prepared, size);
	return {};
}

backend_diagnostic_t domain_state::reporter()
{
	return [weak = weak_from_this()]
	(error_code error, optional<address> address, const optional<message_id> &id)
	{
		if( auto self = weak.lock(); self and self->m_diagnostic )
		{
			asio::post(self->serial, [self,
				event = diagnostic_event {
					.address = std::move(address), .id = id, .error = error
				}
			]() mutable
			{
				if( not self->m_closed )
				{
					try {
						self->m_diagnostic(std::move(event));
					}
					catch (...) {
						// Diagnostics cannot affect I/O completion.
					}
				}
			});
		}
	};
}

message_id domain_state::next_id()
{
	message_id id{};
	std::ranges::copy(m_id_prefix, id.begin());

	auto value = ++m_sequence;
	for(auto it=id.rbegin(); it!=id.rbegin()+8; ++it)
	{
		*it = static_cast<std::byte>(value & 0xffU);
		value >>= 8;
	}
	return id;
}

} //namespace riwo::msgbus::detail
