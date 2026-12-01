// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_BACKEND_INTERFACE_H
#define RIWO_BUS_BACKEND_INTERFACE_H

#include <riwo/bus/options.h>
#include <riwo/core/optional.h>
#include <riwo/core/sys_expected.h>

namespace riwo::bus
{

struct capabilities
{
	bool reliable_delivery = false;
	optional<std::size_t> max_payload_bytes;
	bool wildcard_subscriptions = false;
};

using status_handler = asio::any_completion_handler<void(error_code error)>;
using start_handler = asio::any_completion_handler<void(error_code error, capabilities supported)>;
using send_handler = asio::any_completion_handler<void(error_code error, acknowledgement confirmed)>;
using backend_diagnostic = std::function<void(
	error_code error, optional<address> address, optional<message_id> id)>;

struct backend_context
{
	asio::any_io_executor executor;
	std::string domain_name;
	std::function<sys_expected<void>(message value, reliability delivery, publish_options options)> deliver;
	backend_diagnostic report;
};

// Initiation, completions and delivery run on the supplied serial executor.
// Complete every operation once. Close cancels and drains outstanding operations.
class RIWO_BUS_API backend
{
public:
	virtual ~backend();
	virtual void async_start(backend_context context, start_handler done) = 0;
	virtual void async_publish(message value, reliability delivery, publish_options options, send_handler done) = 0;
	virtual void async_close(status_handler done) = 0;

	// Backends with wildcard_subscriptions receive "*" or "#" for domain-wide registrations.
	virtual void async_subscribe(std::string topic, status_handler done);
	virtual void async_unsubscribe(std::string topic, status_handler done);
};

} //namespace riwo::bus

#endif //RIWO_BUS_BACKEND_INTERFACE_H
