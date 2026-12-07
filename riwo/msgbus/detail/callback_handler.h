// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_CALLBACK_HANDLER_H
#define RIWO_MSGBUS_DETAIL_CALLBACK_HANDLER_H

namespace riwo::msgbus { namespace detail
{

[[nodiscard]] constexpr
bool has_callback_target(const auto&) noexcept {
	return true;
}

template <typename Signature>
[[nodiscard]] RIWO_MSGBUS_TAPI
bool has_callback_target(const std::function<Signature> &handler) noexcept {
	return static_cast<bool>(handler);
}

template <typename Result, typename...Args>
[[nodiscard]] RIWO_MSGBUS_TAPI
awaitable<Result> invoke_sync_callback(const auto &callback, Args...args) {
	// Signature value parameters belong to the coroutine frame.
	co_return callback(std::forward<Args>(args)...);
}

} //namespace detail

template <typename Result, typename...Args>
template <typename Handler>
callback_handler<Result(Args...)>::callback_handler(Handler &&handler)
	requires is_handler_v<Handler>
{
	using return_t = std::invoke_result_t<std::decay_t<Handler>&, Args...>;
	if constexpr( is_awaitable_v<return_t> )
	{
		if( not detail::has_callback_target(handler) )
			return ;

		std::function<return_t(Args&&...)> callback(std::forward<Handler>(handler));
		if( not callback )
			return ;

		m_handler.template emplace<async_t>(
		[callback = std::move(callback)](Args...args) -> awaitable<Result>
		{
			// Keep the arguments alive for handlers that accept them by reference.
			if constexpr( std::is_void_v<Result> )
				(void)co_await callback(std::forward<Args>(args)...);
			else
				co_return co_await callback(std::forward<Args>(args)...);
		});
	}
	else
		m_handler.template emplace<sync_t>(std::forward<Handler>(handler));
}

template <typename Result, typename...Args>
awaitable<Result> callback_handler<Result(Args...)>::operator()(call_arg_t<Args>...args) const
{
	if( auto callback = std::get_if<async_t>(&m_handler) )
		return (*callback)(std::forward<call_arg_t<Args>>(args)...);

	const auto &callback = std::get<sync_t>(m_handler);
	if constexpr( std::is_void_v<Result> )
	{
		callback(args...);
		return {};
	}
	else
	{
		return detail::invoke_sync_callback<Result,Args...>(
			callback, std::forward<call_arg_t<Args>>(args)...
		);
	}
}

template <typename Result, typename...Args>
callback_handler<Result(Args...)>::operator bool() const noexcept
{
	return std::visit([](const auto &callback) {
		return static_cast<bool>(callback);
	}, m_handler);
}

template <typename Result, typename...Args>
callback_type callback_handler<Result(Args...)>::type() const noexcept
{
	return std::holds_alternative<async_t>(m_handler) ?
		callback_type::async : callback_type::sync;
}

template <typename...Args>
callback_handler<Args...>::callback_handler(std::nullptr_t handler) noexcept :
	base_t(handler)
{

}

template <typename...Args>
template <typename Handler>
callback_handler<Args...>::callback_handler(Handler &&handler)
	requires is_handler_v<Handler>:
	base_t(std::forward<Handler>(handler))
{

}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_CALLBACK_HANDLER_H
