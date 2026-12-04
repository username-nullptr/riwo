// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "session.h"
#include <riwo/msgbus/detail/domain_state.h>
#include <riwo/msgbus/publisher.h>
#include <riwo/msgbus/subscription.h>

namespace riwo::msgbus::topic_state::detail
{

namespace
{

asio::thread_pool &store_workers()
{
	// Use a shared worker for blocking regular-file I/O, as in Core INI.
	static asio::thread_pool pool(1);
	return pool;
}

template <typename Work>
auto run_store_io(Work work)
{
	return asio::co_spawn(store_workers(),
		[work = std::move(work)]() mutable -> awaitable<std::invoke_result_t<Work&>>
		{
			auto operation = std::move(work);
			try { co_return operation(); }
			catch(...) { co_return sys_unexpected(make_error_code(errc::state_storage_failed)); }
		}, asio::use_awaitable);
}

} //namespace

session::session(const msgbus::detail::domain_state_ptr &owner, topic_state::binding target, transport_options options) :
	serial(msgbus::detail::get_strand(*owner)), domain_name(owner->name()),
	binding(std::move(target)), transport(std::move(options)), m_owner(owner)
{
}

session::~session() = default;

void session::enqueue(awaitable<void> work, task_handler done)
{
	m_tasks.push_back({std::move(work), std::move(done)});
	run_next();
}

void session::run_next()
{
	if( m_running or m_tasks.empty() )
		return;
	auto next = std::move(m_tasks.front());
	m_tasks.pop_front();
	m_running = true;
	asio::co_spawn(serial, std::move(next.work),
		[self = shared_from_this(), done = std::move(next.done)](std::exception_ptr error) mutable
		{
			if( done )
				std::move(done)(error);
			else if( error )
				self->diagnose(riwo::exception_error(error));
			self->m_running = false;
			self->run_next();
			self->finish_close();
		});
}

void session::listen(std::initializer_list<std::string> routes, msgbus::detail::completion_t<> done)
{
	const auto owner = m_owner.lock();
	if( not owner or is_stopping() )
	{
		std::move(done)(asio::error::operation_aborted);
		return;
	}
	m_registering = routes.size();
	m_on_registered = std::move(done);
	for(const auto &route : routes)
	{
		auto options = transport.subscription;
		options.executor = serial;
		auto reader = owner->subscribe(route, std::move(options),
			[weak = weak_from_this()](const message &value) -> awaitable<void>
			{
				if( auto self = weak.lock(); self and self->ready() )
				{
					// Keep the subscription's delivery active while queued or processing.
					co_await asio::async_initiate<decltype(asio::use_awaitable), void(std::exception_ptr)>(
						[&self, &value](auto completion) {
							self->enqueue(self->receive(value), std::move(completion));
						}, asio::use_awaitable);
				}
			});
		m_readers.push_back(reader);
		msgbus::detail::wait_subscription_registration(*reader, {}, [self = shared_from_this()](error_code error)
		{
			if( error and not self->m_registration_error )
				self->m_registration_error = error;
			if( --self->m_registering )
				return;
			self->m_ready = not self->m_registration_error and not self->is_stopping();
			if( self->m_on_registered )
				std::exchange(self->m_on_registered, {})(self->m_registration_error);
		});
	}
}

void session::transmit(std::string route, packet packet, optional<clock::time_point> deadline)
{
	if( not ready() )
		return;
	auto owner = m_owner.lock();
	if( not owner )
	{
		diagnose(asio::error::not_connected);
		close({});
		return;
	}
	auto writer = msgbus::detail::make_domain_publisher(*owner, std::move(route), {});
	if( not writer )
	{
		diagnose(writer.error());
		if( writer.error() == asio::error::operation_aborted or writer.error() == asio::error::not_connected )
			close({});
		return;
	}
	m_writers.emplace(*writer, false);
	owner->publish(*writer, message({}, {}, encode(packet)), {.deadline = deadline}, {},
		[self = shared_from_this(), endpoint = *writer](error_code error, publish_receipt)
		{
			if( error and not self->is_stopping() )
				self->diagnose(error);
			self->retire_writer(endpoint);
		});
}

void session::retire_writer(const msgbus::detail::publisher_state_ptr &writer)
{
	const auto found = m_writers.find(writer);
	if( found == m_writers.end() or std::exchange(found->second, true) )
		return;
	msgbus::detail::request_close(m_owner, writer, [self = shared_from_this(), writer](error_code)
	{
		self->m_writers.erase(writer);
		self->finish_close();
	});
}

size_t session::dropped() const
{
	size_t total = 0;
	for(const auto &reader : m_readers)
		total += msgbus::detail::dropped_messages(*reader);
	return total;
}

void session::close(msgbus::detail::completion_t<> done)
{
	if( is_closed() )
	{
		if( done )
			std::move(done)(error_code{});
		return;
	}
	asio::post(serial, [self = shared_from_this(), done = std::move(done)]() mutable
	{
		if( self->is_closed() )
		{
			if( done )
				std::move(done)(error_code{});
			return;
		}
		if( done )
			self->m_close_waiters.push_back(std::move(done));
		if( self->m_stopping.exchange(true) )
			return;
		self->stopped();
		if( self->m_on_registered )
			std::exchange(self->m_on_registered, {})(asio::error::operation_aborted);
		const auto readers = self->m_readers;
		for(const auto &reader : readers)
		{
			msgbus::detail::request_close(self->m_owner, reader, [self, reader](error_code)
			{
				std::erase(self->m_readers, reader);
				self->finish_close();
			});
		}
		std::vector<msgbus::detail::publisher_state_ptr> writers;
		for(const auto &[writer, closing] : self->m_writers)
			if( not closing )
				writers.push_back(writer);
		for(const auto &writer : writers)
			self->retire_writer(writer);
		self->finish_close();
	});
}

void session::finish_close()
{
	if( not is_stopping() or m_running or not m_tasks.empty() or timers_pending() or
		not m_readers.empty() or not m_writers.empty() or is_closed() )
		return;
	m_store.reset();
	m_closed = true;
	for(auto &done : std::exchange(m_close_waiters, {}))
		std::move(done)(error_code{});
}

error_code session::attach(std::shared_ptr<store> record_store)
{
	auto lease = store::lease::acquire(std::move(record_store));
	if( not lease )
		return lease.error();
	m_store.emplace(std::move(*lease));
	return {};
}

awaitable<sys_expected<optional<value>>> session::load_record()
{
	return run_store_io([record_store = m_store->get()] { return record_store->load(); });
}

awaitable<error_code> session::save_record(value record)
{
	if( not storage_ok() )
		co_return make_error_code(errc::state_storage_failed);

	m_storage_pending = true;
	auto work = [record_store = m_store->get(), record = std::move(record)] { return record_store->replace(record); };
	sys_expected<void> stored;
	try
	{
		stored = co_await run_store_io(std::move(work));
	}
	catch(...) { stored = sys_unexpected(make_error_code(errc::state_storage_failed)); }
	m_storage_pending = false;
	if( stored )
		co_return error_code{};

	m_storage_failed = true;
	diagnose(stored.error());
	co_return make_error_code(errc::state_storage_failed);
}

void session::diagnose(error_code error) const noexcept
{
	if( transport.on_diagnostic )
	{
		try { transport.on_diagnostic(error); }
		catch(...) {}
	}
}

} //namespace riwo::msgbus::topic_state::detail
