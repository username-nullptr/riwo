// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_OPTIONS_H
#define RIWO_BUS_OPTIONS_H

#include <riwo/core/optional.h>
#include <riwo/bus/error.h>
#include <riwo/bus/message.h>

namespace riwo::bus
{

enum class reliability {
	best_effort, reliable
};

struct diagnostic_event
{
	optional<bus::address> address {};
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
	std::size_t queue_messages = 256;
	std::size_t queue_bytes = 4 * 1024 * 1024;
};

} //namespace riwo::bus


#endif //RIWO_BUS_OPTIONS_H
