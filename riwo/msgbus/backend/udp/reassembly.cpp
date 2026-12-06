// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "reassembly.h"

namespace riwo::msgbus::udp::detail
{

using namespace std::chrono_literals;

using clock_t = std::chrono::steady_clock;

namespace
{

constexpr auto pressure_idle_limit_v = 100ms;
constexpr auto pressure_scan_interval_v = 10ms;

} //namespace

reassembly_table::reassembly_table(const config &options) :
	m_max_entries(options.max_reassemblies),
	m_max_bytes(options.max_reassembly_bytes),
	m_timeout(options.reassembly_timeout)
{

}

sys_expected<optional<message>> reassembly_table::accept
(const asio::ip::udp::endpoint &sender, address address, const fragment &part, clock_t::time_point now)
{
	if( part.count == 1 )
	{
		message value{std::move(address), part.id, part.payload};
		return optional{std::move(value)};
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
		if( part.total > m_max_bytes or part.count > m_max_bytes - part.total )
			return sys_unexpected(make_error_code(errc::reassembly_limit));

		const auto required = part.total + part.count;
		const auto has_space = [&] {
			return m_entries.size() < m_max_entries and required <= m_max_bytes - m_bytes;
		};
		if( not has_space() )
		{
			if( now >= m_next_pressure_scan )
			{
				// Reclaim stalled work only under pressure. Throttle scans when
				// the table is full of assemblies that are still making progress.
				reclaim(now, (std::min)(m_timeout, pressure_idle_limit_v));
				m_next_pressure_scan = now + (std::min)(m_timeout, pressure_scan_interval_v);
			}
			if( not has_space() )
				return sys_unexpected(make_error_code(errc::reassembly_limit));
		}
		found = m_entries.emplace(identity, assembly {
			.address = address,
			.schema = std::string(part.schema),
			.stride = part.stride,
			.created = now,
			.last_progress = now,
			.data = std::vector<std::byte>(part.total),
			.seen = std::vector<unsigned char>(part.count),
			.remaining = part.count
		})
		.first;

		m_bytes += found->second.size();
	}
	auto &joined = found->second;

	if( joined.address != address or joined.schema != part.schema or
		joined.stride != part.stride or joined.data.size() != part.total )
		return sys_unexpected(make_error_code(errc::invalid_message));

	if( std::exchange(joined.seen[part.index], 1) )
		return optional<message>{};

	joined.last_progress = now;
	std::ranges::copy(part.payload, joined.data.data() + part.index * part.stride);

	if( --joined.remaining != 0 )
		return optional<message>{};

	m_bytes -= joined.size();
	message value {
		std::move(joined.address), part.id, std::move(joined.data)
	};
	m_entries.erase(found);
	return optional{std::move(value)};
}

void reassembly_table::expire(clock_t::time_point now)
{
	reclaim(now, m_timeout);
}

void reassembly_table::reclaim(clock_t::time_point now, std::chrono::milliseconds idle_limit)
{
	std::erase_if(m_entries, [this, now, idle_limit](const auto &entry)
	{
		const auto idle = std::chrono::duration_cast
			<std::chrono::milliseconds>(now - entry.second.last_progress);

		if( not entry.second.expired(now, m_timeout) and idle < idle_limit )
			return false;

		m_bytes -= entry.second.size();
		return true;
	});
}

void reassembly_table::clear()
{
	m_entries.clear();
	m_bytes = 0;
	m_next_pressure_scan = clock_t::time_point::min();
}

bool reassembly_table::empty() const noexcept
{
	return m_entries.empty();
}

size_t reassembly_table::assembly::size() const noexcept
{
	return data.size() + seen.size();
}

bool reassembly_table::assembly::expired
(clock_t::time_point now, std::chrono::milliseconds timeout) const
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(now - created) >= timeout;
}

} //namespace riwo::msgbus::udp::detail
