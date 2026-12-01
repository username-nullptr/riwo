// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_QUEUE_H
#define RIWO_BUS_DETAIL_QUEUE_H

#include <riwo/bus/backend/interface.h>
#include <riwo/bus/message_handler.h>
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

class RIWO_DECL_HIDDEN queue_state : public std::enable_shared_from_this<queue_state>
{
public:
	using items = std::list<std::shared_ptr<const message>>;
	using ptr_t = std::shared_ptr<queue_state>;

	queue_state(std::shared_ptr<queue_group> owner, asio::any_io_executor callback_executor,
		subscribe_options options, message_handler callback, backend_diagnostic report);

	void enqueue(const std::shared_ptr<const message> &value);
	void stop();
	void on_idle(std::function<void()> callback);

	// These operations are guarded by the common queue-group lock.
	[[nodiscard]] bool accepting() const noexcept;
	[[nodiscard]] bool has_space(std::size_t size) const noexcept;
	void schedule();
	void commit(items &prepared, std::size_t size);

	const std::shared_ptr<queue_group> group;
	const asio::any_io_executor executor;
	const subscribe_options limits;
	const message_handler handler;
	const backend_diagnostic diagnostic;
	std::atomic_size_t dropped{0};

private:
	void drain();
	void finish_callback(const message &value, const std::exception_ptr &error);

	items m_pending;
	std::size_t m_bytes = 0;
	bool m_scheduled = false;
	bool m_running = false;
	bool m_stopped = false;
	std::function<void()> m_idle;
};

using queue_state_ptr = queue_state::ptr_t;

} //namespace riwo::bus::detail


#endif //RIWO_BUS_DETAIL_QUEUE_H
