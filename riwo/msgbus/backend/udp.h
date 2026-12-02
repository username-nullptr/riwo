// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_UDP_H
#define RIWO_MSGBUS_BACKEND_UDP_H

#include <riwo/msgbus/backend/interface.h>

namespace riwo::msgbus::udp
{

struct config
{
	asio::ip::address_v4 multicast_group {
		asio::ip::make_address_v4("239.255.71.83")
	};
	uint16_t port = 57183;

	optional<asio::ip::address_v4> interface {};
	bool multicast_loopback = true;

	size_t multicast_hops = 1;
	size_t datagram_bytes = 1400;

	size_t max_payload_bytes = 4 * 1024 * 1024;
	size_t max_pending_publishes = 64;

	size_t max_reassemblies = 128;
	size_t max_reassembly_bytes = 32 * 1024 * 1024;

	std::chrono::milliseconds reassembly_timeout {
		std::chrono::seconds(5)
	};
	size_t receive_datagrams_per_second = 50000;
	size_t receive_datagram_burst = 16384;

	size_t receive_bytes_per_second = 64 * 1024 * 1024;
	size_t receive_byte_burst = 16 * 1024 * 1024;
};

[[nodiscard]] RIWO_MSGBUS_API backend_ptr make_backend(config options = {});

} //namespace riwo::msgbus::udp


#endif //RIWO_MSGBUS_BACKEND_UDP_H
