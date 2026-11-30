// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_QUEUE_H
#define RIWO_BUS_DETAIL_QUEUE_H

#include <riwo/bus/backend/interface.h>
#include <riwo/bus/detail/subscription_handler.h>
#include <atomic>
#include <list>
#include <mutex>

namespace riwo::bus::detail
{

struct queue_group
{
	std::mutex mutex;
	std::atomic_bool stopping{false};
};

struct queue_state : std::enable_shared_from_this<queue_state>
{
	using items = std::list<std::shared_ptr<const message>>;

	queue_state(std::shared_ptr<queue_group>, asio::any_io_executor, subscribe_options, subscription_handler,
		backend_diagnostic);

	void enqueue(const std::shared_ptr<const message> &);
	void stop();
	void on_idle(std::function<void()>);

	// These operations are guarded by the common queue-group lock.
	[[nodiscard]] bool accepting() const noexcept;
	[[nodiscard]] bool has_space(std::size_t size) const noexcept;
	void schedule();
	void commit(items &, std::size_t);

	const std::shared_ptr<queue_group> group;
	const asio::any_io_executor executor;
	const subscribe_options limits;
	const subscription_handler handler;
	const backend_diagnostic diagnostic;
	std::atomic_size_t dropped{0};

private:
	void drain();
	void finish_callback(const message &, const std::exception_ptr &);

	items pending;
	std::size_t bytes = 0;
	bool scheduled = false;
	bool running = false;
	bool stopped = false;
	std::function<void()> idle;
};

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_QUEUE_H
