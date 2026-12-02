// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/backend/interface.h>

namespace riwo::msgbus
{

backend::~backend() = default;

void backend::async_subscribe(const std::string&, status_handler_t done)
{
	std::move(done)(error_code{});
}

void backend::async_unsubscribe(const std::string&, status_handler_t done)
{
	std::move(done)(error_code{});
}

} //namespace riwo::msgbus
