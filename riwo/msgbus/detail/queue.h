// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_QUEUE_H
#define RIWO_MSGBUS_DETAIL_QUEUE_H

#include <riwo/msgbus/backend/interface.h>
#include <riwo/msgbus/callback_handler.h>
#include <vector>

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
	using ptr_t = std::shared_ptr<queue_state>;

	queue_state(queue_group_ptr owner, asio::any_io_executor callback_exec,
		subscribe_options options, message_handler_t callback, backend_diagnostic_t report
	);

public:
	void on_idle(std::function<void()> callback);
	void enqueue(const std::shared_ptr<const message> &value);
	void stop();

	[[nodiscard]] bool accepting() const noexcept;

	// Admission and commit are guarded by the common queue-group lock.
	[[nodiscard]] bool has_space(size_t size) const noexcept;

	void prepare_enqueue();
	void commit_one(const std::shared_ptr<const message> &value, size_t size) noexcept;

public:
	const asio::any_io_executor exec {};
	const queue_group_ptr group {};

	const subscribe_options limits {};
	const message_handler_t handler {};

	const backend_diagnostic_t diagnostic {};
	std::atomic_size_t dropped {0};

private:
	void schedule();
	void drain();
	void finish_drain();

	std::vector<std::shared_ptr<const message>> m_pending {};
	std::vector<std::shared_ptr<const message>> m_ready {};
	size_t m_read = 0;

	// A batch can be in a drain's local storage. Charge its messages until
	// their individual callbacks start, just like messages in the buffers.
	size_t m_enqueued = 0;
	size_t m_enqueued_bytes = 0;

	std::atomic_size_t m_started {0};
	std::atomic_size_t m_started_bytes {0};

	bool m_scheduled = false;
	bool m_running = false;
	std::atomic_bool m_stopped {false};

	std::function<void()> m_idle {};
};

using queue_state_ptr = queue_state::ptr_t;

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_DETAIL_QUEUE_H
