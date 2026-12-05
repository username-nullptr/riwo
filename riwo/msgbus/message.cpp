// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/message.h>

namespace riwo::msgbus
{

message::message(address sour, message_id identity, std::vector<std::byte> data) :
	message(std::move(sour), identity, msgbus::payload(std::move(data)))
{

}

message::message(address sour, message_id identity, std::string data) :
	message(std::move(sour), identity, msgbus::payload(std::move(data)))
{

}

message::message(address sour, message_id identity, std::span<const std::byte> data) :
	message(std::move(sour), identity, msgbus::payload(data))
{

}

message::message(address sour, message_id identity, msgbus::payload data) :
	source(std::move(sour)), id(identity), m_payload(std::move(data))
{

}

std::span<const std::byte> message::bytes() const noexcept
{
	return m_payload.bytes();
}

std::string_view message::text() const noexcept
{
	return m_payload.text();
}

const payload &message::payload() const noexcept
{
	return m_payload;
}

} //namespace riwo::msgbus
