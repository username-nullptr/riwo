// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/message.h>

namespace riwo::msgbus
{

message::message(msgbus::address source, message_id identity, std::vector<std::byte> data) :
	address(std::move(source)), id(identity), m_size(data.size())
{
	if( not data.empty() )
	{
		auto owner = std::make_shared<const std::vector<std::byte>>(std::move(data));
		const auto *begin = owner->data();
		m_data = std::shared_ptr<const std::byte>(std::move(owner), begin);
	}
}

message::message(msgbus::address source, message_id identity, std::string data) :
	address(std::move(source)), id(identity), m_size(data.size())
{
	if( not data.empty() )
	{
		auto owner = std::make_shared<const std::string>(std::move(data));
		const auto *begin = std::as_bytes(std::span(*owner)).data();
		m_data = std::shared_ptr<const std::byte>(std::move(owner), begin);
	}
}

message::message(msgbus::address source, message_id identity, std::span<const std::byte> data) :
	address(std::move(source)), id(identity), m_size(data.size())
{
	if( not data.empty() )
	{
#if defined(__cpp_lib_smart_ptr_for_overwrite) && __cpp_lib_smart_ptr_for_overwrite >= 202002L
		auto owner = std::make_shared_for_overwrite<std::byte[]>(data.size());
		std::ranges::copy(data, owner.get());
		const auto *begin = owner.get();
#else //202002
		auto owner = std::make_shared<const std::vector<std::byte>>(data.begin(), data.end());
		const auto *begin = owner->data();
#endif //202002
		m_data = std::shared_ptr<const std::byte>(std::move(owner), begin);
	}
}

std::span<const std::byte> message::bytes() const noexcept
{
	return m_data ? std::span(m_data.get(), m_size) : std::span<const std::byte>{};
}

std::string_view message::text() const noexcept
{
	return m_data ?
		std::string_view(reinterpret_cast<const char *>(m_data.get()), m_size) :
		std::string_view {};
}

} //namespace riwo::msgbus
