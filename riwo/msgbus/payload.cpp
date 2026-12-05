// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "payload.h"

namespace riwo::msgbus
{

payload::payload(std::vector<std::byte> data) :
	m_size(data.size())
{
	if( data.empty() )
		return ;

	auto owner = std::make_shared<const std::vector<std::byte>>(std::move(data));
	const auto *begin = owner->data();
	m_data = std::shared_ptr<const std::byte>(std::move(owner), begin);
}

payload::payload(std::string data) :
	m_size(data.size())
{
	if( data.empty() )
		return ;

	auto owner = std::make_shared<const std::string>(std::move(data));
	const auto *begin = std::as_bytes(std::span(*owner)).data();
	m_data = std::shared_ptr<const std::byte>(std::move(owner), begin);
}

payload::payload(std::span<const std::byte> data) : m_size(data.size())
{
	if( data.empty() )
		return ;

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

std::span<const std::byte> payload::bytes() const noexcept
{
	return m_data ? std::span(m_data.get(), m_size) : std::span<const std::byte>{};
}

std::string_view payload::text() const noexcept
{
	return m_data ?
		std::string_view(reinterpret_cast<const char *>(m_data.get()), m_size) :
		std::string_view {};
}

[[nodiscard]] size_t payload::size() const noexcept
{
	return bytes().size();
}

[[nodiscard]] bool payload::empty() const noexcept
{
	return size() == 0;
}

bool payload::operator==(const payload &other) const noexcept
{
	return m_data == other.m_data or std::ranges::equal(bytes(), other.bytes());
}

} //namespace riwo::msgbus
