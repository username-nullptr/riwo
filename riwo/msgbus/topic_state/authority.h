// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_AUTHORITY_H
#define RIWO_MSGBUS_TOPIC_STATE_AUTHORITY_H

#include <riwo/msgbus/domain.h>
#include <riwo/msgbus/callback_handler.h>
#include <riwo/msgbus/topic_state/types.h>

namespace riwo::msgbus::topic_state
{

class store;

struct apply_report
{
	apply_status status = apply_status::unknown;
	optional<value_t> actual {};
	std::string reason {};
};

using apply_handler_t = callback_handler <
	apply_report(version, std::span<const std::byte>)
>;

struct authority_options
{
	// An empty pointer creates a fresh in-memory store on open.
	std::shared_ptr<topic_state::store> store {};
	value_t initial_value {};

	transport_options transport {};
	size_t max_replicas = 64;

	// Optional source of a controlled migration or backup recovery. The old
	// authority must already be fenced. The target generation must be higher.
	optional<binding> restore_from {};

	std::function<bool(std::string_view)> can_write {};
	std::function<error_code(std::span<const std::byte>)> validate {};

	// Accepts apply_report or awaitable<apply_report>. Runs in the authority's
	// device sequence. The callback can await device I/O. Queued operations
	// and completion of close() wait for it. Return an actual value only when
	// observed. Without a driver, report() supplies the device outcome.
	apply_handler_t apply {};
};

template <core_concepts::exec Exec = asio::any_io_executor>
class RIWO_MSGBUS_TAPI basic_authority
{
	RIWO_DISABLE_COPY(basic_authority)

public:
	using executor_type = Exec;
	using executor_t = executor_type;
	using domain_t = basic_domain<executor_type>;

public:
	basic_authority();
	~basic_authority();

	basic_authority(basic_authority &&other) noexcept ;
	basic_authority &operator=(basic_authority &&other) noexcept ;

public:
	template <typename Token = use_sync_t>
	auto open(const domain_t &dom, binding binding, authority_options options, Token &&token = {});

	template <typename Token = use_sync_t>
	auto open(const domain_t &dom, binding binding, Token &&token = {});

	template <typename Token = use_sync_t>
	auto close(Token &&token = {});

	// Reports the result of applying a particular configuration. A report for
	// an older revision can update observed actual state. The device adapter
	// serializes writes and reports in actual completion order.
	template <typename Token = use_sync_t>
	auto report(version version, apply_report result, Token &&token = {});

	// The command and version check run in the same device sequence as apply.
	// The command must cover the dependent operation or its device reservation.
	template <typename Token = use_sync_t>
	auto execute(version version, std::function<error_code()> command, Token &&token = {});

	[[nodiscard]] executor_t get_executor() const noexcept;

private:
	class impl;
	std::shared_ptr<impl> m_impl;
};

using authority = basic_authority<>;

} //namespace riwo::msgbus::topic_state
#include <riwo/msgbus/topic_state/detail/authority.h>


#endif //RIWO_MSGBUS_TOPIC_STATE_AUTHORITY_H
