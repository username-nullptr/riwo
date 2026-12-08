// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DOMAIN_H
#define RIWO_MSGBUS_DOMAIN_H

#include <riwo/core/sys_expected.h>
#include <riwo/core/execution.h>

#include <riwo/msgbus/callback_handler.h>
#include <riwo/msgbus/options.h>

namespace riwo::msgbus
{

using message_handler_t = callback_handler<message>;

// Owns the backend and the lifetime of all endpoints bound to it.
template <core_concepts::exec Exec = asio::any_io_executor>
class RIWO_MSGBUS_TAPI basic_domain
{
	RIWO_DISABLE_COPY(basic_domain)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

public:
	template <core_concepts::sched Exec0>
	explicit basic_domain(Exec0 &&exec, const core_concepts::text_p<char> auto &dom, domain_options options = {})
		requires core_concepts::match_sched<Exec0, executor_t>;

	explicit basic_domain(const core_concepts::text_p<char> auto &dom, domain_options options = {})
		requires core_concepts::match_sched<io_executor_t, executor_t>;

	template <typename Exec0>
	explicit basic_domain(Exec0 &&exec, domain_options options = {}) requires
		(not std::same_as<std::remove_cvref_t<Exec0>, basic_domain>) and
		core_concepts::sched<Exec0> and core_concepts::match_sched<Exec0, executor_t>;

	explicit basic_domain(domain_options options = {})
		requires core_concepts::match_sched<io_executor_t, executor_t>;

	~basic_domain();
	basic_domain(basic_domain &&other) noexcept;
	basic_domain &operator=(basic_domain &&other) noexcept;

public:
	template <core_concepts::tf_opt_token<error_code> Token = use_sync_t>
	auto open(Token &&token = {});

	template <core_concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	// Stop accepting operations now and schedule cancellation and cleanup.
	void shutdown();

public:
	[[nodiscard]] sys_expected<void> set_backend(std::unique_ptr<backend> value);

	// Capture the context for binding endpoints, including deferred opens.
	[[nodiscard]] auto endpoint_binding() const noexcept;
	[[nodiscard]] executor_t get_executor() const noexcept;

private:
	class impl;
	class endpoint_binding_t;
	std::unique_ptr<impl> m_impl;
};

using domain = basic_domain<>;

// Sets the process-wide name for subsequent domains that omit it. Throws invalid_argument for an invalid name.
RIWO_MSGBUS_API void set_default_domain(std::string_view dom);
RIWO_MSGBUS_API void set_default_domain(char dom);

[[nodiscard]] RIWO_MSGBUS_API std::string default_domain();
[[nodiscard]] RIWO_MSGBUS_API sys_expected<void> set_default_backend(backend_factory factory);

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/domain.h>


#endif //RIWO_MSGBUS_DOMAIN_H
