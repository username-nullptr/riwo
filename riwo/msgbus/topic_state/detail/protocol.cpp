// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "protocol.h"
#include <riwo/msgbus/detail/address.h>

namespace riwo::msgbus::topic_state::detail
{

using msgbus::detail::valid_topic;
namespace
{

constexpr uint32_t packet_tag = 0x524d5301; // RMS, protocol version 1
constexpr uint32_t authority_tag = 0x524d4101;
constexpr uint32_t client_tag = 0x524d4301;

struct writer
{
	value data;

	template <std::unsigned_integral UInt>
	void number(UInt value)
	{
		for(size_t i = sizeof(UInt); i > 0; --i)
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
	std::span<const std::byte> data;
	bool valid = true;

	template <std::unsigned_integral UInt>
	UInt number()
	{
		if( data.size() < sizeof(UInt) )
		{
			valid = false;
			return 0;
		}
		UInt value = 0;
		for(auto byte : data.first(sizeof(UInt)))
			value = static_cast<UInt>((static_cast<uint64_t>(value) << 8) | std::to_integer<uint64_t>(byte));
		data = data.subspan(sizeof(UInt));
		return value;
	}

	bool flag()
	{
		const auto value = number<uint8_t>();
		valid = valid and value <= 1;
		return value == 1;
	}

	std::span<const std::byte> bytes(size_t limit)
	{
		const auto size = number<uint32_t>();
		if( not valid or size > limit or size > data.size() )
		{
			valid = false;
			return {};
		}
		const auto value = data.first(size);
		data = data.subspan(size);
		return value;
	}

	std::string string(size_t limit)
	{
		const auto value = bytes(limit);
		if( value.empty() )
			return {};
		return {reinterpret_cast<const char*>(value.data()), value.size()};
	}

	bool finished() const { return valid and data.empty(); }
};

void write_binding(writer &out, const binding &value)
{
	out.string(value.topic);
	out.string(value.authority_id);
	out.number(value.generation);
}

binding read_binding(reader &in) {
	return {in.string(1024), in.string(id_limit), in.number<uint64_t>()};
}

void write_snapshot(writer &out, const snapshot &value)
{
	out.number(value.config_revision);
	out.number(value.state_seq);
	out.bytes(value.desired);
	out.number(static_cast<uint8_t>(value.actual.has_value()));
	if( value.actual )
		out.bytes(*value.actual);
	out.number(value.applied_revision.value_or(0));
	out.number(static_cast<uint8_t>(value.apply_status));
	out.string(value.reason);
}

snapshot read_snapshot(reader &in, std::string_view domain,
	const binding &binding, size_t value_limit)
{
	snapshot value;
	value.domain = domain;
	value.binding = binding;
	value.config_revision = in.number<uint64_t>();
	value.state_seq = in.number<uint64_t>();
	const auto desired = in.bytes(value_limit);
	if( not desired.empty() )
		value.desired.assign(desired.begin(), desired.end());
	if( in.flag() )
	{
		const auto actual = in.bytes(value_limit);
		value.actual.emplace();
		if( not actual.empty() )
			value.actual->assign(actual.begin(), actual.end());
	}
	if( const auto revision = in.number<uint64_t>() )
		value.applied_revision = revision;
	value.apply_status = static_cast<apply_status>(in.number<uint8_t>());
	value.reason = in.string(reason_limit);
	in.valid = in.valid and valid_snapshot(value);
	return value;
}

void write_edit(writer &out, const edit_request &edit)
{
	out.number(edit.sequence);
	out.number(edit.base);
	out.bytes(edit.value);
}

edit_request read_edit(reader &in, size_t limit)
{
	edit_request edit {in.number<uint64_t>(), in.number<uint64_t>(), {}};
	const auto value = in.bytes(limit);
	if( not value.empty() )
		edit.value.assign(value.begin(), value.end());
	in.valid = in.valid and edit.sequence != 0 and edit.base != 0;
	return edit;
}

} //namespace

bool valid_id(std::string_view id) {
	return id.size() <= id_limit and id.find('/') == id.npos and valid_topic(id);
}

bool valid_binding(const binding &binding, const transport_options &options)
{
	return binding.generation != 0 and valid_topic(binding.topic) and
		valid_id(binding.authority_id) and valid_topic(options.prefix) and
		valid_topic(request_route(options, binding.authority_id)) and
		valid_topic(update_route(options, binding)) and
		options.prefix.size() + sizeof("/reply/") - 1 + id_limit <= 1024 and
		options.max_value_bytes <= wire_value_limit and options.subscription.queue_messages > 0 and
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

value encode(const packet &packet)
{
	writer out;
	out.number(packet_tag);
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
	reader in {wire.bytes()};
	if( in.number<uint32_t>() != packet_tag )
		return {};
	packet packet;
	packet.kind = static_cast<message_kind>(in.number<uint8_t>());
	packet.binding = read_binding(in);
	packet.replica_id = in.string(id_limit);
	if( not valid_topic(packet.binding.topic) or not valid_id(packet.binding.authority_id) or
		packet.binding.generation == 0 or
		(packet.kind == message_kind::changed ? not packet.replica_id.empty() : not valid_id(packet.replica_id)) )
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
		packet.result.version = {packet.binding.generation, in.number<uint64_t>()};
		packet.result.reason = in.string(reason_limit);
		in.valid = in.valid and packet.result.operation != 0 and
			packet.result.status > commit_status::unknown and
			packet.result.status <= commit_status::unavailable;
		in.valid = in.valid and ((packet.result.status == commit_status::committed) ==
			(packet.result.version.revision != 0));
		break;
	case message_kind::changed:
		break;
	default:
		return {};
	}
	if( (packet.kind == message_kind::snapshot or packet.kind == message_kind::result or
		packet.kind == message_kind::changed) and in.flag() )
		packet.snapshot = read_snapshot(in, wire.address.domain, packet.binding, value_limit);
	if( packet.kind == message_kind::changed and not packet.snapshot )
		return {};
	if( packet.result.status == commit_status::committed and
		(not packet.snapshot or packet.snapshot->config_revision < packet.result.version.revision) )
		return {};
	if( not in.finished() )
		return {};
	return packet;
}

value encode(const authority_record &record)
{
	writer out;
	out.number(authority_tag);
	out.string(record.head.domain);
	write_binding(out, record.head.binding);
	write_snapshot(out, record.head);
	out.number(static_cast<uint32_t>(record.receipts.size()));
	for(const auto &[replica_id, receipt] : record.receipts)
	{
		out.string(replica_id);
		write_edit(out, receipt.edit);
		out.number(static_cast<uint8_t>(receipt.status));
		out.number(receipt.revision);
		out.string(receipt.reason);
	}
	return std::move(out.data);
}

optional<authority_record> decode_authority(std::span<const std::byte> wire,
	const snapshot &expected, size_t value_limit, size_t replica_limit)
{
	reader in {wire};
	if( in.number<uint32_t>() != authority_tag or in.string(128) != expected.domain or
		read_binding(in) != expected.binding )
		return {};
	authority_record record {read_snapshot(in, expected.domain, expected.binding, value_limit), {}};
	const auto count = in.number<uint32_t>();
	if( count > replica_limit )
		return {};
	for(uint32_t i = 0; i < count and in.valid; ++i)
	{
		auto replica_id = in.string(id_limit);
		receipt receipt {read_edit(in, value_limit), static_cast<commit_status>(in.number<uint8_t>()),
			in.number<uint64_t>(), in.string(reason_limit)};
		if( not valid_id(replica_id) or receipt.status < commit_status::committed or
			receipt.status > commit_status::rejected or
			((receipt.status == commit_status::committed) != (receipt.revision != 0)) or
			receipt.revision > record.head.config_revision or
			not record.receipts.emplace(std::move(replica_id), std::move(receipt)).second )
			return {};
	}
	if( not in.finished() )
		return {};
	return record;
}

value encode(const replica_record &record, std::string_view domain,
	const binding &binding, std::string_view replica_id)
{
	writer out;
	out.number(client_tag);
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
	reader in {wire};
	if( in.number<uint32_t>() != client_tag or in.string(128) != domain or
		read_binding(in) != binding or in.string(id_limit) != replica_id )
		return {};
	replica_record record {in.number<uint64_t>(), {}};
	if( in.flag() )
		record.pending = read_edit(in, value_limit);
	if( in.flag() )
	{
		commit_result result;
		result.status = static_cast<commit_status>(in.number<uint8_t>());
		result.operation = record.sequence;
		result.version = {in.number<uint64_t>(), in.number<uint64_t>()};
		result.reason = in.string(reason_limit);
		if( not record.sequence or record.pending or result.status < commit_status::committed or
			result.status > commit_status::generation_mismatch or
			((result.status == commit_status::committed) != (result.version.revision != 0)) or
			(result.status != commit_status::generation_mismatch and result.version.generation != binding.generation) )
			return {};
		record.last_result = std::move(result);
	}
	if( not in.finished() or (record.pending and record.pending->sequence != record.sequence) )
		return {};
	return record;
}

} //namespace riwo::msgbus::topic_state::detail
