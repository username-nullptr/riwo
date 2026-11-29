// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "wire.h"

#include "../../detail/address.h"

#include <riwo/core/serialization/endian.h>

#include <cstring>

namespace riwo::bus::udp::detail
{

namespace
{

// Network byte order: magic/version, ID, payload bytes, fragment index,
// multicast group, stride, and lengths of the domain, topic and schema.
constexpr std::array signature{std::byte{'R'}, std::byte{'B'}, std::byte{'U'}, std::byte{1}};
constexpr std::size_t index_offset = signature.size() + message_id{}.size() + sizeof(std::uint32_t);
constexpr std::size_t group_offset = index_offset + sizeof(std::uint32_t);

template<typename T>
void write_number(std::byte *&out, T value)
{
	auto ordered = riwo::hton(value);
	std::memcpy(out, &ordered, sizeof(T));
	out += sizeof(T);
}

template<typename T>
T read_number(const std::byte *&in)
{
	T value{};
	std::memcpy(&value, in, sizeof(T));
	in += sizeof(T);
	return riwo::ntoh(value);
}

} //namespace

std::size_t metadata_size(const topic_address &address)
{
	return header_bytes + address.domain.size() + address.topic.size();
}

std::vector<std::byte> make_header(const message &value, std::size_t stride, asio::ip::address_v4 group)
{
	std::vector<std::byte> header(metadata_size(value.address));
	auto *out = std::ranges::copy(signature, header.data()).out;
	out = std::ranges::copy(value.id, out).out;
	write_number(out, static_cast<std::uint32_t>(value.bytes().size()));
	write_number(out, std::uint32_t{}); // Fragment index, updated for each send.
	write_number(out, group.to_uint());
	write_number(out, static_cast<std::uint16_t>(stride));
	write_number(out, static_cast<std::uint16_t>(value.address.domain.size()));
	write_number(out, static_cast<std::uint16_t>(value.address.topic.size()));
	write_number(out, std::uint16_t{}); // Keep the RBU/1 schema length field for wire compatibility.
	for(std::string_view text : {value.address.domain, value.address.topic}) {
		std::memcpy(out, text.data(), text.size());
		out += text.size();
	}
	return header;
}

void write_fragment_index(std::span<std::byte> header, std::uint32_t index)
{
	auto *out = header.data() + index_offset;
	write_number(out, index);
}

bool belongs_to_another_group(std::span<const std::byte> bytes, asio::ip::address_v4 group)
{
	if( bytes.size() < header_bytes or not std::ranges::equal(signature, bytes.first(signature.size())) )
		return false;
	auto position = bytes.data() + group_offset;
	return read_number<std::uint32_t>(position) != group.to_uint();
}

std::optional<fragment> parse(std::span<const std::byte> bytes, const config &options)
{
	if( bytes.size() < header_bytes or bytes.size() > options.datagram_bytes or
		not std::ranges::equal(signature, bytes.first(signature.size())) )
		return {};

	fragment value;
	const auto *in = bytes.data() + signature.size();
	std::copy_n(in, value.id.size(), value.id.begin());
	in += value.id.size();
	value.total = read_number<std::uint32_t>(in);
	value.index = read_number<std::uint32_t>(in);
	in += sizeof(std::uint32_t); // The receiver has already checked the group.
	value.stride = read_number<std::uint16_t>(in);
	const auto domain_length = read_number<std::uint16_t>(in);
	const auto topic_length = read_number<std::uint16_t>(in);
	const auto schema_length = read_number<std::uint16_t>(in);
	const auto metadata = header_bytes + domain_length + topic_length + schema_length;
	if( metadata > bytes.size() or value.stride == 0 or
		value.stride > options.datagram_bytes - metadata or value.total > options.max_payload_bytes )
		return {};

	const auto *text = reinterpret_cast<const char *>(in);
	value.domain = {text, domain_length};
	value.topic = {text + domain_length, topic_length};
	value.schema = {text + domain_length + topic_length, schema_length};
	value.count = value.total ? 1 + (value.total - 1) / value.stride : 1;
	if( value.index >= value.count or not riwo::bus::detail::valid_domain(value.domain) or not riwo::bus::detail::valid_topic(value.topic) )
		return {};
	const auto offset = value.index * value.stride;
	value.payload = bytes.subspan(metadata);
	if( value.payload.size() != std::min(value.stride, value.total - offset) )
		return {};
	return value;
}

} //namespace riwo::bus::udp::detail
