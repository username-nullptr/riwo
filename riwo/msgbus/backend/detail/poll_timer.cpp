// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "poll_timer.h"

namespace riwo::msgbus::detail
{

poll_timer::poll_timer(const asio::any_io_executor &exec) :
	m_timer(exec)
{

}

bool poll_timer::pending() const noexcept
{
	return m_pending;
}

void poll_timer::wait(std::chrono::milliseconds delay, auto next)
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

void poll_timer::wake()
{
	if( m_pending )
	{
		m_woken = true;
		m_timer.cancel();
	}
}

void poll_timer::close(status_handler_t done)
{
	if( not m_pending )
	{
		std::move(done)(error_code{});
		return ;
	}
	m_closed = std::move(done);
	m_timer.cancel();
}

} //namespace riwo::msgbus::detail
