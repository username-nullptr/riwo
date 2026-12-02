// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "request.h"

namespace riwo::msgbus::detail
{

void operation::cancel()
{
	cancelled = true;
	if( auto waiting = std::exchange(cancel_wait, {}) )
		waiting();
	else
		signal.emit(asio::cancellation_type::terminal);
}

void connect_cancel(const operation_ptr &op, const strand_t &serial, asio::cancellation_slot slot)
{
	if( not slot.is_connected() )
		return ;

	slot.assign([weak = std::weak_ptr(op), serial](asio::cancellation_type type)
	{
		if( type == asio::cancellation_type::none )
			return ;

		if( auto current = weak.lock();
			current and not current->cancelled.exchange(true) )
		{
			asio::post(serial, [current]{
				current->cancel();
			});
		}
	});
}

} //namespace riwo::msgbus::detail
