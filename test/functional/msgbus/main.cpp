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
		{"default domain name", default_domain_name},
		{"local QoS and domain isolation", local_backend},
		{"domain-wide subscriptions and local QoS", wildcard_subscription},
		{"typed participant and endpoint executors", typed_executor},
		{"endpoints opened directly on a domain", direct_endpoints},
		{"endpoints survive domain destruction", endpoint_lifetime},
		{"local text and raw interoperability", text_delivery},
		{"coroutine subscription handlers", coroutine_subscription},
		{"cancellation waits for callbacks", cancellation},
		{"backend extension and publish cancellation", extension},
		{"UDP multicast and reassembly", udp_backend}
	});
}
