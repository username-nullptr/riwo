// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_MESSAGE_HANDLER_H
#define RIWO_BUS_MESSAGE_HANDLER_H

#include <riwo/bus/message.h>

namespace riwo::bus
{

class RIWO_BUS_API message_handler
{
	using sync_t = std::function<void(message)>;
	using async_t = std::function<awaitable<void>(message)>;

public:
	message_handler() = default;
	message_handler(std::nullptr_t) noexcept {}

	template<typename Handler>
		requires (not std::same_as<std::remove_cvref_t<Handler>, message_handler>) and
			std::invocable<std::decay_t<Handler> &, message> and std::is_copy_constructible_v<std::decay_t<Handler>>
	message_handler(Handler &&handler)
	{
		using return_t = std::invoke_result_t<std::decay_t<Handler> &, message>;
		if constexpr( is_awaitable_v<return_t> )
		{
			std::function<return_t(message &&)> callback(std::forward<Handler>(handler));
			if( callback )
				m_handler.emplace<async_t>([callback = std::move(callback)](message value) -> awaitable<void> {
					// Keep the message alive for handlers that accept it by reference.
					(void)co_await callback(std::move(value));
				});
		}
		else
			m_handler.emplace<sync_t>(std::forward<Handler>(handler));
	}

	explicit operator bool() const noexcept
	{
		return std::visit([](const auto &callback) { return static_cast<bool>(callback); }, m_handler);
	}

	[[nodiscard]] awaitable<void> operator()(const message &value) const
	{
		if( auto callback = std::get_if<async_t>(&m_handler) )
			return (*callback)(value);
		std::get<sync_t>(m_handler)(value);
		return {};
	}

private:
	std::variant<sync_t, async_t> m_handler {};
};

} //namespace riwo::bus
#include <riwo/bus/detail/message_handler.h>


#endif //RIWO_BUS_MESSAGE_HANDLER_H
