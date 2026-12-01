// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_BACKEND_UDP_H
#define RIWO_BUS_BACKEND_UDP_H

#include <riwo/bus/backend/interface.h>
#include <riwo/core/optional.h>

namespace riwo::bus::udp
{

struct config
{
	asio::ip::address_v4 multicast_group{0xefff4753U}; // 239.255.71.83
	std::uint16_t port = 57183;
	optional<asio::ip::address_v4> interface;
	bool multicast_loopback = true;
	unsigned multicast_hops = 1;

	std::size_t datagram_bytes = 1400;
	std::size_t max_payload_bytes = 4 * 1024 * 1024;
	std::size_t max_pending_publishes = 64;
	std::size_t max_reassemblies = 128;
	std::size_t max_reassembly_bytes = 32 * 1024 * 1024;
	std::chrono::milliseconds reassembly_timeout = std::chrono::seconds(5);

	std::size_t receive_datagrams_per_second = 50000;
	std::size_t receive_datagram_burst = 16384;
	std::size_t receive_bytes_per_second = 64 * 1024 * 1024;
	std::size_t receive_byte_burst = 16 * 1024 * 1024;
};

[[nodiscard]] RIWO_BUS_API std::unique_ptr<backend> make_backend(config options = {});

} //namespace riwo::bus::udp

#endif //RIWO_BUS_BACKEND_UDP_H
