// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/domain.h>
#include "domain_state.h"

namespace riwo::msgbus::detail
{

domain_reference &get_domain_reference(domain_state &state) noexcept
{
	return state.simple_reference;
}

const strand_t &get_strand(const domain_state &state) noexcept
{
	return state.serial;
}

sys_expected<void> set_domain_backend(domain_state &state, std::unique_ptr<backend> value)
{
	return state.set_backend(std::move(value));
}

void open_domain(domain_state &state, asio::cancellation_slot slot, completion_t<> done)
{
	state.open(slot, std::move(done));
}

void request_close(domain_state &state, completion_t<> done)
{
	state.request_close(std::move(done));
}

sys_expected<publisher_state_ptr>
make_domain_publisher(domain_state &state, std::string topic, publisher_options options)
{
	// Wrap the result while publisher_state is still an opaque type.
	publisher_state_ptr publisher;
	if( auto error = state.make_publisher(std::move(topic), options, publisher) )
		return sys_unexpected(error);
	return publisher;
}

subscription_state_ptr subscribe_domain
(domain_state &state, std::string topic, subscribe_options options, message_handler_t handler)
{
	return state.subscribe(std::move(topic), std::move(options), std::move(handler));
}

} //namespace riwo::msgbus::detail
