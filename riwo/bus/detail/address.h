// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_ADDRESS_H
#define RIWO_BUS_DETAIL_ADDRESS_H

#include <string_view>

namespace riwo::bus::detail
{

bool valid_domain(std::string_view);
bool valid_topic(std::string_view);

} //namespace riwo::bus::detail


#endif //RIWO_BUS_DETAIL_ADDRESS_H
