// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_PUBLISHER_H
#define RIWO_BUS_PUBLISHER_H

#include <riwo/bus/domain.h>
#include <riwo/core/cxx/string_concepts.h>
#include <riwo/core/operation/token_concepts.h>

namespace riwo::bus
{

namespace concepts
{

template <typename Payload>
concept publish_payload = riwo::concepts::any_string_p<Payload> or
	std::convertible_to<Payload, std::span<const std::byte>>;

} //namespace concepts

template <riwo::concepts::exec Exec = asio::any_io_executor>
class basic_publisher
{
	RIWO_DISABLE_COPY(basic_publisher)

public:
	using executor_type = Exec;
	using executor_t = executor_type;
	using domain_t = basic_domain<executor_type>;

	basic_publisher();
	~basic_publisher();

	basic_publisher(basic_publisher &&) noexcept;
	basic_publisher &operator=(basic_publisher &&) noexcept;

public:
	template <core_concepts::text_p<char> Topic = std::string>
	[[nodiscard]] sys_expected<void> open(const domain_t &, Topic &&topic, publisher_options = {});
	[[nodiscard]] executor_t get_executor() const noexcept;

	// Owns the payload before returning, including when the token defers initiation.
	template <concepts::publish_payload Payload,
		riwo::concepts::tf_opt_token<error_code, publish_receipt> Token = use_sync_t>
	auto publish(Payload &&payload, Token &&token = {});

	template <concepts::publish_payload Payload,
		riwo::concepts::tf_opt_token<error_code, publish_receipt> Token = use_sync_t>
	auto publish(Payload &&payload, publish_options options, Token &&token = {});

	template <riwo::concepts::opt_token<error_code> Token = use_sync_t>
	auto close(Token &&token = {});

	// Stop accepting publishes now and schedule cancellation of pending sends.
	void shutdown();

private:
	class impl;

	std::unique_ptr<impl> m_impl;
};

using publisher = basic_publisher<>;

} //namespace riwo::bus
#include <riwo/bus/detail/publisher.h>


#endif //RIWO_BUS_PUBLISHER_H
