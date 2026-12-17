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
void address_validation();
void default_domain_name();
void simple_interface();
void simple_registration_lifecycle();
void simple_deferred_subscription();
void local_backend();
void queue_limits();
void wildcard_subscription();
void typed_executor();
void direct_endpoints();
void endpoint_lifetime();
void text_delivery();
void coroutine_subscription();
void sync_subscription_drain();
void sync_staged_queue_limits();
void callback_results();
void cancellation();
void completion_tokens();
void domain_shutdown();
void extension();
void backend_startup();
void topic_state_open_cancellation();
void topic_state_edits();
void topic_state_moves();
void topic_state_callbacks();
void topic_state_coroutine_apply();
void topic_state_refresh_retry();
void topic_state_recovery();
void topic_state_receipts();
void topic_state_memory_store();
void topic_state_storage_io();
void topic_state_udp();
void udp_backend();
void udp_configuration();
void udp_wire_compatibility();
void udp_receive_limits();

} //namespace riwo::test::msgbus


#endif //RIWO_TEST_MSGBUS_FIXTURE_H
