// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_MESSAGE_HANDLER_H
#define RIWO_MSGBUS_DETAIL_MESSAGE_HANDLER_H

namespace riwo::msgbus
{

template <typename Handler>
message_handler::message_handler(Handler &&handler)
	requires is_handler_v<Handler>
{
	using return_t = std::invoke_result_t<std::decay_t<Handler>&, message>;
	if constexpr( is_awaitable_v<return_t> )
	{
		std::function<return_t(message&&)> callback(std::forward<Handler>(handler));
		if( callback )
		{
			m_handler.emplace<async_t>([callback = std::move(callback)](message value) -> awaitable<void>
			{
				// Keep the message alive for handlers that accept it by reference.
				(void)co_await callback(std::move(value));
			});
		}
	}
	else
		m_handler.emplace<sync_t>(std::forward<Handler>(handler));
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_MESSAGE_HANDLER_H
