// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "protocol.h"
#include <riwo/msgbus/detail/address.h>

namespace riwo::msgbus::topic_state::detail { namespace
{

using msgbus::detail::valid_topic;

constexpr uint32_t packet_tag_v       = 0x524D5301; // RMS, protocol version 1
constexpr uint32_t authority_v1_tag_v = 0x524D4101;
constexpr uint32_t authority_v2_tag_v = 0x524D4102;
constexpr uint32_t client_tag_v       = 0x524D4301;

// Only RMA2 receipts can use the high bit of the length. The low bits then
// count changed blocks relative to this record's desired value. Zero shares
// the exact payload. No receipt depends on another record or on a hash.
constexpr uint32_t delta_flag_v = 0x80000000;
constexpr size_t block_size_v = 256;

static_assert(wire_value_limit_v <= block_size_v * 65536);

struct writer
{
	std::vector<std::byte> data {};

	template <std::unsigned_integral UInt>
	void number(UInt value)
	{
		for(size_t i=sizeof(UInt); i>0; --i)
			data.push_back(static_cast<std::byte>(value >> ((i - 1) * 8)));
	}

	void bytes(std::span<const std::byte> value)
	{
		number(static_cast<uint32_t>(value.size()));
		data.insert(data.end(), value.begin(), value.end());
	}

	void string(std::string_view value) {
		bytes(std::as_bytes(std::span(value)));
	}
};

struct reader
{
	std::span<const std::byte> data {};
	bool valid = true;

	template <std::unsigned_integral UInt>
	[[nodiscard]] UInt number()
	{
		if( data.size() < sizeof(UInt) )
		{
			valid = false;
			return 0;
		}
		UInt value = 0;
		for(auto byte : data.first(sizeof(UInt)))
		{
			value = static_cast<UInt>(
				(static_cast<uint64_t>(value) << 8) | std::to_integer<uint64_t>(byte)
			);
		}
		data = data.subspan(sizeof(UInt));
		return value;
	}

	[[nodiscard]] bool flag()
	{
		auto value = number<uint8_t>();
		valid = valid and value <= 1;
		return value == 1;
	}

	[[nodiscard]] std::span<const std::byte> take(size_t size)
	{
		if( not valid or size > data.size() )
		{
			valid = false;
			return {};
		}
		auto value = data.first(size);
		data = data.subspan(size);
		return value;
	}

	[[nodiscard]] std::span<const std::byte> bytes(size_t limit)
	{
		auto size = number<uint32_t>();
		valid = valid and size <= limit;
		return take(size);
	}

	[[nodiscard]] std::string string(size_t limit)
	{
		auto value = bytes(limit);
		if( value.empty() )
			return {};
		return { reinterpret_cast<const char*>(value.data()), value.size() };
	}

	[[nodiscard]] bool finished() const {
		return valid and data.empty();
	}
};

void write_binding(writer &out, const binding &value)
{
	out.string(value.topic);
	out.string(value.authority_id);
	out.number(value.generation);
}

[[nodiscard]] binding read_binding(reader &in)
{
	return {
		.topic = in.string(1024),
		.authority_id = in.string(id_limit_v),
		.generation = in.number<uint64_t>()
	};
}

void write_snapshot(writer &out, const snapshot &value)
{
	out.number(value.config_revision);
	out.number(value.state_seq);

	out.bytes(value.desired.bytes());
	out.number(static_cast<uint8_t>(value.actual.has_value()));

	if( value.actual )
		out.bytes(value.actual->bytes());

	out.number(value.applied_revision.value_or(0));
	out.number(static_cast<uint8_t>(value.apply_status));
	out.string(value.reason);
}

[[nodiscard]] snapshot read_snapshot
(reader &in, std::string_view domain, const binding &binding, size_t value_limit)
{
	snapshot value {};
	value.domain = domain;
	value.binding = binding;

	value.config_revision = in.number<uint64_t>();
	value.state_seq = in.number<uint64_t>();

	value.desired = value_t(in.bytes(value_limit));
	if( in.flag() )
		value.actual.emplace(in.bytes(value_limit));

	if( const auto revision = in.number<uint64_t>() )
		value.applied_revision = revision;

	value.apply_status = static_cast<apply_status>(in.number<uint8_t>());
	value.reason = in.string(reason_limit_v);

	in.valid = in.valid and valid_snapshot(value);
	return value;
}

// Fall back to the original length-prefixed bytes whenever a delta would
// take as much space as the value. Indices are strictly increasing.
bool write_delta(writer &out, const value_t &value, const value_t &desired)
{
	if( value.size() != desired.size() )
		return false;

	auto bytes = value.bytes();
	auto base = desired.bytes();

	if( bytes.data() == base.data() )
	{
		out.number(delta_flag_v);
		return true;
	}
	std::vector<uint16_t> changed {};
	size_t encoded = 0;

	for(size_t offset=0; offset<bytes.size(); offset+=block_size_v)
	{
		auto size = (std::min)(block_size_v, bytes.size() - offset);
		if( std::memcmp(bytes.data() + offset, base.data() + offset, size) == 0 )
			continue;

		encoded += sizeof(uint16_t) + size;
		if( encoded >= bytes.size() )
			return false;

		changed.push_back(static_cast<uint16_t>(offset / block_size_v));
	}
	out.number(delta_flag_v | static_cast<uint32_t>(changed.size()));
	for(auto index : changed)
	{
		out.number(index);
		auto offset = index * block_size_v;

		auto block = bytes.subspan (
			offset, (std::min)(block_size_v, bytes.size() - offset)
		);
		out.data.insert(out.data.end(), block.begin(), block.end());
	}
	return true;
}

[[nodiscard]] value_t read_receipt_value(reader &in, const value_t &desired, size_t limit)
{
	auto size = in.number<uint32_t>();
	if( not (size & delta_flag_v) )
	{
		in.valid = in.valid and size <= limit;
		return value_t(in.take(size));
	}
	auto count = size & ~delta_flag_v;
	if( not count )
		return desired;

	auto base = desired.bytes();
	// A delta must leave at least one block unchanged.
	if( count >= (base.size() + block_size_v - 1) / block_size_v )
	{
		in.valid = false;
		return {};
	}
	std::vector value(base.begin(), base.end());
	size_t next = 0;

	for(uint32_t i=0; i<count; ++i)
	{
		auto offset = in.number<uint16_t>() * block_size_v;
		if( not in.valid or offset < next or offset >= value.size() )
		{
			in.valid = false;
			return {};
		}
		auto block = in.take((std::min)(block_size_v, value.size() - offset));
		if( not in.valid )
			return {};

		std::memcpy(value.data() + offset, block.data(), block.size());
		next = offset + block.size();
	}
	return value_t(std::move(value));
}

void write_edit(writer &out, const edit_request &edit, const value_t *desired = nullptr)
{
	out.number(edit.sequence);
	out.number(edit.base);

	if( not desired or not write_delta(out, edit.value, *desired) )
		out.bytes(edit.value.bytes());
}

[[nodiscard]] edit_request read_edit(reader &in, size_t limit, const value_t *desired = nullptr)
{
	edit_request edit {
		.sequence = in.number<uint64_t>(),
		.base = in.number<uint64_t>(),
		.value = desired ? read_receipt_value(in, *desired, limit) : value_t(in.bytes(limit))
	};
	in.valid = in.valid and edit.sequence != 0 and edit.base != 0;
	return edit;
}

} //namespace

bool valid_id(std::string_view id) {
	return id.size() <= id_limit_v and id.find('/') == std::string_view::npos and valid_topic(id);
}

bool valid_binding(const binding &binding, const transport_options &options)
{
	return binding.generation != 0 and
		   valid_topic(binding.topic) and
		   valid_id(binding.authority_id) and
		   valid_topic(options.prefix) and
		   valid_topic(request_route(options, binding.authority_id)) and
		   valid_topic(update_route(options, binding)) and
		   options.prefix.size() + sizeof("/reply/") - 1 + id_limit_v <= 1024 and
		   options.max_value_bytes <= wire_value_limit_v and
		   options.subscription.queue_messages > 0 and
		   options.subscription.queue_bytes > 0;
}

bool valid_snapshot(const snapshot &snapshot)
{
	if( snapshot.config_revision == 0 or snapshot.state_seq < snapshot.config_revision or
		snapshot.apply_status > apply_status::failed )
		return false;

	if( snapshot.applied_revision and
		(not snapshot.actual or *snapshot.applied_revision > snapshot.config_revision) )
		return false;

	return snapshot.apply_status != apply_status::applied or
		snapshot.applied_revision == snapshot.config_revision;
}

std::string request_route(const transport_options &options, std::string_view authority) {
	return options.prefix + "/request/" + std::string(authority);
}

std::string reply_route(const transport_options &options, std::string_view replica_id) {
	return options.prefix + "/reply/" + std::string(replica_id);
}

std::string update_route(const transport_options &options, const binding &binding) {
	return options.prefix + "/update/" + binding.authority_id + "/" + binding.topic;
}

std::vector<std::byte> encode(const packet &packet)
{
	writer out {};
	out.number(packet_tag_v);
	out.number(static_cast<uint8_t>(packet.kind));

	write_binding(out, packet.binding);
	out.string(packet.replica_id);

	switch( packet.kind )
	{
	case message_kind::get:
	case message_kind::snapshot:
		out.number(packet.query[0]);
		out.number(packet.query[1]);
		break;

	case message_kind::commit:
		write_edit(out, packet.edit);
		break;

	case message_kind::result:
		out.number(packet.result.operation);
		out.number(static_cast<uint8_t>(packet.result.status));
		out.number(packet.result.version.revision);
		out.string(packet.result.reason);
		break;

	case message_kind::changed:
	default:
		break;
	}
	if( packet.kind == message_kind::snapshot or packet.kind == message_kind::result or
		packet.kind == message_kind::changed )
	{
		out.number(static_cast<uint8_t>(packet.snapshot.has_value()));
		if( packet.snapshot )
			write_snapshot(out, *packet.snapshot);
	}
	return std::move(out.data);
}

optional<packet> decode_packet(const message &wire, size_t value_limit)
{
	if( wire.bytes().size() > 2 * value_limit + 4096 )
		return {};

	reader in {.data = wire.bytes()};
	if( in.number<uint32_t>() != packet_tag_v )
		return {};

	packet packet {};
	packet.kind = static_cast<message_kind>(in.number<uint8_t>());
	packet.binding = read_binding(in);
	packet.replica_id = in.string(id_limit_v);

	if( not valid_topic(packet.binding.topic) or not valid_id(packet.binding.authority_id) or
		packet.binding.generation == 0 or (packet.kind == message_kind::changed ?
			not packet.replica_id.empty() : not valid_id(packet.replica_id)
		) )
		return {};

	switch( packet.kind )
	{
	case message_kind::get:
	case message_kind::snapshot:
		packet.query = {in.number<uint64_t>(), in.number<uint64_t>()};
		in.valid = in.valid and packet.query[1] != 0;
		break;

	case message_kind::commit:
		packet.edit = read_edit(in, value_limit);
		break;

	case message_kind::result:
		packet.result.operation = in.number<uint64_t>();
		packet.result.status = static_cast<commit_status>(in.number<uint8_t>());

		packet.result.version = {
			.generation = packet.binding.generation,
			.revision = in.number<uint64_t>()
		};
		packet.result.reason = in.string(reason_limit_v);
		in.valid =
			in.valid and packet.result.operation != 0 and
			packet.result.status > commit_status::unknown and
			packet.result.status <= commit_status::unavailable;

		in.valid = in.valid and
			(packet.result.status == commit_status::committed) ==
			(packet.result.version.revision != 0);
		break;

	case message_kind::changed: break;
	default: return {};
	}
	if( (packet.kind == message_kind::snapshot or packet.kind == message_kind::result or
		packet.kind == message_kind::changed) and in.flag() )
		packet.snapshot = read_snapshot(in, wire.source.domain, packet.binding, value_limit);

	if( packet.kind == message_kind::changed and not packet.snapshot )
		return {};

	if( packet.result.status == commit_status::committed and
		(not packet.snapshot or packet.snapshot->config_revision < packet.result.version.revision) )
		return {};

	if( not in.finished() )
		return {};
	return packet;
}

std::vector<std::byte> encode(const authority_record &record)
{
	writer out {};
	out.number(record.receipts.empty() ? authority_v1_tag_v : authority_v2_tag_v);
	out.string(record.head.domain);

	write_binding(out, record.head.binding);
	write_snapshot(out, record.head);
	out.number(static_cast<uint32_t>(record.receipts.size()));

	for(auto &[replica_id, receipt] : record.receipts)
	{
		out.string(replica_id);
		write_edit(out, receipt.edit, &record.head.desired);

		out.number(static_cast<uint8_t>(receipt.status));
		out.number(receipt.revision);
		out.string(receipt.reason);
	}
	return std::move(out.data);
}

optional<authority_record> decode_authority
(std::span<const std::byte> wire, const snapshot &expected, size_t value_limit, size_t replica_limit)
{
	reader in {.data = wire};
	auto tag = in.number<uint32_t>();

	if( (tag != authority_v2_tag_v and tag != authority_v1_tag_v) or in.string(128) != expected.domain or
		read_binding(in) != expected.binding )
		return {};

	authority_record record {
		.head = read_snapshot(in, expected.domain, expected.binding, value_limit),
		.receipts = {}
	};
	const auto count = in.number<uint32_t>();

	if( count > replica_limit )
		return {};

	for(uint32_t i=0; i<count and in.valid; ++i)
	{
		auto replica_id = in.string(id_limit_v);
		receipt receipt {
			.edit = read_edit(in, value_limit, tag == authority_v2_tag_v ? &record.head.desired : nullptr),
			.status = static_cast<commit_status>(in.number<uint8_t>()),
			.revision = in.number<uint64_t>(),
			.reason = in.string(reason_limit_v)
		};
		if( not valid_id(replica_id) or receipt.status < commit_status::committed or
			receipt.status > commit_status::rejected or
			(receipt.status == commit_status::committed) != (receipt.revision != 0) or
			receipt.revision > record.head.config_revision or
			not record.receipts.emplace(std::move(replica_id), std::move(receipt)).second )
			return {};
	}
	if( not in.finished() )
		return {};
	return record;
}

std::vector<std::byte> encode
(const replica_record &record, std::string_view domain, const binding &binding, std::string_view replica_id)
{
	writer out {};
	out.number(client_tag_v);
	out.string(domain);

	write_binding(out, binding);
	out.string(replica_id);

	out.number(record.sequence);
	out.number(static_cast<uint8_t>(record.pending.has_value()));

	if( record.pending )
		write_edit(out, *record.pending);

	out.number(static_cast<uint8_t>(record.last_result.has_value()));
	if( record.last_result )
	{
		out.number(static_cast<uint8_t>(record.last_result->status));
		out.number(record.last_result->version.generation);
		out.number(record.last_result->version.revision);
		out.string(record.last_result->reason);
	}
	return std::move(out.data);
}

optional<replica_record> decode_replica(std::span<const std::byte> wire, std::string_view domain,
	const binding &binding, std::string_view replica_id, size_t value_limit)
{
	reader in {.data = wire};
	if( in.number<uint32_t>() != client_tag_v or in.string(128) != domain or
		read_binding(in) != binding or in.string(id_limit_v) != replica_id )
		return {};

	replica_record record {in.number<uint64_t>(), {}};
	if( in.flag() )
		record.pending = read_edit(in, value_limit);

	if( in.flag() )
	{
		commit_result result {};
		result.status = static_cast<commit_status>(in.number<uint8_t>());
		result.operation = record.sequence;

		result.version = {
			.generation = in.number<uint64_t>(),
			.revision = in.number<uint64_t>()
		};
		result.reason = in.string(reason_limit_v);

		if( not record.sequence or record.pending or result.status < commit_status::committed or
			result.status > commit_status::generation_mismatch or
			(result.status == commit_status::committed) != (result.version.revision != 0) or
			(result.status != commit_status::generation_mismatch and result.version.generation != binding.generation) )
			return {};

		record.last_result = std::move(result);
	}
	if( not in.finished() or (record.pending and record.pending->sequence != record.sequence) )
		return {};
	return record;
}

} //namespace riwo::msgbus::topic_state::detail
