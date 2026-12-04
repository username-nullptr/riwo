// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_SIMPLE_H
#define RIWO_MSGBUS_DETAIL_SIMPLE_H

#include <riwo/msgbus/detail/address.h>

namespace riwo::msgbus { namespace detail
{

using simple_domain_binding_t =
	decltype(std::declval<const domain &>().endpoint_binding());

[[nodiscard]] RIWO_MSGBUS_API simple_domain_binding_t find_simple_domain(std::string_view name);
RIWO_MSGBUS_API void remove_simple_domain(std::string_view name);

RIWO_MSGBUS_API void start_simple_publish(const simple_domain_binding_t &binding,
	std::string topic, message value, publish_options options, asio::cancellation_slot slot,
	completion_t<publish_receipt> done
);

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
	auto binding = detail::find_simple_domain(addr.domain);
	auto executor = binding.serial_executor();

	return detail::perform<publish_receipt>(executor, std::forward<Token>(token), [
		binding = std::move(binding), topic = addr.topic, options,
		value = detail::make_publish_message(std::forward<decltype(payload)>(payload))
	](auto done, auto slot) mutable
	{
		detail::start_simple_publish(binding,
			std::move(topic), std::move(value), options, slot, std::move(done)
		);
	});
}

template <typename Token>
auto subscribe(message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return subscribe(subscribe_options{},
		std::move(handler), std::forward<Token>(token)
	);
}

template <std::same_as<subscribe_options> Options, typename Token>
auto subscribe(Options options, message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return subscribe(address{.topic = detail::all_topics_star},
		std::move(options), std::move(handler), std::forward<Token>(token)
	);
}

template <typename Token>
auto subscribe(const address &addr, message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return subscribe(addr, subscribe_options{},
		std::move(handler), std::forward<Token>(token)
	);
}

template <typename Token>
auto subscribe(const address &addr, subscribe_options options, message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription>
{
	return detail::subscription_access::subscribe<subscription>(
		detail::find_simple_domain(addr.domain), addr.topic, std::move(options),
		std::move(handler), std::forward<Token>(token)
	);
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_SIMPLE_H
