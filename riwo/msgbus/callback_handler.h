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

template <typename...Args>
class RIWO_MSGBUS_TAPI callback_handler
{
	using sync_t = std::function<void(Args...)>;
	using async_t = std::function<awaitable<void>(Args...)>;

public:
	template <typename Handler>
	static constexpr bool is_handler_v =
		not std::same_as<std::remove_cvref_t<Handler>, callback_handler> and
		concepts::callback_for<Handler, Args...>;

public:
	callback_handler() = default;
	callback_handler(std::nullptr_t) noexcept;

	template <typename Handler>
	callback_handler(Handler &&handler)
		requires is_handler_v<Handler>;

	[[nodiscard]] explicit operator bool() const noexcept;
	[[nodiscard]] awaitable<void> operator()(const Args&...args) const;

private:
	std::variant<sync_t, async_t> m_handler {};
};

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/callback_handler.h>


#endif //RIWO_MSGBUS_CALLBACK_HANDLER_H
