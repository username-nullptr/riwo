// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/publisher.h>
#include "publisher_state.h"
#include "domain_state.h"

namespace riwo::msgbus::detail
{

const strand_t &get_strand(const publisher_state &state) noexcept
{
	return state.endpoint.serial;
}

bool is_closed(const publisher_state &state) noexcept
{
	return state.endpoint.finished.load();
}

void start_publish(const std::weak_ptr<domain_state> &owner, const publisher_state_ptr &publisher, message value,
	publish_options options, asio::cancellation_slot slot, completion_t<publish_receipt> done)
{
	if( auto domain = owner.lock() )
		domain->publish(publisher, std::move(value), options, slot, std::move(done));
	else
		std::move(done)(asio::error::operation_aborted, publish_receipt{});
}

void request_close
(const std::weak_ptr<domain_state> &owner, const publisher_state_ptr &publisher, completion_t<> done)
{
	domain_state::request_close(owner.lock(), publisher, std::move(done));
}

} //namespace riwo::msgbus::detail
