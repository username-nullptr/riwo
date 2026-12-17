// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "memory_store.h"

namespace riwo::msgbus::topic_state::detail
{

memory_store::memory_store() = default;
memory_store::~memory_store() = default;

bool memory_store::has_record() const noexcept
{
	return m_record.has_value();
}

auto memory_store::load() -> sys_expected<optional<record_t>>
{
	return m_record;
}

sys_expected<void> memory_store::replace(std::span<const std::byte> record)
{
	replace_owned(record_t(record.begin(), record.end()));
	return {};
}

void memory_store::replace_owned(record_t record) noexcept
{
	m_record.emplace(std::move(record));
}

} //namespace riwo::msgbus::topic_state::detail
