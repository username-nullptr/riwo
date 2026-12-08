// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_PARTICIPANT_H
#define RIWO_MSGBUS_PARTICIPANT_H

#include <riwo/msgbus/domain.h>
#include <riwo/msgbus/publisher.h>
#include <riwo/msgbus/subscription.h>
#include <riwo/msgbus/topic_state/authority.h>
#include <riwo/msgbus/topic_state/replica.h>

namespace riwo::msgbus
{

template <riwo::concepts::exec Exec = asio::any_io_executor>
class RIWO_MSGBUS_TAPI basic_participant
{
	RIWO_DISABLE_COPY(basic_participant)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

	using domain_t = basic_domain<executor_t>;
	using publisher_t = basic_publisher<executor_t>;
	using subscription_t = basic_subscription<executor_t>;

	using authority_t = topic_state::basic_authority<executor_t>;
	using replica_t = topic_state::basic_replica<executor_t>;

public:
	template <core_concepts::sched Exec0>
	explicit basic_participant(Exec0 &&exec,
		const core_concepts::text_p<char> auto &dom, domain_options options = {}
	) requires
		riwo::concepts::match_sched<Exec0, executor_t>;

	explicit basic_participant (
		const core_concepts::text_p<char> auto &dom, domain_options options = {}
	) requires
		riwo::concepts::match_sched<io_executor_t, executor_t>;

	template <typename Exec0>
	explicit basic_participant(Exec0 &&exec, domain_options options = {}) requires
		(not std::same_as<std::remove_cvref_t<Exec0>, basic_participant>) and
		core_concepts::sched<Exec0> and riwo::concepts::match_sched<Exec0, executor_t>;

	explicit basic_participant(domain_options options = {})
		requires riwo::concepts::match_sched<io_executor_t, executor_t>;

	~basic_participant();
	basic_participant(basic_participant &&other) noexcept;
	basic_participant &operator=(basic_participant &&other) noexcept;

public:
	template <riwo::concepts::tf_opt_token<error_code> Token = use_sync_t>
	auto open(Token &&token = {});

	template <riwo::concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	// Stop accepting operations now and schedule cancellation and cleanup.
	void shutdown();

public:
	[[nodiscard]] sys_expected<publisher_t>
	publisher(std::string topic, publisher_options options = {});

	// A detached token returns the handle immediately. Other tokens receive it after registration.
	// Omitting the topic or passing "*" or "#" subscribes to the entire domain.
	// Message handlers can return riwo::awaitable<T> to suspend between receiving and completing a message.
	template <typename Token = detached_t>
	[[nodiscard]] auto subscribe(message_handler_t handler, Token &&token = {}) requires
		riwo::concepts::tf_opt_token<Token, error_code, subscription_t>;

	template <std::same_as<subscribe_options> Options, typename Token = detached_t>
	[[nodiscard]] auto subscribe(Options options, message_handler_t handler, Token &&token = {}) requires
		riwo::concepts::tf_opt_token<Token, error_code, subscription_t>;

	template <typename Token = detached_t>
	[[nodiscard]] auto subscribe(core_concepts::text_p<char> auto &&topic,
		message_handler_t handler, Token &&token = {}
	) requires
		riwo::concepts::tf_opt_token<Token, error_code, subscription_t>;

	template <typename Token = detached_t>
	[[nodiscard]] auto subscribe(core_concepts::text_p<char> auto &&topic,
		subscribe_options options, message_handler_t handler, Token &&token = {}
	) requires
		riwo::concepts::tf_opt_token<Token, error_code, subscription_t>;

public:
	// Open a state endpoint on this participant's domain and deliver the handle on completion.
	template <typename Token = use_sync_t>
	[[nodiscard]] auto authority_state (
		topic_state::binding binding, topic_state::authority_options options, Token &&token = {}
	) requires
		riwo::concepts::dis_detached_tf_opt_token<Token, error_code, authority_t>;

	template <typename Token = use_sync_t>
	[[nodiscard]] auto authority_state(topic_state::binding binding, Token &&token = {}) requires
		riwo::concepts::dis_detached_tf_opt_token<Token, error_code, authority_t>;

	template <typename Token = use_sync_t>
	[[nodiscard]] auto replica_state (
		topic_state::binding binding, topic_state::replica_options options, Token &&token = {}
	) requires
		riwo::concepts::dis_detached_tf_opt_token<Token, error_code, replica_t>;

	template <typename Token = use_sync_t>
	[[nodiscard]] auto replica_state (
		topic_state::binding binding, core_concepts::text_p<char> auto &&replica_id, Token &&token = {}
	) requires
		riwo::concepts::dis_detached_tf_opt_token<Token, error_code, replica_t>;

public:
	[[nodiscard]] sys_expected<void> set_backend(std::unique_ptr<backend> value);

	// Borrow the domain to construct endpoints that share this participant's backend and lifetime.
	[[nodiscard]] const domain_t &domain() const noexcept;
	[[nodiscard]] executor_t get_executor() const noexcept;

private:
	class impl;
	std::unique_ptr<impl> m_impl;
};

using participant = basic_participant<>;

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/participant.h>


#endif //RIWO_MSGBUS_PARTICIPANT_H
