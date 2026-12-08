// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"
#include <riwo/msgbus.h>
#include <riwo/msgbus/backend/dbus.h>
#include <riwo/msgbus/backend/shm.h>

#include <future>

namespace
{

namespace rb = riwo::msgbus;
using riwo::use_awaitable;
using namespace std::chrono_literals;

constexpr size_t payload_limit = 4096;

std::string payload()
{
	std::string bytes(payload_limit, '\0');
	for(size_t index = 0; index < bytes.size(); ++index)
		bytes[index] = static_cast<char>(index & 0xffU);
	return bytes;
}

asio::awaitable<void> send(rb::participant &participant)
{
	auto reliable = participant.publisher("data", {.delivery = rb::reliability::reliable});
	RIWO_TEST_CHECK(reliable.error() == rb::errc::qos_not_supported);
	auto data = participant.publisher("data").value();
	auto empty = participant.publisher("empty").value();
	riwo::error_code error;
	(void)co_await data.publish(std::string(payload_limit + 1, 'x'), {},
		asio::redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == rb::errc::message_too_large);
	const auto receipt = co_await data.publish(payload(), use_awaitable);
	RIWO_TEST_CHECK(receipt.confirmed == rb::acknowledgement::backend_accepted);
	(void)co_await empty.publish(std::string{}, use_awaitable);
}

asio::awaitable<void> receive(rb::participant &participant, const std::string &domain)
{
	std::vector<rb::message> exact;
	std::vector<rb::message> all;
	auto sub = co_await participant.subscribe("data",
		[&](rb::message value) { exact.push_back(std::move(value)); }, use_awaitable);
	auto wildcard = co_await participant.subscribe("#",
		[&](rb::message value) { all.push_back(std::move(value)); }, use_awaitable);
	auto self = participant.publisher("self").value();
	const auto receipt = co_await self.publish("loopback", use_awaitable);
	std::cout << "READY" << std::endl;

	asio::steady_timer timer(co_await asio::this_coro::executor);
	const auto deadline = std::chrono::steady_clock::now() + 5s;
	while( all.size() < 3 and std::chrono::steady_clock::now() < deadline )
	{
		timer.expires_after(5ms);
		co_await timer.async_wait(use_awaitable);
	}
	timer.expires_after(30ms);
	co_await timer.async_wait(use_awaitable);
	co_await wildcard.close(use_awaitable);
	co_await sub.close(use_awaitable);

	RIWO_TEST_CHECK_EQ(exact.size(), size_t{1});
	RIWO_TEST_CHECK_EQ(all.size(), size_t{3});
	RIWO_TEST_CHECK(all[0].source == (rb::address{domain, "self"}));
	RIWO_TEST_CHECK(all[0].id == receipt.id);
	RIWO_TEST_CHECK(all[0].text() == "loopback");
	RIWO_TEST_CHECK(all[1].source == (rb::address{domain, "data"}));
	RIWO_TEST_CHECK(all[1].id == exact[0].id);
	RIWO_TEST_CHECK(exact[0].text() == payload());
	RIWO_TEST_CHECK(all[2].source == (rb::address{domain, "empty"}));
	RIWO_TEST_CHECK(all[2].bytes().empty());
}

asio::awaitable<void> run(asio::io_context &io, std::string backend, std::string role, std::string domain)
{
	rb::participant participant(io, domain);
	auto transport = backend == "shm" ? rb::shm::make_backend({.max_payload_bytes = payload_limit}) :
		rb::dbus::make_backend({.max_payload_bytes = payload_limit});
	participant.set_backend(std::move(transport)).value();
	co_await participant.open(use_awaitable);
	if( role == "send" )
		co_await send(participant);
	else
		co_await receive(participant, domain);
	co_await participant.close(use_awaitable);
}

} //namespace

int main(int argc, char **argv)
{
	if( argc != 4 )
		return 2;
	try
	{
		asio::io_context io;
		auto result = asio::co_spawn(io, run(io, argv[1], argv[2], argv[3]), asio::use_future);
		io.run();
		result.get();
	}
	catch(const std::exception &error)
	{
		std::cerr << error.what() << '\n';
		return 1;
	}
}
