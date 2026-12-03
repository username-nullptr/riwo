// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_EXAMPLE_MSGBUS_LOCAL_MODULES_H
#define RIWO_EXAMPLE_MSGBUS_LOCAL_MODULES_H

#include <riwo/msgbus.h>

namespace workshop
{

namespace rb = riwo::msgbus;

constexpr auto command_topic = "fan/command";
constexpr auto state_topic = "fan/state";
constexpr auto toggle = "toggle";

constexpr rb::publisher_options reliable {
	.delivery = rb::reliability::reliable
};
constexpr std::array<std::string_view, 3> states {
	"running", "stopped", "running"
};
constexpr std::chrono::seconds timeout {3};

struct observer
{
	rb::subscription subscription {};
	std::future<void> done {};
};

[[nodiscard]] rb::subscription start_fan(rb::participant &bus, asio::any_io_executor worker);

[[nodiscard]] observer start_dashboard(rb::participant &bus, asio::any_io_executor worker);

[[nodiscard]] observer start_audit(rb::participant &bus, asio::any_io_executor worker);

void run_operator(rb::participant &bus, asio::any_io_executor worker);

} //namespace workshop


#endif //RIWO_EXAMPLE_MSGBUS_LOCAL_MODULES_H
