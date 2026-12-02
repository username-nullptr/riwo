// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_INTERFACE_H
#define RIWO_MSGBUS_BACKEND_INTERFACE_H

#include <riwo/core/sys_expected.h>
#include <riwo/core/optional.h>
#include <riwo/msgbus/options.h>

namespace riwo::msgbus
{

struct capabilities
{
	bool reliable_delivery = false;
	optional<size_t> max_payload_bytes {};
	bool wildcard_subscriptions = false;
};

using status_handler_t = asio::any_completion_handler<void(error_code)>;
using start_handler_t = asio::any_completion_handler<void(error_code,capabilities)>;
using send_handler_t = asio::any_completion_handler<void(error_code,acknowledgement)>;

using deliver_handler_t = std::function<sys_expected<void>(
	message,reliability,publish_options
)>;

using backend_diagnostic_t = std::function<void (
	error_code, optional<address>, optional<message_id>
)>;

struct backend_context
{
	asio::any_io_executor exec {};
	std::string domain {};

	deliver_handler_t deliver {};
	backend_diagnostic_t report {};
};

// Initiation, completions and delivery run on the supplied serial executor.
// Complete every operation once. Close cancels and drains outstanding operations.
class RIWO_MSGBUS_API backend
{
	RIWO_DISABLE_COPY_MOVE(backend)

public:
	backend() = default;
	virtual ~backend() = 0;

public:
	virtual void async_start(backend_context context, start_handler_t done) = 0;
	virtual void async_close(status_handler_t done) = 0;

	virtual void async_publish(message value,
		reliability delivery, publish_options options, send_handler_t done
	) = 0;

	// Backends with wildcard_subscriptions receive "*" or "#" for domain-wide registrations.
	virtual void async_subscribe(const std::string &topic, status_handler_t done);
	virtual void async_unsubscribe(const std::string &topic, status_handler_t done);
};

using backend_ptr = std::unique_ptr<backend>;

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_BACKEND_INTERFACE_H
