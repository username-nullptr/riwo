// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_TYPES_H
#define RIWO_MSGBUS_TOPIC_STATE_TYPES_H

#include <riwo/msgbus/options.h>

namespace riwo::msgbus::topic_state
{

using value_t = payload;
using clock_t = std::chrono::steady_clock;

struct binding
{
	std::string topic {};

	// An empty ID selects "default" when the binding is opened.
	std::string authority_id {};
	uint64_t generation = 1;

	[[nodiscard]] bool operator==
		(const binding&) const = default;
};

struct version
{
	uint64_t generation = 0;
	uint64_t revision = 0;

	[[nodiscard]] bool operator==
		(const version&) const = default;
};

enum class apply_status : uint8_t {
	unknown, pending, applied, failed
};

struct snapshot
{
	std::string domain {};
	topic_state::binding binding {};

	uint64_t config_revision = 0;
	uint64_t state_seq = 0;
	value_t desired {};

	optional<value_t> actual {};
	optional<uint64_t> applied_revision {};

	topic_state::apply_status apply_status = topic_state::apply_status::unknown;
	std::string reason {};

	[[nodiscard]] topic_state::version version() const noexcept {
		return {.generation = binding.generation, .revision = config_revision};
	}
	[[nodiscard]] bool operator==(const snapshot&) const = default;
};

enum class commit_status : uint8_t
{
	unknown,
	committed,
	conflict,
	rejected,
	operation_mismatch,
	obsolete_operation,
	generation_mismatch,
	unavailable
};

struct commit_result
{
	commit_status status = commit_status::unknown;
	uint64_t operation = 0;

	topic_state::version version {};
	std::string reason {};

	optional<topic_state::snapshot> snapshot {};
};

struct transport_options
{
	std::string prefix = "state";
	size_t max_value_bytes = 64 * 1024;

	subscribe_options subscription {};
	std::function<void(error_code)> on_diagnostic {};
};

} //namespace riwo::msgbus::topic_state


#endif //RIWO_MSGBUS_TOPIC_STATE_TYPES_H
