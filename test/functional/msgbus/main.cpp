// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"

#include <riwo.h>

#ifdef RIWO_MSGBUS_BACKEND_INTERFACE_H
# error "The Msgbus front end must not include the backend extension interface"
#endif

namespace riwo::test::msgbus
{

static_assert(RIWO_MSGBUS_SUPPORT);

void run(asio::io_context &io, asio::awaitable<void> test)
{
	auto result = asio::co_spawn(io, std::move(test), asio::use_future);
	io.run();
	result.get();
}

} //namespace riwo::test::msgbus

int main(int argc, const char *const argv[])
{
	using namespace riwo::test::msgbus;
	return riwo::test::run(argc, argv, {
		{"domain and backend configuration", configuration},
		{"domain, topic and subscription option boundaries", address_validation},
		{"default domain name", default_domain_name},
		{"simple publish and subscribe use registered domains", simple_interface},
		{"simple domain registration follows the domain lifecycle", simple_registration_lifecycle},
		{"simple deferred subscription retains the selected domain and topic", simple_deferred_subscription},
		{"local QoS and domain isolation", local_backend},
		{"local queue byte limits and best-effort fanout", queue_limits},
		{"domain-wide subscriptions and local QoS", wildcard_subscription},
		{"typed participant and endpoint executors", typed_executor},
		{"endpoints opened directly on a domain", direct_endpoints},
		{"endpoints survive domain destruction", endpoint_lifetime},
		{"local text and raw interoperability", text_delivery},
		{"coroutine subscription handlers", coroutine_subscription},
		{"synchronous subscription drains yield and respect cancellation", sync_subscription_drain},
		{"staged synchronous callbacks retain pending queue capacity", sync_staged_queue_limits},
		{"callback handler return values", callback_results},
		{"cancellation waits for callbacks", cancellation},
		{"synchronous, future and deferred completion tokens", completion_tokens},
		{"domain shutdown drains active callbacks", domain_shutdown},
		{"backend extension and publish cancellation", extension},
		{"concurrent backend startup and close", backend_startup},
		{"topic state open cancellation and retry", topic_state_open_cancellation},
		{"topic state drafts, conflicts and device version gate", topic_state_edits},
		{"topic state handle moves and session cleanup", topic_state_moves},
		{"topic state coroutine callbacks", topic_state_callbacks},
		{"topic state coroutine device apply", topic_state_coroutine_apply},
		{"topic state refresh across verification windows", topic_state_refresh_retry},
		{"topic state durable commit recovery and snapshot repair", topic_state_recovery},
		{"topic state compact receipts and legacy recovery", topic_state_receipts},
		{"topic state memory commits while storage workers are busy", topic_state_memory_store},
		{"topic state storage worker and close drain", topic_state_storage_io},
		{"topic state across UDP domains", topic_state_udp},
		{"UDP configuration and metadata limits", udp_configuration},
		{"UDP multicast, send queue and reassembly", udp_backend},
		{"UDP legacy fragments and receiver recovery", udp_wire_compatibility},
		{"UDP receive byte rate limit", udp_receive_limits}
	});
}
