// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_PARTICIPANT_H
#define RIWO_BUS_PARTICIPANT_H

#include <riwo/bus/domain.h>
#include <riwo/bus/publisher.h>
#include <riwo/bus/subscription.h>
#include <memory>

namespace riwo::bus
{

template<riwo::concepts::exec Exec = asio::any_io_executor>
class basic_participant
{
	RIWO_DISABLE_COPY(basic_participant)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

	using domain_t = basic_domain<executor_t>;
	using publisher_t = basic_publisher<executor_t>;
	using subscription_t = basic_subscription<executor_t>;

	template<riwo::concepts::sched Scheduler>
	explicit basic_participant(Scheduler &&exec, std::string_view name = default_domain(), domain_options options = {})
		requires riwo::concepts::match_sched<Scheduler, executor_t>;

	explicit basic_participant(std::string_view name = default_domain(), domain_options options = {})
		requires riwo::concepts::match_sched<io_executor_t, executor_t>;

	basic_participant(basic_participant &&) noexcept;
	basic_participant &operator=(basic_participant &&) noexcept;
	~basic_participant();

	[[nodiscard]] result<void> set_backend(std::unique_ptr<backend> value);
	[[nodiscard]] executor_t get_executor() const noexcept;

	// Borrow the domain to construct endpoints that share this participant's backend and lifetime.
	[[nodiscard]] const domain_t &get_domain() const noexcept;

	template<riwo::concepts::tf_opt_token<error_code> Token = use_sync_t>
	auto open(Token &&token = {});

	[[nodiscard]] result<publisher_t> publisher(std::string topic, publisher_options options = {});

	// A detached token returns the handle immediately. Other tokens receive it after registration.
	// Omitting the topic or passing "*" or "#" subscribes to the entire domain.
	// Message handlers can return riwo::awaitable<T> to suspend between receiving and completing a message.
	template<riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token = detached_t>
	auto subscribe(detail::subscription_handler handler, Token &&token = {});

	template<std::same_as<subscribe_options> Options,
		riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token = detached_t>
	auto subscribe(Options options, detail::subscription_handler handler, Token &&token = {});

	template<riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token = detached_t>
	auto subscribe(std::string topic, detail::subscription_handler handler, Token &&token = {});

	template<riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token = detached_t>
	auto subscribe(std::string topic, subscribe_options options, detail::subscription_handler handler, Token &&token = {});

	template<riwo::concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	// Stop accepting operations now and schedule cancellation and cleanup.
	void shutdown();

private:
	class impl;
	std::unique_ptr<impl> m_impl;
};

using participant = basic_participant<>;

} //namespace riwo::bus
#include <riwo/bus/detail/participant.h>

#endif //RIWO_BUS_PARTICIPANT_H
