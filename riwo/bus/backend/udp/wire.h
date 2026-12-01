// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_BACKEND_UDP_WIRE_H
#define RIWO_BUS_BACKEND_UDP_WIRE_H

#include <riwo/bus/backend/udp.h>
#include <riwo/core/optional.h>

namespace riwo::bus::udp::detail
{

constexpr std::size_t header_bytes = 40;
constexpr std::size_t max_datagram_bytes = 65507;

struct fragment
{
	message_id id{};
	std::string_view domain;
	std::string_view topic;
	std::string_view schema;
	std::span<const std::byte> payload;
	std::size_t total = 0;
	std::size_t index = 0;
	std::size_t stride = 0;
	std::size_t count = 0;
};

std::size_t metadata_size(const address &address);
std::vector<std::byte> make_header(const message &value, std::size_t stride, asio::ip::address_v4 group);
void write_fragment_index(std::span<std::byte> header, std::uint32_t index);
bool belongs_to_another_group(std::span<const std::byte> bytes, asio::ip::address_v4 group);
optional<fragment> parse(std::span<const std::byte> bytes, const config &options);

} //namespace riwo::bus::udp::detail


#endif //RIWO_BUS_BACKEND_UDP_WIRE_H
