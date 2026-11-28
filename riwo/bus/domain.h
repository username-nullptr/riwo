// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DOMAIN_H
#define RIWO_BUS_DOMAIN_H

#include <riwo/bus/publisher.h>
#include <riwo/bus/subscription.h>

namespace riwo::bus
{

[[nodiscard]] RIWO_BUS_API result<void> set_default_backend(backend_factory);

// Sets the process-wide name for subsequent domains that omit it. Throws invalid_argument for an invalid name.
RIWO_BUS_API void set_default_domain(std::string_view name);
[[nodiscard]] RIWO_BUS_API std::string default_domain();

template<riwo::concepts::exec Exec = asio::any_io_executor>
class basic_domain
{
	RIWO_DISABLE_COPY(basic_domain)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

	using publisher_t = basic_publisher<executor_t>;
	using subscription_t = basic_subscription<executor_t>;

	template<riwo::concepts::sched Scheduler>
	explicit basic_domain(Scheduler &&exec, std::string_view name = default_domain(), domain_options = {})
		requires riwo::concepts::match_sched<Scheduler, executor_t>;

	explicit basic_domain(std::string_view name = default_domain(), domain_options = {})
		requires riwo::concepts::match_sched<io_executor_t, executor_t>;

	basic_domain(basic_domain &&) noexcept;
	basic_domain &operator=(basic_domain &&) noexcept;
	~basic_domain();

	[[nodiscard]] result<void> set_backend(std::unique_ptr<backend>);
	[[nodiscard]] executor_t get_executor() const noexcept;

	template<riwo::concepts::tf_opt_token<error_code> Token = use_sync_t>
	auto open(Token &&token = {});

	[[nodiscard]] result<publisher_t> publisher(std::string topic, publisher_options = {});

	[[nodiscard]] subscription_t subscribe(std::string topic, message_handler handler);

	[[nodiscard]] subscription_t subscribe(std::string topic, subscribe_options options, message_handler handler);

	template<riwo::concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	// Stop accepting operations now and schedule cancellation and cleanup.
	void shutdown();

private:
	class impl;

	std::shared_ptr<impl> m_impl;
};

using domain = basic_domain<>;

} //namespace riwo::bus
#include <riwo/bus/detail/domain.h>

#endif //RIWO_BUS_DOMAIN_H
