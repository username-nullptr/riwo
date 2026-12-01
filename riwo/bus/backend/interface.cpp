// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/backend/interface.h>

namespace riwo::bus
{

backend::~backend() = default;

void backend::async_subscribe([[maybe_unused]] std::string topic, status_handler done)
{
	std::move(done)(error_code{});
}

void backend::async_unsubscribe([[maybe_unused]] std::string topic, status_handler done)
{
	std::move(done)(error_code{});
}

} //namespace riwo::bus
