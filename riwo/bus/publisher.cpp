// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/publisher.h>

#include "detail/domain_state.h"
#include "detail/publisher_state.h"

namespace riwo::bus::detail
{

const strand &get_strand(const publisher_state &state) noexcept
{
	return state.endpoint.serial;
}

bool is_closed(const publisher_state &state) noexcept
{
	return state.endpoint.finished.load();
}

void start_publish(const std::weak_ptr<domain_state> &owner, const publisher_ptr &publisher, message value,
	publish_options options, asio::cancellation_slot slot, completion<publish_receipt> done)
{
	if( auto domain = owner.lock() )
		domain->publish(publisher, std::move(value), options, slot, std::move(done));
	else
		std::move(done)(asio::error::operation_aborted, publish_receipt{});
}

void request_close(const std::weak_ptr<domain_state> &owner, const publisher_ptr &publisher, completion<> done)
{
	domain_state::request_close(owner.lock(), publisher, std::move(done));
}

} //namespace riwo::bus::detail
