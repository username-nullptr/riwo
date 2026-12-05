// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_CALLBACK_HANDLER_H
#define RIWO_MSGBUS_DETAIL_CALLBACK_HANDLER_H

namespace riwo::msgbus
{

template <typename...Args>
callback_handler<Args...>::callback_handler(std::nullptr_t) noexcept
{

}

template <typename...Args>
template <typename Handler>
callback_handler<Args...>::callback_handler(Handler &&handler)
	requires is_handler_v<Handler>
{
	using return_t = std::invoke_result_t<std::decay_t<Handler>&, Args...>;
	if constexpr( is_awaitable_v<return_t> )
	{
		std::function<return_t(Args&&...)> callback(std::forward<Handler>(handler));
		if( callback )
		{
			m_handler.template emplace<async_t>(
			[callback = std::move(callback)](Args... args) -> awaitable<void>
			{
				// Keep the arguments alive for handlers that accept them by reference.
				(void)co_await callback(std::move(args)...);
			});
		}
	}
	else
		m_handler.template emplace<sync_t>(std::forward<Handler>(handler));
}

template <typename...Args>
callback_handler<Args...>::operator bool() const noexcept
{
	return std::visit([](const auto &callback) {
		return static_cast<bool>(callback);
	}, m_handler);
}

template <typename...Args>
awaitable<void> callback_handler<Args...>::operator()(const Args &...args) const
{
	if( auto callback = std::get_if<async_t>(&m_handler) )
		return (*callback)(args...);

	std::get<sync_t>(m_handler)(args...);
	return {};
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_CALLBACK_HANDLER_H
