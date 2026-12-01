// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_BACKEND_UDP_REASSEMBLY_H
#define RIWO_BUS_BACKEND_UDP_REASSEMBLY_H

#include "wire.h"
#include <riwo/core/optional.h>
#include <map>

namespace riwo::bus::udp::detail
{

class reassembly_table
{
public:
	explicit reassembly_table(const config &options);

	sys_expected<optional<message>> accept(const asio::ip::udp::endpoint &sender, address address,
		const fragment &part, std::chrono::steady_clock::time_point now);
	void expire(std::chrono::steady_clock::time_point now);
	[[nodiscard]] bool empty() const noexcept;
	void clear();

private:
	struct assembly
	{
		[[nodiscard]] std::size_t size() const noexcept;
		[[nodiscard]] bool expired(std::chrono::steady_clock::time_point now, std::chrono::milliseconds timeout) const;

		bus::address address;
		std::string schema;
		std::size_t stride;
		std::chrono::steady_clock::time_point created;
		std::vector<std::byte> data;
		std::vector<unsigned char> seen;
		std::size_t remaining;
	};

	using key = std::pair<asio::ip::udp::endpoint, message_id>;
	std::map<key, assembly> m_entries;
	std::size_t m_bytes = 0;
	const std::size_t m_max_entries;
	const std::size_t m_max_bytes;
	const std::chrono::milliseconds m_timeout;
};

} //namespace riwo::bus::udp::detail


#endif //RIWO_BUS_BACKEND_UDP_REASSEMBLY_H
