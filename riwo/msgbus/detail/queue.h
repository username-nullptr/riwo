// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_QUEUE_H
#define RIWO_MSGBUS_DETAIL_QUEUE_H

#include <riwo/msgbus/backend/interface.h>
#include <riwo/msgbus/callback_handler.h>
#include <list>

namespace riwo::msgbus::detail
{

struct queue_group
{
	std::mutex mutex;
	std::atomic_bool stopping {false};
};
using queue_group_ptr = std::shared_ptr<queue_group>;

class RIWO_DECL_HIDDEN queue_state : public std::enable_shared_from_this<queue_state>
{
public:
	using message_handler_t = callback_handler<message>;
	using items_t = std::list<std::shared_ptr<const message>>;
	using ptr_t = std::shared_ptr<queue_state>;

	queue_state(queue_group_ptr owner, asio::any_io_executor callback_exec,
		subscribe_options options, message_handler_t callback, backend_diagnostic_t report
	);

public:
	void on_idle(std::function<void()> callback);
	void enqueue(const std::shared_ptr<const message> &value);
	void stop();

	// These operations are guarded by the common queue-group lock.
	[[nodiscard]] bool accepting() const noexcept;
	[[nodiscard]] bool has_space(size_t size) const noexcept;

	void schedule();
	void commit_one(items_t &prepared, size_t size) noexcept;

public:
	const asio::any_io_executor exec {};
	const queue_group_ptr group {};

	const subscribe_options limits {};
	const message_handler_t handler {};

	const backend_diagnostic_t diagnostic {};
	std::atomic_size_t dropped {0};

private:
	void drain();
	void finish_callback(const message &value, const std::exception_ptr &error);

	items_t m_pending {};
	size_t m_bytes = 0;

	bool m_scheduled = false;
	bool m_running = false;
	bool m_stopped = false;

	std::function<void()> m_idle {};
};

using queue_state_ptr = queue_state::ptr_t;

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_DETAIL_QUEUE_H
