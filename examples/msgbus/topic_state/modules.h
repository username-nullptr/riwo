// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_EXAMPLE_MSGBUS_TOPIC_STATE_MODULES_H
#define RIWO_EXAMPLE_MSGBUS_TOPIC_STATE_MODULES_H

#include <riwo/msgbus.h>
#include <cstdint>

namespace topic_state_example
{

namespace rb = riwo::msgbus;
namespace ts = rb::topic_state;

constexpr auto domain_name = "topic-state-example";
constexpr std::uint32_t max_speed = 100;

const ts::binding fan {
	"fan/speed", "fan", 1
};

[[nodiscard]] inline ts::value_t encode_speed(std::uint32_t percent)
{
	const std::array bytes {static_cast<std::byte>(percent)};
	return ts::value_t(bytes);
}

[[nodiscard]] ts::authority open_fan(rb::participant &bus);
void run_device(rb::participant &bus);

[[nodiscard]] ts::replica open_panel(rb::participant &bus, std::string id);

void print_snapshot(std::string_view id, const ts::snapshot &state);

void run_panel(rb::participant &bus, const std::string &id);

void run_local_demo(rb::participant &bus);

} //namespace topic_state_example


#endif //RIWO_EXAMPLE_MSGBUS_TOPIC_STATE_MODULES_H
