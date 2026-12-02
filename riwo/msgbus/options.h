// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_OPTIONS_H
#define RIWO_MSGBUS_OPTIONS_H

#include <riwo/core/optional.h>
#include <riwo/msgbus/error.h>
#include <riwo/msgbus/message.h>

namespace riwo::msgbus
{

enum class reliability {
	best_effort, reliable
};

struct diagnostic_event
{
	optional<msgbus::address> address {};
	optional<message_id> id {};
	error_code error {};
};

class backend;
using backend_factory = std::function<std::unique_ptr<backend>()>;

struct domain_options {
	std::function<void(diagnostic_event)> on_diagnostic {};
};

struct publisher_options {
	reliability delivery = reliability::best_effort;
};

struct publish_options {
	optional<std::chrono::steady_clock::time_point> deadline {};
};

struct subscribe_options
{
	optional<asio::any_io_executor> executor {};
	size_t queue_messages = 256;
	size_t queue_bytes = 4 * 1024 * 1024;
};

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_OPTIONS_H
