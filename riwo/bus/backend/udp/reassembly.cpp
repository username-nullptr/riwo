// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "reassembly.h"

namespace riwo::bus::udp::detail
{

using clock = std::chrono::steady_clock;

reassembly_table::reassembly_table(const config &options) :
	m_max_entries(options.max_reassemblies), m_max_bytes(options.max_reassembly_bytes),
	m_timeout(options.reassembly_timeout)
{
}

std::size_t reassembly_table::assembly::size() const noexcept
{
	return data.size() + seen.size();
}

bool reassembly_table::assembly::expired(clock::time_point now, std::chrono::milliseconds timeout) const
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(now - created) >= timeout;
}

sys_expected<std::optional<message>> reassembly_table::accept(const asio::ip::udp::endpoint &sender,
	address address, const fragment &part, clock::time_point now)
{
	if( part.count == 1 )
	{
		message value{std::move(address), part.id, part.payload};
		return std::optional<message>{std::move(value)};
	}

	const auto identity = std::make_pair(sender, part.id);
	auto found = m_entries.find(identity);
	if( found != m_entries.end() and found->second.expired(now, m_timeout) )
	{
		m_bytes -= found->second.size();
		m_entries.erase(found);
		found = m_entries.end();
	}
	if( found == m_entries.end() )
	{
		const auto budget = m_max_bytes - m_bytes;
		if( m_entries.size() >= m_max_entries or part.total > budget or part.count > budget - part.total )
			return sys_unexpected(make_error_code(errc::reassembly_limit));
		found = m_entries.emplace(identity, assembly{
			address, std::string(part.schema), part.stride, now, std::vector<std::byte>(part.total),
			std::vector<unsigned char>(part.count), part.count}).first;
		m_bytes += found->second.size();
	}

	auto &joined = found->second;
	if( joined.address != address or joined.schema != part.schema or
		joined.stride != part.stride or joined.data.size() != part.total )
		return sys_unexpected(make_error_code(errc::invalid_message));
	if( std::exchange(joined.seen[part.index], 1) )
		return std::optional<message>{};

	std::ranges::copy(part.payload, joined.data.data() + part.index * part.stride);
	if( --joined.remaining != 0 )
		return std::optional<message>{};

	m_bytes -= joined.size();
	message value{std::move(joined.address), part.id, std::move(joined.data)};
	m_entries.erase(found);
	return std::optional<message>{std::move(value)};
}

void reassembly_table::expire(clock::time_point now)
{
	std::erase_if(m_entries, [this, now](const auto &entry) {
		if( not entry.second.expired(now, m_timeout) )
			return false;
		m_bytes -= entry.second.size();
		return true;
	});
}

bool reassembly_table::empty() const noexcept
{
	return m_entries.empty();
}

void reassembly_table::clear()
{
	m_entries.clear();
	m_bytes = 0;
}

} //namespace riwo::bus::udp::detail
