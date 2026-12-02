// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TEST_MSGBUS_FIXTURE_H
#define RIWO_TEST_MSGBUS_FIXTURE_H

#include "test.h"

#include <riwo/msgbus.h>

#include <future>

namespace riwo::test::msgbus
{

namespace rb = riwo::msgbus;
using riwo::error_code;
using riwo::use_awaitable;
using asio::redirect_error;
using namespace std::chrono_literals;

void run(asio::io_context &io, asio::awaitable<void> test);
void configuration();
void default_domain_name();
void local_backend();
void wildcard_subscription();
void typed_executor();
void direct_endpoints();
void endpoint_lifetime();
void text_delivery();
void coroutine_subscription();
void cancellation();
void extension();
void udp_backend();

} //namespace riwo::test::msgbus


#endif //RIWO_TEST_MSGBUS_FIXTURE_H
