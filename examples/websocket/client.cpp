// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/core/cxx/exception.h>
#include <riwo/websocket.h>
#include <iostream>

namespace
{

namespace http = riwo::http;
namespace ws = riwo::websocket;

[[nodiscard]] http::protocol_requirement protocol_requirement(std::string_view value)
{
	if( value == "http1" )
		return http::protocol_requirement::v1;

#if RIWO_HTTP_HTTP2_SUPPORT
	if( value == "http2" )
		return http::protocol_requirement::v2;

#endif //RIWO_HTTP_HTTP2_SUPPORT
	riwo::invalid_argument::loc_throw (
		"protocol must be http1"
#if RIWO_HTTP_HTTP2_SUPPORT
		" or http2"
#endif //RIWO_HTTP_HTTP2_SUPPORT
	);
}

[[nodiscard]] std::string_view protocol_name(http::protocol value) noexcept
{
	switch(value)
	{
	case http::protocol::v1_0: return "HTTP/1.0 Upgrade";
	case http::protocol::v1_1: return "HTTP/1.1 Upgrade";

#if RIWO_HTTP_HTTP2_SUPPORT
	case http::protocol::v2: return "HTTP/2 Extended CONNECT";
#endif //RIWO_HTTP_HTTP2_SUPPORT
	}
	return "unknown";
}

} //namespace

int main(int argc, const char *argv[])
try
{
	const std::string endpoint = argc > 1 ?
		argv[1] : "ws://127.0.0.1:8085/echo";

	const std::string_view policy = argc > 2 ?
		argv[2] : "http1";

	riwo::io_context_t context;
	ws::client_config config;

	config.http.protocols.requirement = protocol_requirement(policy);
	ws::client client(context, config);

	ws::connect_request request;
	// docs:begin websocket.client.text-roundtrip
	request.endpoint = endpoint;
	request.subprotocols = {"riwo.echo.v1"};

#if RIWO_WEBSOCKET_ZLIB_SUPPORT
	request.extensions.emplace_back(ws::permessage_deflate_extension());
#endif //RIWO_WEBSOCKET_ZLIB_SUPPORT

	ws::open_diagnostics diagnostics;
	auto stream = client.open(std::move(request), diagnostics);

	stream.write_text("hello from websocket");
	auto response = stream.read<std::string>();
	// docs:end websocket.client.text-roundtrip

	std::cout << "Connected with "
		<< protocol_name(diagnostics.selected_protocol.value()) << '\n'
		<< "Subprotocol: " << stream.negotiated_subprotocol() << '\n'
		<< "Echo: " << response.body << '\n';

	const auto closed = stream.close (
		ws::close_frame(ws::close_code::normal_closure, "example complete")
	);
	std::cout << "Clean close: " << std::boolalpha << closed.clean << '\n';
	return 0;
}
catch(const std::exception &exception)
{
	std::cerr << "WebSocket client failed: " << exception.what() << '\n';
	return 1;
}
