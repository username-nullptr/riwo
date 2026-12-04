// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_REPLICA_H
#define RIWO_MSGBUS_TOPIC_STATE_REPLICA_H

#include <riwo/msgbus/topic_state/types.h>
#include <riwo/msgbus/domain.h>

namespace riwo::msgbus::topic_state
{

enum class sync_status : uint8_t { initializing, verified, unverified };

struct view
{
	optional<snapshot> confirmed;
	optional<value> value;
	optional<version> draft_base;
	optional<uint64_t> pending_operation;
	optional<clock::time_point> last_verified;
	sync_status sync = sync_status::initializing;
	bool has_draft = false;
	bool needs_review = false;
	bool operator==(const view &) const = default;
};

struct replica_options
{
	std::string replica_id {};
	std::shared_ptr<store> store {};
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
	using observer_id = uint64_t;
	using value_handler = std::function<void(optional<value>, optional<value>)>;
	using snapshot_handler = std::function<void(view)>;

	basic_replica();
	~basic_replica();

	// Transfers the session and resets the source to its default state.
	basic_replica(basic_replica &&other) noexcept;
	// Replaces the current session and starts closing the old session.
	basic_replica &operator=(basic_replica &&other) noexcept ;

	template <typename Token = use_sync_t>
	auto open(const domain_t &owner, binding binding, replica_options options, Token &&token = {});
	template <typename Token = use_sync_t>
	auto close(Token &&token = {});
	[[nodiscard]] executor_t get_executor() const noexcept;

	[[nodiscard]] sys_expected<void> set(std::span<const std::byte> value);
	[[nodiscard]] optional<value> get() const;
	[[nodiscard]] view snapshot() const;
	[[nodiscard]] sys_expected<void> rollback();
	[[nodiscard]] sys_expected<void> rebase(std::span<const std::byte> value, version expected);
	// A watch receives an initial view. Values and snapshots are owned by each
	// notification, and handlers are invoked on the state executor.
	[[nodiscard]] observer_id changed(value_handler handler);
	[[nodiscard]] observer_id watch_snapshot(snapshot_handler handler);
	void unwatch(observer_id id);

	template <typename Token = use_sync_t>
	auto commit(Token &&token = {});
	template <typename Token = use_sync_t>
	auto resolve_commit(Token &&token = {});
	template <typename Token = use_sync_t>
	auto refresh(Token &&token = {});
	template <typename Token = use_sync_t>
	auto wait_applied(version version, Token &&token = {});
	template <typename Token = use_sync_t>
	auto wait_changed(Token &&token = {});

private:
	class impl;
	std::shared_ptr<impl> m_impl;
};

using replica = basic_replica<>;

} //namespace riwo::msgbus::topic_state
#include <riwo/msgbus/topic_state/detail/replica.h>

#endif //RIWO_MSGBUS_TOPIC_STATE_REPLICA_H
