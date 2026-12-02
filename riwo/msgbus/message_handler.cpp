// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "message_handler.h"

namespace riwo::msgbus
{

message_handler::message_handler(decltype(nullptr)) noexcept
{

}

message_handler::operator bool() const noexcept
{
	return std::visit([](const auto &callback) {
		return static_cast<bool>(callback);
	}, m_handler);
}

awaitable<void> message_handler::operator()(const message &value) const
{
	if( auto callback = std::get_if<async_t>(&m_handler) )
		return (*callback)(value);

	std::get<sync_t>(m_handler)(value);
	return {};
}

} //namespace riwo::msgbus
