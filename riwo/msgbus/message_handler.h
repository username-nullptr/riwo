// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_MESSAGE_HANDLER_H
#define RIWO_MSGBUS_MESSAGE_HANDLER_H

#include <riwo/msgbus/message.h>

namespace riwo::msgbus
{

class RIWO_MSGBUS_API message_handler
{
	using sync_t = std::function<void(message)>;
	using async_t = std::function<awaitable<void>(message)>;

public:
	template <typename Handler>
	static constexpr bool is_handler_v =
		not std::same_as<std::remove_cvref_t<Handler>, message_handler> and
		std::invocable<std::decay_t<Handler>&, message> and
		std::is_copy_constructible_v<std::decay_t<Handler>>;

public:
	message_handler() = default;
	message_handler(decltype(nullptr)) noexcept;

	template <typename Handler>
	message_handler(Handler &&handler)
		requires is_handler_v<Handler>;

	[[nodiscard]] explicit operator bool() const noexcept;
	[[nodiscard]] awaitable<void> operator()(const message &value) const;

private:
	std::variant<sync_t, async_t> m_handler {};
};

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/message_handler.h>


#endif //RIWO_MSGBUS_MESSAGE_HANDLER_H
