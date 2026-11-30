// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "queue.h"

namespace riwo::bus::detail
{

queue_state::queue_state(std::shared_ptr<queue_group> owner, asio::any_io_executor callback_executor,
	subscribe_options options, subscription_handler callback, backend_diagnostic report) :
	group(std::move(owner)), executor(std::move(callback_executor)), limits(std::move(options)),
	handler(std::move(callback)), diagnostic(std::move(report))
{
}

bool queue_state::accepting() const noexcept
{
	return not stopped and not group->stopping.load();
}

bool queue_state::has_space(std::size_t size) const noexcept
{
	return pending.size() < limits.queue_messages and size <= limits.queue_bytes - bytes;
}

void queue_state::schedule()
{
	if( not scheduled and not running )
	{
		asio::post(executor, [weak = weak_from_this()] {
			if( auto self = weak.lock() )
				self->drain();
		});
		scheduled = true;
	}
}

void queue_state::commit(items &prepared, std::size_t size)
{
	pending.splice(pending.end(), prepared);
	bytes += size;
}

void queue_state::enqueue(const std::shared_ptr<const message> &value)
{
	const auto size = value->bytes().size();
	{
		std::lock_guard lock(group->mutex);
		if( not accepting() )
			return;
		if( has_space(size) )
		{
			items prepared{value};
			schedule();
			commit(prepared, size);
			return;
		}
		++dropped;
	}
	diagnostic(make_error_code(errc::queue_full), value->address, value->id);
}

void queue_state::stop()
{
	std::lock_guard lock(group->mutex);
	stopped = true;
	pending.clear();
	bytes = 0;
}

void queue_state::on_idle(std::function<void()> callback)
{
	{
		std::lock_guard lock(group->mutex);
		if( running )
		{
			idle = std::move(callback);
			return;
		}
	}
	callback();
}

void queue_state::drain()
{
	std::shared_ptr<const message> value;
	{
		std::lock_guard lock(group->mutex);
		scheduled = false;
		if( not accepting() or pending.empty() )
			return;
		running = true;
		value = std::move(pending.front());
		pending.pop_front();
		bytes -= value->bytes().size();
	}

	std::exception_ptr error;
	try {
		if( auto callback = handler(*value); callback.valid() )
		{
			asio::co_spawn(executor, std::move(callback),
				[self = shared_from_this(), value](std::exception_ptr callback_error) {
					self->finish_callback(*value, callback_error);
				});
			return;
		}
	} catch (...) {
		error = std::current_exception();
	}
	finish_callback(*value, error);
}

void queue_state::finish_callback(const message &value, const std::exception_ptr &error)
{
	if( error )
		diagnostic(make_error_code(errc::callback_failed), value.address, value.id);
	std::function<void()> notify;
	{
		std::lock_guard lock(group->mutex);
		running = false;
		notify = std::move(idle);
		if( accepting() and not pending.empty() )
			schedule();
	}
	if( notify )
		notify();
}

} //namespace riwo::bus::detail
