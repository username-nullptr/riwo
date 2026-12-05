// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_SUBSCRIPTION_H
#define RIWO_MSGBUS_SUBSCRIPTION_H

#include <riwo/msgbus/domain.h>

namespace riwo::msgbus
{

template <core_concepts::exec Exec = asio::any_io_executor>
class basic_subscription
{
	RIWO_DISABLE_COPY(basic_subscription)

public:
	using executor_type = Exec;
	using executor_t = executor_type;
	using domain_t =  basic_domain<executor_t>;

public:
	basic_subscription();
	~basic_subscription();

	basic_subscription(basic_subscription &&other) noexcept;
	basic_subscription &operator=(basic_subscription &&other) noexcept;

public:
	template <core_concepts::tf_opt_token<error_code> Token = detached_t>
	auto open(const domain_t &dom, core_concepts::text_p<char> auto &&topic,
		message_handler_t handler, Token &&token = {}
	);

	template <core_concepts::tf_opt_token<error_code> Token = detached_t>
	auto open(const domain_t &dom, core_concepts::text_p<char> auto &&topic,
		subscribe_options options, message_handler_t handler, Token &&token = {}
	);

	template <core_concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	void cancel() noexcept;
	void detach() noexcept;

public:
	// Wait for the registration started by open(). The result can be read repeatedly.
	template <core_concepts::dis_detached_tf_opt_token<error_code> Token = use_sync_t>
	auto wait_registered(Token &&token = {});

	[[nodiscard]] size_t dropped_messages() const noexcept;
	[[nodiscard]] executor_t get_executor() const noexcept;

private:
	class impl;
	std::unique_ptr<impl> m_impl;
};

using subscription = basic_subscription<>;

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/subscription.h>


#endif //RIWO_MSGBUS_SUBSCRIPTION_H
