// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_AUTHORITY_H
#define RIWO_MSGBUS_TOPIC_STATE_AUTHORITY_H

#include <riwo/msgbus/domain.h>
#include <riwo/msgbus/topic_state/types.h>

namespace riwo::msgbus::topic_state
{

struct apply_report
{
	apply_status status = apply_status::unknown;
	optional<value> actual {};
	std::string reason {};
};

struct authority_options
{
	std::shared_ptr<topic_state::store> store {};
	value initial_value {};
	transport_options transport {};
	size_t max_replicas = 64;
	// Optional source of a controlled migration or backup recovery. The old
	// authority must already be fenced. The target generation must be higher.
	optional<binding> restore_from {};
	std::function<bool(std::string_view)> can_write {};
	std::function<error_code(std::span<const std::byte>)> validate {};
	// Runs in the authority's device sequence. Return an actual value only
	// when observed. Without a driver, report() supplies the device outcome.
	std::function<apply_report(version, std::span<const std::byte>)> apply {};
};

template <core_concepts::exec Exec = asio::any_io_executor>
class RIWO_MSGBUS_TAPI basic_authority
{
	RIWO_DISABLE_COPY(basic_authority)
public:
	using executor_type = Exec;
	using executor_t = executor_type;
	using domain_t = basic_domain<executor_type>;

	basic_authority();
	~basic_authority();

	// Transfers the session and resets the source to its default state.
	basic_authority(basic_authority &&other) noexcept ;
	// Replaces the current session and starts closing the old session.
	basic_authority &operator=(basic_authority &&other) noexcept ;

	template <typename Token = use_sync_t>
	auto open(const domain_t &owner, binding binding, authority_options options, Token &&token = {});
	template <typename Token = use_sync_t>
	auto close(Token &&token = {});
	[[nodiscard]] executor_t get_executor() const noexcept;

	// Reports the result of applying a particular configuration. A report for
	// an older revision can update observed actual state. The device adapter
	// serializes writes and reports in actual completion order.
	template <typename Token = use_sync_t>
	auto report(version version, apply_report result, Token &&token = {});
	// The command and version check run in the same device sequence as apply.
	// The command must cover the dependent operation or its device reservation.
	template <typename Token = use_sync_t>
	auto execute(version version, std::function<error_code()> command, Token &&token = {});

private:
	class impl;
	std::shared_ptr<impl> m_impl;
};

using authority = basic_authority<>;

} //namespace riwo::msgbus::topic_state
#include <riwo/msgbus/topic_state/detail/authority.h>

#endif //RIWO_MSGBUS_TOPIC_STATE_AUTHORITY_H
