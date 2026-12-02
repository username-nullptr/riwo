// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_UDP_WIRE_H
#define RIWO_MSGBUS_BACKEND_UDP_WIRE_H

#include <riwo/msgbus/backend/udp.h>
#include <riwo/core/optional.h>

namespace riwo::msgbus::udp::detail
{

constexpr size_t header_bytes = 40;
constexpr size_t max_datagram_bytes = 65507;

struct fragment
{
	message_id id {};

	std::string_view domain {};
	std::string_view topic {};

	std::string_view schema {};
	std::span<const std::byte> payload {};

	size_t total = 0;
	size_t index = 0;

	size_t stride = 0;
	size_t count = 0;
};

[[nodiscard]] RIWO_DECL_HIDDEN
size_t metadata_size(const address &address);

[[nodiscard]] RIWO_DECL_HIDDEN
std::vector<std::byte> make_header(const message &value, size_t stride, const asio::ip::address_v4 &group);

RIWO_DECL_HIDDEN
void write_fragment_index(std::span<std::byte> header, uint32_t index);

[[nodiscard]] RIWO_DECL_HIDDEN
bool belongs_to_another_group(std::span<const std::byte> bytes, const asio::ip::address_v4 &group);

[[nodiscard]] RIWO_DECL_HIDDEN
optional<fragment> parse(std::span<const std::byte> bytes, const config &options);

} //namespace riwo::msgbus::udp::detail


#endif //RIWO_MSGBUS_BACKEND_UDP_WIRE_H
