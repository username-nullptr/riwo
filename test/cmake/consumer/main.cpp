// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if RIWO_CONSUME_UMBRELLA
# include <riwo.h>
#endif

#if RIWO_CONSUME_CORE
# include <riwo/core.h>
#endif
#if RIWO_CONSUME_CRYPTO
# include <riwo/crypto.h>
#endif
#if RIWO_CONSUME_SYSTEM
# include <riwo/system.h>
#endif
#if RIWO_CONSUME_CORO
# include <riwo/coro.h>
#endif
#if RIWO_CONSUME_HTTP
# include <riwo/http.h>
# include <riwo/http/protocol/body_spec.h>
# include <riwo/http/protocol/v1/engine.h>
# include <riwo/http/protocol/v2/engine.h>
# include <riwo/http/transport/byte_stream.h>
# include <riwo/http/version.h>
#endif
#if RIWO_CONSUME_WEBSOCKET
# include <riwo/websocket.h>
#endif
#if RIWO_CONSUME_MSGBUS
# include <riwo/msgbus/options.h>
# include <riwo/msgbus.h>
# include <riwo/msgbus/backend/interface.h>
# include <riwo/msgbus/backend/local.h>
# include <riwo/msgbus/backend/udp.h>
#endif
#if RIWO_CONSUME_TOOLKIT
# include <riwo/toolkit.h>
# include <spdlog/spdlog.h>
#endif

#include <riwo/core/global.h>

#include <string_view>

int main()
{
	const std::string_view version = riwo::version_string();
	if(version.empty())
		return 1;

#if RIWO_CONSUME_CRYPTO
	if(riwo::crypto::sha256("abc").hex(false) !=
		"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")
		return 2;
#endif

#if RIWO_CONSUME_HTTP
	// Exercise exported protocol symbols from the HTTP component.
	riwo::http::method request_method(riwo::http::method::get);
	if(request_method.text() != "GET" or !request_method.is_safe())
		return 4;
	riwo::http::request_head head;
	head.method = request_method;
	head.scheme = "http";
	head.authority = "example.test";
	head.target = "/";
	auto encoded = riwo::http::v1::serialize_request_head(head,
		riwo::http::body_spec::empty(),
		riwo::http::protocol::v1_1);
	if(!encoded or encoded->wire.empty())
		return 6;
	riwo::http::v1::connection_engine engine({
		.role = riwo::http::protocol_role::client,
		.version = riwo::http::protocol::v1_1
	});
	if(!engine.submit(riwo::http::open_request_action{
		.stream = 1, .head = std::move(head),
		.body = riwo::http::body_spec::empty()
	}))
		return 7;
# if RIWO_HTTP_HTTP2_SUPPORT
	riwo::http::v2::connection_engine h2({.role = riwo::http::protocol_role::client});
	if(h2.selected_protocol() != riwo::http::protocol::v2)
		return 8;
# endif //RIWO_HTTP_HTTP2_SUPPORT
#endif

#if RIWO_CONSUME_WEBSOCKET
	riwo::websocket::stream_config websocket_config;
	if(websocket_config.max_message_size == 0)
		return 5;
#endif

#if RIWO_CONSUME_MSGBUS
	static_assert(RIWO_MSGBUS_SUPPORT);
	namespace rb = riwo::msgbus;
	asio::io_context io;
	asio::io_context callbacks;
	rb::message received;
	auto exchange = [&]() -> riwo::awaitable<bool> {
		rb::participant local(io, "installed");
		local.set_backend(rb::local::make_backend()).value();
		co_await local.open(riwo::use_awaitable);
		auto sub = co_await local.subscribe("status", {.executor = callbacks.get_executor()},
			[&](rb::message incoming) { received = std::move(incoming); }, riwo::use_awaitable);
		auto pub = local.publisher("status", {.delivery = rb::reliability::reliable}).value();
		const auto receipt = co_await pub.publish(std::string_view{"a\0b", 3}, riwo::use_awaitable);
		callbacks.poll();
		const rb::address status{"installed", "status"};
		const bool reliable_delivered = receipt.confirmed == rb::acknowledgement::subscribers_enqueued and
			received.id == receipt.id and received.source == status and received.text() == std::string_view{"a\0b", 3};
		co_await sub.close(riwo::use_awaitable);

		rb::set_domain(local);
		auto simple_sub = co_await rb::subscribe(status, {.executor = callbacks.get_executor()},
			[&](rb::message incoming) { received = std::move(incoming); }, riwo::use_awaitable);
		const auto simple_receipt = co_await rb::publish(status, "simple", riwo::use_awaitable);
		callbacks.restart();
		callbacks.poll();
		co_await simple_sub.close(riwo::use_awaitable);
		rb::unset_domain(status.domain);
		co_await local.close(riwo::use_awaitable);

		rb::domain udp(io, "installed");
		udp.set_backend(rb::udp::make_backend()).value();
		co_await udp.open(riwo::use_awaitable);
		rb::publisher unsupported;
		const auto reliable = unsupported.open(udp, "status", {.delivery = rb::reliability::reliable});
		co_await udp.close(riwo::use_awaitable);
		co_return reliable_delivered and simple_receipt.confirmed == rb::acknowledgement::backend_accepted and
			received.id == simple_receipt.id and received.source == status and received.text() == "simple" and
			not reliable and reliable.error() == rb::errc::qos_not_supported;
	};
	auto exchanged = asio::co_spawn(io, exchange(), riwo::use_future);
	io.run();
	if( not exchanged.get() )
		return 10;
#endif

#if RIWO_CONSUME_TOOLKIT
	// riwo.toolkit carries one compiled spdlog implementation.  Exercise a direct
	// imported symbol so shared-package tests verify the spdlog export/import
	// contract instead of only Riwo's logger wrapper.
	const auto original_level = spdlog::get_level();
	spdlog::set_level(spdlog::level::info);
	if(spdlog::get_level() != spdlog::level::info)
		return 3;
	spdlog::set_level(original_level);

	const auto parsed = riwo::toolkit::args_parser("installed consumer")
		.add_flag("--verbose", "verbose output", "verbose")
		.parsing({"consumer", "--verbose"});
	if(!parsed.contains("verbose"))
		return 11;

	riwo::toolkit::ini config;
	config.write("consumer/value", 42);
	const auto value = config.read("consumer/value");
	if(!value || value->to_int().value_or(0) != 42)
		return 12;

	const auto embedded = riwo::toolkit::args_parser("installed consumer")
		.add_group("--value", "value override", "value")
		.parse({"consumer", "--value=43"});
	const riwo::toolkit::config_field fields[] = {{
		.key = "consumer/value", .type = riwo::toolkit::config_type::integer, .option = "value",
	}};
	const auto resolved = riwo::toolkit::resolve_config(fields, {.file = &config, .options = &embedded.options});
	if(!resolved || std::get<int64_t>(resolved->at("consumer/value").value) != 43)
		return 14;
#endif

#if RIWO_CONSUME_SYSTEM
	riwo::system::library library("riwo-consumer-plugin");
	if(library.is_loaded())
		return 13;
#endif

	return 0;
}
