// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "queue.h"

namespace riwo::msgbus::detail
{

queue_state::queue_state(queue_group_ptr owner, asio::any_io_executor callback_exec,
	subscribe_options options, message_handler_t callback, backend_diagnostic_t report) :
	exec(std::move(callback_exec)), group(std::move(owner)), limits(std::move(options)),
	handler(std::move(callback)), diagnostic(std::move(report))
{

}

void queue_state::on_idle(std::function<void()> callback)
{
	{
		std::lock_guard lock(group->mutex);
		if( m_running )
		{
			m_idle = std::move(callback);
			return ;
		}
	}
	callback();
}

void queue_state::enqueue(const std::shared_ptr<const message> &value)
{
	const auto size = value->bytes().size();
	{
		std::lock_guard lock(group->mutex);
		if( not accepting() )
			return ;

		if( has_space(size) )
		{
			items_t prepared {value};
			schedule();
			commit_one(prepared, size);
			return ;
		}
		++dropped;
	}
	diagnostic(make_error_code(errc::queue_full),
		value->source, value->id
	);
}

void queue_state::stop()
{
	std::lock_guard lock(group->mutex);
	m_stopped = true;
	m_pending.clear();
	m_bytes = 0;
}

bool queue_state::accepting() const noexcept
{
	return not m_stopped and not group->stopping.load();
}

bool queue_state::has_space(size_t size) const noexcept
{
	return m_pending.size() < limits.queue_messages and
		   size <= limits.queue_bytes - m_bytes;
}

void queue_state::schedule()
{
	if( not m_scheduled and not m_running )
	{
		asio::post(exec, [weak = weak_from_this()]
		{
			if( auto self = weak.lock() )
				self->drain();
		});
		m_scheduled = true;
	}
}

void queue_state::commit_one(items_t &prepared, size_t size) noexcept
{
	m_pending.splice(m_pending.end(), prepared, prepared.begin());
	m_bytes += size;
}

void queue_state::drain()
{
	std::shared_ptr<const message> value {};
	{
		std::lock_guard lock(group->mutex);
		m_scheduled = false;

		if( not accepting() or m_pending.empty() )
			return ;

		m_running = true;
		value = std::move(m_pending.front());

		m_pending.pop_front();
		m_bytes -= value->bytes().size();
	}
	std::exception_ptr error {};
	try
	{
		if( auto callback = handler(*value); callback.valid() )
		{
			asio::co_spawn(exec, std::move(callback),
			[self = shared_from_this(), value](const std::exception_ptr &callback_error) {
				self->finish_callback(*value, callback_error);
			});
			return ;
		}
	}
	catch (...) {
		error = std::current_exception();
	}
	finish_callback(*value, error);
}

void queue_state::finish_callback(const message &value, const std::exception_ptr &error)
{
	if( error )
		diagnostic(make_error_code(errc::callback_failed), value.source, value.id);

	std::function<void()> notify {};
	{
		std::lock_guard lock(group->mutex);
		m_running = false;

		notify = std::move(m_idle);
		if( accepting() and not m_pending.empty() )
			schedule();
	}
	if( notify )
		notify();
}

} //namespace riwo::msgbus::detail
