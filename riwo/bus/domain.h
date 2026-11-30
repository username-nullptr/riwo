// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DOMAIN_H
#define RIWO_BUS_DOMAIN_H

#include <riwo/core/sys_expected.h>
#include <riwo/core/execution.h>
#include <riwo/bus/options.h>

namespace riwo::bus
{

[[nodiscard]] RIWO_BUS_API sys_expected<void> set_default_backend(backend_factory);

// Sets the process-wide name for subsequent domains that omit it. Throws invalid_argument for an invalid name.
RIWO_BUS_API void set_default_domain(std::string_view name);
void set_default_domain(const core_concepts::text_p<char> auto &name);
[[nodiscard]] RIWO_BUS_API std::string default_domain();

// Owns the backend and the lifetime of all endpoints bound to it.
template <core_concepts::exec Exec = asio::any_io_executor>
class basic_domain
{
	RIWO_DISABLE_COPY(basic_domain)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

	template <core_concepts::sched Exec0>
	explicit basic_domain(Exec0 &&exec, const core_concepts::text_p<char> auto &name, domain_options = {})
		requires core_concepts::match_sched<Exec0, executor_t>;

	explicit basic_domain(const core_concepts::text_p<char> auto &name, domain_options = {})
		requires core_concepts::match_sched<io_executor_t, executor_t>;

	template <core_concepts::sched Exec0>
	explicit basic_domain(Exec0 &&exec, domain_options = {})
		requires core_concepts::match_sched<Exec0, executor_t>;

	explicit basic_domain(domain_options = {})
		requires core_concepts::match_sched<io_executor_t, executor_t>;

	basic_domain(basic_domain &&) noexcept;
	basic_domain &operator=(basic_domain &&) noexcept;
	~basic_domain();

	[[nodiscard]] sys_expected<void> set_backend(std::unique_ptr<backend>);
	[[nodiscard]] executor_t get_executor() const noexcept;

	// Capture the context for binding endpoints, including deferred opens.
	[[nodiscard]] auto get_endpoint_binding() const noexcept;

	template <core_concepts::tf_opt_token<error_code> Token = use_sync_t>
	auto open(Token &&token = {});

	template <core_concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	// Stop accepting operations now and schedule cancellation and cleanup.
	void shutdown();

private:
	class impl;
	class endpoint_binding;

	std::unique_ptr<impl> m_impl;
};

using domain = basic_domain<>;

} //namespace riwo::bus
#include <riwo/bus/detail/domain.h>


#endif //RIWO_BUS_DOMAIN_H
