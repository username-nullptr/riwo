// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_SUBSCRIPTION_H
#define RIWO_BUS_SUBSCRIPTION_H

#include <riwo/bus/domain.h>
#include <riwo/bus/message_handler.h>

namespace riwo::bus
{

template<riwo::concepts::exec Exec = asio::any_io_executor>
class basic_subscription
{
	RIWO_DISABLE_COPY(basic_subscription)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

	basic_subscription();
	basic_subscription(basic_subscription &&) noexcept;
	basic_subscription &operator=(basic_subscription &&) noexcept;
	~basic_subscription();

	// Starts registration on initiation and completes when it has a result.
	// Message handlers can return riwo::awaitable<T>.
	template<riwo::concepts::tf_opt_token<error_code> Token = detached_t>
	auto open(const basic_domain<Exec> &, std::string topic, message_handler, Token &&token = {});

	template<riwo::concepts::tf_opt_token<error_code> Token = detached_t>
	auto open(const basic_domain<Exec> &, std::string topic, subscribe_options, message_handler, Token &&token = {});

	void cancel() noexcept;
	// Keep the subscription active when this handle is destroyed.
	void detach() noexcept;
	[[nodiscard]] std::size_t dropped_messages() const noexcept;
	[[nodiscard]] executor_t get_executor() const noexcept;

	// Wait for the registration started by open(). The result can be read repeatedly.
	template<riwo::concepts::dis_detached_tf_opt_token<error_code> Token = use_sync_t>
	auto wait_registered(Token &&token = {});

	template<riwo::concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

private:
	class impl;

	std::unique_ptr<impl> m_impl;
};

using subscription = basic_subscription<>;

} //namespace riwo::bus
#include <riwo/bus/detail/subscription.h>


#endif //RIWO_BUS_SUBSCRIPTION_H
