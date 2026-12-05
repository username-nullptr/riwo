// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_PROTOCOL_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_PROTOCOL_H

#include <riwo/msgbus/topic_state/types.h>
#include <map>

namespace riwo::msgbus::topic_state::detail
{

constexpr size_t id_limit_v = 128;
constexpr size_t reason_limit_v = 1024;
constexpr size_t wire_value_limit_v = 1024 * 1024;

enum class message_kind : uint8_t {
	get = 1, snapshot, commit, result, changed
};

struct edit_request
{
	uint64_t sequence = 0;
	uint64_t base = 0;
	value_t value {};

	bool operator==(const edit_request&) const = default;
};

struct packet
{
	message_kind kind {};
	topic_state::binding binding {};

	std::string replica_id {};
	std::array<uint64_t, 2> query {};

	edit_request edit {};
	commit_result result {};

	optional<topic_state::snapshot> snapshot {};
};

struct receipt
{
	edit_request edit {};
	commit_status status {};

	uint64_t revision = 0;
	std::string reason {};
};

struct authority_record
{
	snapshot head {};
	std::map<std::string, receipt, std::less<>> receipts {};
};

struct replica_record
{
	uint64_t sequence = 0;
	optional<edit_request> pending {};
	optional<commit_result> last_result {};
};

[[nodiscard]] RIWO_DECL_HIDDEN bool valid_id(std::string_view id);
[[nodiscard]] RIWO_DECL_HIDDEN bool valid_binding(const binding &binding, const transport_options &options);
[[nodiscard]] RIWO_DECL_HIDDEN bool valid_snapshot(const snapshot &snapshot);

[[nodiscard]] RIWO_DECL_HIDDEN std::string request_route(const transport_options &options, std::string_view authority);
[[nodiscard]] RIWO_DECL_HIDDEN std::string reply_route(const transport_options &options, std::string_view replica_id);
[[nodiscard]] RIWO_DECL_HIDDEN std::string update_route(const transport_options &options, const binding &binding);

[[nodiscard]] RIWO_DECL_HIDDEN std::vector<std::byte> encode(const packet &packet);

[[nodiscard]] RIWO_DECL_HIDDEN optional<packet> decode_packet(const message &wire, size_t value_limit);

[[nodiscard]] RIWO_DECL_HIDDEN std::vector<std::byte> encode(const authority_record &record);

[[nodiscard]] RIWO_DECL_HIDDEN optional<authority_record> decode_authority(std::span<const std::byte> wire,
	const snapshot &expected, size_t value_limit, size_t replica_limit);

[[nodiscard]] RIWO_DECL_HIDDEN std::vector<std::byte> encode(const replica_record &record, std::string_view domain,
	const binding &binding, std::string_view replica_id);

[[nodiscard]] RIWO_DECL_HIDDEN optional<replica_record> decode_replica(std::span<const std::byte> wire,
	std::string_view domain, const binding &binding, std::string_view replica_id, size_t value_limit);

} //namespace riwo::msgbus::topic_state::detail

#endif //RIWO_MSGBUS_TOPIC_STATE_DETAIL_PROTOCOL_H
