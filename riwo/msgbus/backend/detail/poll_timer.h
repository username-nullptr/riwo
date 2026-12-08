// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_DETAIL_POLL_TIMER_H
#define RIWO_MSGBUS_BACKEND_DETAIL_POLL_TIMER_H

#include <riwo/msgbus/backend/interface.h>

namespace riwo::msgbus::detail
{

class RIWO_DECL_HIDDEN poll_timer
{
public:
	explicit poll_timer(const asio::any_io_executor &exec);
	[[nodiscard]] bool pending() const noexcept;

public:
	void wait(std::chrono::milliseconds delay, auto next)
	{
		m_timer.expires_after(delay);
		m_pending = true;

		m_timer.async_wait([this, next = std::move(next)](error_code error)
		{
			m_pending = false;
			const auto woken = std::exchange(m_woken, false);

			if( m_closed )
				std::exchange(m_closed,{})(error_code{});

			else if( not error or woken )
				next();
		});
	}

	void wake();
	void close(status_handler_t done);

private:
	asio::steady_timer m_timer;
	status_handler_t m_closed {};
	bool m_pending = false;
	bool m_woken = false;
};

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_BACKEND_DETAIL_POLL_TIMER_H
