// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_REPLICA_H
#define RIWO_MSGBUS_TOPIC_STATE_REPLICA_H

#include <riwo/msgbus/topic_state/types.h>
#include <riwo/msgbus/callback_handler.h>
#include <riwo/msgbus/domain.h>

namespace riwo::msgbus::topic_state
{

class store;

enum class sync_status : uint8_t {
	initializing, verified, unverified
};

struct view
{
	optional<snapshot> confirmed {};
	optional<value_t> value {};

	optional<version> draft_base {};
	optional<uint64_t> pending_operation {};

	optional<clock_t::time_point> last_verified {};
	sync_status sync = sync_status::initializing;

	bool has_draft = false;
	bool needs_review = false;

	[[nodiscard]] bool operator==
		(const view&) const = default;
};

struct replica_options
{
	// An empty pointer creates a fresh in-memory store on open.
	std::shared_ptr<topic_state::store> store {};
	std::string replica_id {};

	transport_options transport {};
	std::chrono::milliseconds poll_interval {1000};

	std::chrono::milliseconds verification_window {3000};
	std::chrono::milliseconds request_timeout {1500};

	std::chrono::milliseconds retry_initial {40};
	std::chrono::milliseconds retry_max {400};
};

template <core_concepts::exec Exec = asio::any_io_executor>
class RIWO_MSGBUS_TAPI basic_replica
{
	RIWO_DISABLE_COPY(basic_replica)

public:
	using executor_type = Exec;
	using executor_t = executor_type;
	using domain_t = basic_domain<executor_type>;

	using value_handler_t = callback_handler<optional<value_t>,optional<value_t>>;
	using snapshot_handler_t = callback_handler<view>;

public:
	basic_replica();
	~basic_replica();

	basic_replica(basic_replica &&other) noexcept;
	basic_replica &operator=(basic_replica &&other) noexcept ;

public:
	template <typename Token = use_sync_t>
	auto open(const domain_t &dom, binding binding, replica_options options, Token &&token = {});

	template <typename Token = use_sync_t>
	auto open(const domain_t &dom, binding binding,
		core_concepts::text_p<char> auto &&replica_id, Token &&token = {}
	);
	template <typename Token = use_sync_t>
	auto close(Token &&token = {});

public:
	[[nodiscard]] sys_expected<void> set(std::span<const std::byte> value);
	[[nodiscard]] optional<value_t> get() const;

	[[nodiscard]] view snapshot() const;
	[[nodiscard]] sys_expected<void> rollback();

	template <typename Token = use_sync_t>
	auto commit(Token &&token = {});

	template <typename Token = use_sync_t>
	auto resolve_commit(Token &&token = {});

	template <typename Token = use_sync_t>
	auto refresh(Token &&token = {});

	[[nodiscard]] sys_expected<void> rebase (
		std::span<const std::byte> value, version expected
	);

public:
	// Each registration replaces its previous handler. An empty handler unbinds it.
	// Handlers may return awaitable<T>. Notifications run in order per handler
	// on the state executor, with arguments kept alive until completion.
	void on_changed(value_handler_t handler);

	// The handler receives the current view followed by subsequent view changes.
	void on_snapshot(snapshot_handler_t handler);

	template <typename Token = use_sync_t>
	auto wait_applied(version version, Token &&token = {});

	template <typename Token = use_sync_t>
	auto wait_changed(Token &&token = {});

	void unbind_changed();
	void unbind_snapshot();

	[[nodiscard]] executor_t get_executor() const noexcept;

private:
	class impl;
	std::shared_ptr<impl> m_impl;
};

using replica = basic_replica<>;

} //namespace riwo::msgbus::topic_state
#include <riwo/msgbus/topic_state/detail/replica.h>


#endif //RIWO_MSGBUS_TOPIC_STATE_REPLICA_H
