// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_SIMPLE_H
#define RIWO_MSGBUS_DETAIL_SIMPLE_H

#include <riwo/msgbus/detail/address.h>
#include <optional>

namespace riwo::msgbus { namespace detail
{

[[nodiscard]] RIWO_MSGBUS_API domain_state_ptr find_simple_domain(std::string_view name);
RIWO_MSGBUS_API void remove_simple_domain(std::string_view name);

template <concepts::publish_payload Payload>
[[nodiscard]] auto own_publish_payload(Payload &&value)
{
	if constexpr( std::same_as<Payload, std::vector<std::byte>> or std::same_as<Payload, std::string> )
		return std::forward<Payload>(value);
	else
	{
		const auto bytes = publish_bytes(std::forward<Payload>(value));
		if( bytes.empty() )
			return std::vector<std::byte>{};
		return std::vector<std::byte>(bytes.begin(), bytes.end());
	}
}

[[nodiscard]] RIWO_MSGBUS_API sys_expected<void>
open_simple_publisher(const domain_state_ptr &state, publisher &sender, std::string topic);

} //namespace detail

void unset_domain(const core_concepts::text_p<char> auto &dom)
{
	detail::remove_simple_domain(strtls::as_view(dom));
}

template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token>
auto publish(const address &addr, concepts::publish_payload auto &&payload, Token &&token)
{
	return publish(addr, std::forward<decltype(payload)>(payload),
		publish_options{}, std::forward<Token>(token)
	);
}

template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token>
auto publish
(const address &addr, concepts::publish_payload auto &&payload, publish_options options, Token &&token)
{
	auto state = detail::find_simple_domain(addr.domain);
	auto executor = detail::serial_executor(state);

	return detail::perform<publish_receipt>(executor, std::forward<Token>(token), [
		state = std::move(state), topic = addr.topic, options,
		value = detail::own_publish_payload(std::forward<decltype(payload)>(payload))
	](auto done, auto slot) mutable
	{
		auto sender = std::make_unique<publisher>();
		if( auto opened = detail::open_simple_publisher(state, *sender, std::move(topic)); not opened )
			return std::move(done)(opened.error(), publish_receipt{});

		auto sending = sender->publish(std::move(value), options, deferred);
		auto allocator = asio::get_associated_allocator(done);

		std::move(sending)(asio::bind_allocator(allocator,
			asio::bind_cancellation_slot(slot,
			[sender = std::move(sender), done = std::move(done)]
			(error_code error, publish_receipt receipt) mutable
			{
				sender.reset();
				std::move(done)(error, receipt);
			})
		));
	});
}

template <typename Token>
auto subscribe(message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return subscribe(subscribe_options{},
		std::move(handler), std::forward<Token>(token)
	);
}

template <std::same_as<subscribe_options> Options, typename Token>
auto subscribe(Options options, message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return subscribe(address{.topic = detail::all_topics_star},
		std::move(options), std::move(handler), std::forward<Token>(token)
	);
}

template <typename Token>
auto subscribe(const address &addr, message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return subscribe(addr, subscribe_options{},
		std::move(handler), std::forward<Token>(token)
	);
}

template <typename Token>
auto subscribe(const address &addr, subscribe_options options, message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	auto state = detail::find_simple_domain(addr.domain);
	return detail::make_subscription<subscription>(
		detail::serial_executor(state), std::forward<Token>(token), [&](subscription &handle)
		{
			using opening_t = decltype(handle.open(std::declval<const domain &>(),
				addr.topic, std::move(options), handler, deferred));

			detail::locked_domain reference(state);
			if( const auto *owner = reference.get() )
			{
				return std::optional(handle.open(*owner, addr.topic,
					std::move(options), handler, deferred)
				);
			}
			return std::optional<opening_t>{};
		}
	);
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_SIMPLE_H
