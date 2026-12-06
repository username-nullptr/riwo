// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "queue.h"
#include <array>

namespace riwo::msgbus::detail { namespace
{

// Yield to other work on the callback executor even while the queue stays full.
constexpr size_t drain_batch_size_v = 32;

} //namespace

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
			prepare_enqueue();
			commit_one(value, size);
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
	m_ready.clear();
	m_read = 0;
}

bool queue_state::accepting() const noexcept
{
	return not m_stopped and not group->stopping.load();
}

bool queue_state::has_space(size_t size) const noexcept
{
	const auto pending = m_enqueued - m_started.load(std::memory_order_acquire);
	const auto bytes = m_enqueued_bytes - m_started_bytes.load(std::memory_order_relaxed);
	return pending < limits.queue_messages and size <= limits.queue_bytes - bytes;
}

void queue_state::prepare_enqueue()
{
	const auto capacity = m_pending.capacity();
	if( m_pending.size() == capacity )
	{
		const auto growth = (std::min)((std::max)(capacity, size_t{1}), limits.queue_messages - capacity);
		m_pending.reserve(capacity + growth);
	}
	schedule();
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

void queue_state::commit_one(const std::shared_ptr<const message> &value, size_t size) noexcept
{
	m_pending.push_back(value);
	++m_enqueued;
	m_enqueued_bytes += size;
}

void queue_state::drain()
{
	std::array<std::shared_ptr<const message>, drain_batch_size_v> batch {};
	const auto limit = handler.type() == callback_type::async ? size_t{1} : batch.size();
	size_t count = 0;
	{
		std::lock_guard lock(group->mutex);
		m_scheduled = false;

		if( not accepting() )
			return ;

		while( count < limit )
		{
			if( m_read == m_ready.size() )
			{
				if( m_pending.empty() )
					break;
				m_ready.clear();
				m_ready.swap(m_pending);
				m_read = 0;
			}
			batch[count++] = std::move(m_ready[m_read++]);
		}
		if( count == 0 )
			return ;
		m_running = true;
	}

	auto started = m_started.load(std::memory_order_relaxed);
	auto started_bytes = m_started_bytes.load(std::memory_order_relaxed);

	for(size_t i=0; i<count and accepting(); ++i)
	{
		auto value = std::move(batch[i]);
		started_bytes += value->bytes().size();

		m_started_bytes.store(started_bytes, std::memory_order_relaxed);
		m_started.store(++started, std::memory_order_release);
		try {
			if( auto callback = handler(*value); callback.valid() )
			{
				asio::co_spawn(exec, std::move(callback),
				[self = shared_from_this(), value](const std::exception_ptr &error)
				{
					if( error )
						self->diagnostic(make_error_code(errc::callback_failed), value->source, value->id);
					self->finish_drain();
				});
				return ;
			}
		}
		catch (...) {
			diagnostic(make_error_code(errc::callback_failed), value->source, value->id);
		}
	}
	finish_drain();
}

void queue_state::finish_drain()
{
	std::function<void()> notify {};
	{
		std::lock_guard lock(group->mutex);
		m_running = false;

		notify = std::move(m_idle);
		if( accepting() and (m_read != m_ready.size() or not m_pending.empty()) )
			schedule();
	}
	if( notify )
		notify();
}

} //namespace riwo::msgbus::detail
