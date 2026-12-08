// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_CALLBACK_HANDLER_H
#define RIWO_MSGBUS_CALLBACK_HANDLER_H

#include <riwo/msgbus/global.h>

namespace riwo::msgbus { namespace concepts
{

template <typename Handler, typename... Args>
concept callback_for =
	std::invocable<std::decay_t<Handler>&, Args...> and
	std::is_copy_constructible_v<std::decay_t<Handler>>;

} //namespace concepts

enum class callback_type {
	sync, async
};

template <typename...Args>
class callback_handler;

// A signature with a result returns an awaitable for either kind of callback.
// A void signature invokes synchronous callbacks inline and returns an empty awaitable.
// Keep the handler alive until its awaitable completes.
template <typename Result, typename...Args>
class RIWO_MSGBUS_TAPI callback_handler<Result(Args...)>
{
public:
	using sync_t = std::function<Result(Args...)>;
	using async_t = std::function<awaitable<Result>(Args...)>;

	template <typename Arg>
	using call_arg_t = std::conditional_t <
		std::is_void_v<Result>, const Arg&, Arg
	>;

	template <typename Handler>
	static constexpr bool is_handler_v = []
	{
		if constexpr( std::same_as<std::remove_cvref_t<Handler>, callback_handler> )
			return false;
		// Some compilers are unable to handle logical short-circuiting during
		// the compilation process correctly.
		else
		{
			if constexpr( not concepts::callback_for<Handler, Args...> )
				return false;

			else if constexpr( std::is_void_v<Result> )
				return true;
			else
			{
				using return_t = std::invoke_result_t<std::decay_t<Handler>&, Args...>;
				if constexpr( is_awaitable_v<return_t> )
					return std::is_convertible_v<awaitable_ret_t<return_t>, Result>;
				else
					return std::is_convertible_v<return_t, Result>;
			}
		}
	}();

public:
	callback_handler() = default;
	callback_handler(std::nullptr_t) noexcept {}

	template <typename Handler>
	callback_handler(Handler &&handler)
		requires is_handler_v<Handler>;

	[[nodiscard]] awaitable<Result> operator()(call_arg_t<Args>...args) const;
	[[nodiscard]] explicit operator bool() const noexcept;

	[[nodiscard]] callback_type type() const noexcept;

private:
	std::variant<sync_t, async_t> m_handler {};
};

template <typename...Args>
class RIWO_MSGBUS_TAPI callback_handler : public callback_handler<void(Args...)>
{
	using base_t = callback_handler<void(Args...)>;

public:
	template <typename Handler>
	static constexpr bool is_handler_v = []
	{
		// Some compilers are unable to handle logical short-circuiting during
		// the compilation process correctly.
		if constexpr( std::same_as<std::remove_cvref_t<Handler>, callback_handler> )
			return false;
		else
			return base_t::template is_handler_v<Handler>;
	}();

	callback_handler() = default;
	callback_handler(std::nullptr_t handler) noexcept;

	template <typename Handler>
	callback_handler(Handler &&handler)
		requires is_handler_v<Handler>;
};

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/callback_handler.h>


#endif //RIWO_MSGBUS_CALLBACK_HANDLER_H
