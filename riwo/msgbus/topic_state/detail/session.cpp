// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "session.h"
#include "memory_store.h"
#include <riwo/msgbus/detail/domain_state.h>
#include <riwo/msgbus/subscription.h>
#include <riwo/msgbus/publisher.h>

namespace riwo::msgbus::topic_state::detail { namespace
{

[[nodiscard]] asio::thread_pool &store_workers()
{
	// The exclusive lease and run_next() serialize I/O for each store, even
	// across suspension. Let unrelated stores make progress during a flush.
	static asio::thread_pool pool (
		std::clamp(std::thread::hardware_concurrency(), 2u, 4u)
	);
	return pool;
}

template <typename Work>
[[nodiscard]] auto run_store_io(Work work)
{
	return asio::co_spawn(store_workers(),
	[work = std::move(work)]() mutable -> awaitable<std::invoke_result_t<Work&>>
	{
		auto operation = std::move(work);
		try {
			co_return operation();
		}
		catch(...) {
			co_return sys_unexpected(make_error_code(errc::state_storage_failed));
		}
	},
	asio::use_awaitable);
}

} //namespace

session::session(const msgbus::detail::domain_state_ptr &owner,
	topic_state::binding target, transport_options options
) :
	serial(msgbus::detail::get_strand(*owner)), domain_name(owner->name()),
	binding(normalize_binding(std::move(target))), transport(std::move(options)), m_owner(owner)
{

}

session::~session() = default;

binding session::normalize_binding(topic_state::binding target)
{
	if( target.authority_id.empty() )
		target.authority_id = "default";
	return target;
}

void session::enqueue(awaitable<void> work, task_handler done)
{
	m_tasks.emplace_back(task {
		.work = std::move(work),
		.done = std::move(done)
	});
	run_next();
}

void session::close(msgbus::detail::completion_t<> done)
{
	if( is_closed() )
	{
		if( done )
			std::move(done)(error_code{});
		return ;
	}
	asio::post(serial, [self = shared_from_this(), done = std::move(done)]() mutable
	{
		if( self->is_closed() )
		{
			if( done )
				std::move(done)(error_code{});
			return ;
		}
		if( done )
			self->m_close_waiters.push_back(std::move(done));

		if( self->m_stopping.exchange(true) )
			return ;

		self->stopped();
		if( self->m_on_registered )
			std::exchange(self->m_on_registered, {})(asio::error::operation_aborted);

		for(auto readers=self->m_readers; auto &reader : readers)
		{
			msgbus::detail::request_close(self->m_owner, reader, [self, reader](error_code)
			{
				std::erase(self->m_readers, reader);
				self->finish_close();
			});
		}
		std::vector<msgbus::detail::publisher_state_ptr> writers {};
		for(auto &[writer, closing] : self->m_writers)
		{
			if( not closing )
				writers.push_back(writer);
		}
		for(const auto &writer : writers)
			self->retire_writer(writer);

		self->finish_close();
	});
}

bool session::is_closed() const noexcept
{
	return m_closed.load();
}

bool session::is_stopping() const noexcept
{
	return m_stopping.load();
}

bool session::is_ready() const noexcept
{
	return m_ready and not is_stopping();
}

void session::listen(std::initializer_list<std::string> routes, msgbus::detail::completion_t<> done)
{
	const auto owner = m_owner.lock();
	if( not owner or is_stopping() )
	{
		std::move(done)(asio::error::operation_aborted);
		return ;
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
			if( auto self = weak.lock(); self and self->is_ready() )
			{
				// Keep the subscription's delivery active while queued or processing.
				co_await asio::async_initiate<decltype(asio::use_awaitable), void(std::exception_ptr)>(
					[&self, &value](auto completion) {
						self->enqueue(self->receive(value), std::move(completion));
					},
					asio::use_awaitable
				);
			}
		});
		m_readers.push_back(reader);

		msgbus::detail::wait_subscription_registration(*reader, {},
		[self = shared_from_this()](const error_code &error)
		{
			if( error and not self->m_registration_error )
				self->m_registration_error = error;

			if( --self->m_registering )
				return ;

			self->m_ready = not self->m_registration_error and not self->is_stopping();
			if( self->m_on_registered )
				std::exchange(self->m_on_registered, {})(self->m_registration_error);
		});
	}
}

void session::transmit(std::string route, const packet &packet, optional<clock_t::time_point> deadline)
{
	if( not is_ready() )
		return ;

	auto owner = m_owner.lock();
	if( not owner )
	{
		diagnose(asio::error::not_connected);
		close({});
		return ;
	}
	auto writer = msgbus::detail::make_domain_publisher(*owner, std::move(route), {});
	if( not writer )
	{
		diagnose(writer.error());
		if( writer.error() == asio::error::operation_aborted or
			writer.error() == asio::error::not_connected )
			close({});
		return ;
	}
	m_writers.emplace(*writer, false);

	owner->publish(*writer, message({}, {}, encode(packet)), {.deadline = deadline}, {},
	[self = shared_from_this(), endpoint = *writer](const error_code &error, publish_receipt)
	{
		if( error and not self->is_stopping() )
			self->diagnose(error);
		self->retire_writer(endpoint);
	});
}

size_t session::dropped() const
{
	size_t total = 0;
	for(auto &reader : m_readers)
		total += msgbus::detail::dropped_messages(*reader);
	return total;
}

error_code session::attach(std::shared_ptr<store> record_store)
{
	if( not record_store )
		record_store = make_memory_store();

	auto lease = store::lease::acquire(std::move(record_store));
	if( not lease )
		return lease.error();

	m_store.emplace(std::move(*lease));
	return {};
}

awaitable<sys_expected<optional<store::record_t>>> session::load_record()
{
	// A fresh in-memory session needs no worker. Copying an existing record
	// on reopen can be expensive, so keep that work off the domain strand.
	auto &target = m_store->get();
	if( auto *memory = dynamic_cast<memory_store*>(target.get()); memory and not memory->has_record() )
		co_return optional<store::record_t>{};

	auto work = [target]{ return target->load(); };
	co_return co_await run_store_io(std::move(work));
}

awaitable<error_code> session::save_record(store::record_t record)
{
	if( not storage_ok() )
		co_return make_error_code(errc::state_storage_failed);

	// run_next() and the lease already serialize access. Only the built-in
	// store can take ownership without running arbitrary code on the strand.
	if( auto *memory = dynamic_cast<memory_store*>(m_store->get().get()) )
	{
		memory->replace_owned(std::move(record));
		co_return error_code{};
	}
	m_storage_pending = true;
	auto work = [record_store = m_store->get(), record = std::move(record)]{
		return record_store->replace(record);
	};
	sys_expected<void> stored;
	try {
		stored = co_await run_store_io(std::move(work));
	}
	catch(...) {
		stored = sys_unexpected(make_error_code(errc::state_storage_failed));
	}
	m_storage_pending = false;
	if( stored )
		co_return error_code{};

	m_storage_failed = true;
	diagnose(stored.error());

	co_return make_error_code(errc::state_storage_failed);
}

bool session::storage_ok() const noexcept
{
	return not m_storage_failed;
}

bool session::storage_pending() const noexcept
{
	return m_storage_pending;
}

void session::diagnose(error_code error) const noexcept
{
	if( transport.on_diagnostic )
	{
		try { transport.on_diagnostic(error); }
		catch(...) {}
	}
}

void session::finish_close()
{
	if( not is_stopping() or m_running or not m_tasks.empty() or has_pending_work() or
		not m_readers.empty() or not m_writers.empty() or is_closed() )
		return ;

	m_store.reset();
	m_closed = true;

	for(auto &done : std::exchange(m_close_waiters, {}))
		std::move(done)(error_code{});
}

void session::retire_writer(const msgbus::detail::publisher_state_ptr &writer)
{
	if(auto found = m_writers.find(writer);
		found == m_writers.end() or std::exchange(found->second, true) )
		return ;

	msgbus::detail::request_close(m_owner, writer,
	[self = shared_from_this(), writer](error_code)
	{
		self->m_writers.erase(writer);
		self->finish_close();
	});
}

void session::stopped()
{

}

bool session::has_pending_work() const noexcept
{
	return false;
}

void session::run_next()
{
	if( m_running or m_tasks.empty() )
		return ;

	auto [work, done] = std::move(m_tasks.front());
	m_tasks.pop_front();
	m_running = true;

	asio::co_spawn(serial, std::move(work),
	[self = shared_from_this(), completion = std::move(done)](std::exception_ptr error) mutable
	{
		if( completion )
			std::move(completion)(error);

		else if( error )
			self->diagnose(exception_error(error));

		self->m_running = false;
		self->run_next();
		self->finish_close();
	});
}

} //namespace riwo::msgbus::topic_state::detail
