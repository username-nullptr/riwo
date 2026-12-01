// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_ADDRESS_H
#define RIWO_BUS_DETAIL_ADDRESS_H

#include <string_view>

namespace riwo::bus::detail
{

constexpr char all_topics_star[] = "*";
constexpr char all_topics_sharp[] = "#";

[[nodiscard]] constexpr bool is_all_topics(std::string_view topic) noexcept {
	return topic == all_topics_star or topic == all_topics_sharp;
}

[[nodiscard]] bool valid_domain(std::string_view name);
[[nodiscard]] bool valid_topic(std::string_view name);

} //namespace riwo::bus::detail


#endif //RIWO_BUS_DETAIL_ADDRESS_H
