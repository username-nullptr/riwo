// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_UDP_REASSEMBLY_H
#define RIWO_MSGBUS_BACKEND_UDP_REASSEMBLY_H

#include "wire.h"
#include <map>

namespace riwo::msgbus::udp::detail
{

class RIWO_DECL_HIDDEN reassembly_table
{
public:
	explicit reassembly_table(const config &options);
	~reassembly_table() = default;

public:
	[[nodiscard]] sys_expected<optional<message>> accept (
		const asio::ip::udp::endpoint &sender, address address,
		const fragment &part, std::chrono::steady_clock::time_point now
	);
	void expire(std::chrono::steady_clock::time_point now);
	void clear();

	[[nodiscard]] bool empty() const noexcept;

private:
	struct assembly
	{
		msgbus::address address {};

		std::string schema {};
		size_t stride = 0;

		std::chrono::steady_clock::time_point created {};
		std::chrono::steady_clock::time_point last_progress {};
		std::vector<std::byte> data {};

		std::vector<unsigned char> seen {};
		size_t remaining = 0;

		[[nodiscard]] size_t size() const noexcept;

		[[nodiscard]] bool expired (
			std::chrono::steady_clock::time_point now, std::chrono::milliseconds timeout
		) const;
	};

	using key_t = std::pair<asio::ip::udp::endpoint, message_id>;

	void reclaim(std::chrono::steady_clock::time_point now, std::chrono::milliseconds idle_limit);

private:
	std::map<key_t, assembly> m_entries {};
	size_t m_bytes = 0;

	std::chrono::steady_clock::time_point m_next_pressure_scan =
		std::chrono::steady_clock::time_point::min();

	const size_t m_max_entries = 0;
	const size_t m_max_bytes = 0;

	const std::chrono::milliseconds m_timeout {};
};

} //namespace riwo::msgbus::udp::detail


#endif //RIWO_MSGBUS_BACKEND_UDP_REASSEMBLY_H
