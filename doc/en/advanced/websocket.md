# WebSocket session rules

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/websocket.md)

## Open and negotiate

| Choice | Application setup |
| --- | --- |
| HTTP/1.1 Upgrade | Connect to `ws://` or `wss://` with the default WebSocket carrier. Set subprotocol and extension offers on `connect_request`. |
| HTTP/2 Extended CONNECT | Compile both peers with HTTP/2 and explicitly require `v2` on the client. The peer must advertise Extended CONNECT. Riwo's dedicated server turns it on for HTTP/2. Enable it in the HTTP/2 server config when sharing a listener. |
| TLS and proxies | Configure trust through HTTP client policy. When testing loopback from a shell with proxy variables, use `no_proxy` or disable environment proxy selection in the client configuration. |
| Dedicated or shared listener | With the dedicated server choose explicit `accept` or registered handlers. Mixed HTTP routes use `websocket::upgrade` with an exchange. Use the async path for coroutine validators and selectors. |

Enable permessage-deflate in the build and offer it on both ends for compression. The received stream exposes negotiated parameters. `open_diagnostics` retains the endpoint and the handshake response and protocol when available. A rejected offer or proxy error can appear as an HTTP response. A failure before HTTP negotiation is diagnosed from the operation error.

[Client options](../../../riwo/websocket/client.h) · [Server options](../../../riwo/websocket/server.h) · [Echo examples](../../../examples/README.md#websocket)

## Keep reading while writing and closing

| Operation | Ownership and progress |
| --- | --- |
| `read`, `read_frame`, `consume` | Share one active read slot. Select complete messages, frames, or view-based chunks. Copy chunk data needed after its delivery scope. |
| `write_text`, `write_binary`, `write` | Serialize frame writes and queue messages within the configured budgets. Keep borrowed input through the operation and treat `write_queue_full` as backpressure. One read and one write can overlap. |
| `write_frame` | Supply the initial opcode and continuation sequence yourself. Coordinate other application writes with that sequence. |
| `wait_written` | Async wait observes the write prefix submitted when the wait is initiated. Observe its result separately from peer processing. |
| `ping`, `pong` | Keep an active read while using automatic keepalive so matching Pong and control callbacks can be processed. Set `ping_interval` to zero for manual control frames. The control payload limit is 125 bytes. |
| `close`, `wait_closed`, `shutdown` | Close initiates a handshake. `wait_closed` observes terminal state, and shutdown tears down the transport. Inspect `close_info::clean` and keep the executor alive through cleanup. |

The default limits are 16 MiB for a frame and 16 MiB for a message, 64 queued write operations and 64 MiB queued write payload, a five-second ping interval, and a five-second close timeout. Tune for actual message sizes, queue drain times, and inflated payload size. When a queue is full, reduce or pause production and observe pending writes before sending more. For an event loop with more than one thread, initiate and complete the operations that use one stream through the same strand.

When a read loop overlaps application close, prefer the async close operation and let the existing read and close settle. Synchronous close can reject an actively read or written stream. Keep stream state and any captured input buffers alive until their respective operations complete.

[Stream config](../../../riwo/websocket/types.h) · [Write and close flow](../detail/websocket.md) · [Executor rules](io-model.md)

## Run an echo exchange with bounded opening retry

Start the shipped `server 8085 http1` and link this program against `Riwo::websocket`. The client requests the server's `riwo.echo.v1` subprotocol and allows up to two opens. With the server ready it prints `echo with retry` and completes the close. To see the failure report, run it with an unused loopback port passed as the endpoint.

~~~cpp
#include <riwo/websocket.h>
#include <chrono>
#include <iostream>
#include <string>

using namespace std::chrono_literals;

riwo::awaitable<int> run_echo(asio::io_context &io, std::string endpoint)
{
    namespace ws = riwo::websocket;
    ws::client_config config;
    config.http.proxy.use_environment = false;
    config.handshake_timeout = 2s;
    ws::client client(io, config);

    ws::connect_request request;
    request.endpoint = endpoint;
    request.subprotocols = {"riwo.echo.v1"};

    ws::retry_open_options policy;
    policy.max_attempts = 2;
    policy.initial_delay = 50ms;
    policy.jitter = 0.0;
    auto [error, opened] = co_await ws::retry_open(
        client, std::move(request), policy, asio::as_tuple(riwo::use_awaitable)
    );
    if (error) {
        std::cerr << "Open failed after " << opened.attempts
                  << " attempt(s): " << error.message() << '\n';
        co_return 1;
    }

    co_await opened.stream.write_text("echo with retry", riwo::use_awaitable);
    auto message = co_await opened.stream.read<std::string>(riwo::use_awaitable);
    std::cout << message.body << '\n';

    const auto closed = co_await opened.stream.close(riwo::use_awaitable);
    co_return closed.clean ? 0 : 2;
}

int main(int argc, const char *argv[])
try {
    asio::io_context io;
    auto done = asio::co_spawn(io,
        run_echo(io, argc > 1 ? argv[1] : "ws://127.0.0.1:8085/echo"),
        riwo::use_future
    );
    io.run();
    return done.get();
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 3;
}
~~~

`retry_open` defaults to a 500 ms initial delay with exponential growth, a cap, and jitter. The default decider retries selected network errors and HTTP 408, 429, and 5xx. Other policy or validation failures are surfaced. Zero max attempts means unbounded. Use a finite attempt limit and a handshake timeout for a bounded opening policy. A request factory can refresh offers or request credentials for the next attempt. Use the observer for attempt and wait diagnostics.

Recovery after a successful open and later disconnection is a separate application operation. After observing the terminal result, open a new stream, restore authentication or subscriptions, and decide which messages may be resent based on the application's acknowledgements.

[Retry options](../../../riwo/websocket/retry.h) · [Opening recovery cases](../../../test/functional/websocket/reliability.cpp)

## Share an HTTP listener

A single HTTP route can serve a normal response and accept an Upgrade. Use `is_upgrade_request` for dispatch and `upgrade` for validation and channel adoption. When the handshake succeeds, the coroutine owns the WebSocket stream and continues on that stream.

~~~mermaid
sequenceDiagram
    participant C as Client
    participant H as HTTP route
    participant W as WebSocket stream
    C->>H: Ordinary GET
    H-->>C: 200 ready
    C->>H: GET with Upgrade
    H->>W: Validate and adopt
    W-->>C: Switch protocols and exchange messages
~~~

Build this program as `shared_listener` linked to `Riwo::websocket`. Start it in place of the dedicated echo server. An ordinary request to `http://127.0.0.1:8085/echo` prints `ready`. The retry client above opens `ws://127.0.0.1:8085/echo` on the same listener and still receives `echo with retry`. Omit `riwo.echo.v1` from the client offer to exercise handshake rejection.

~~~cpp
#include <riwo/websocket.h>
#include <iostream>
#include <string>

namespace http = riwo::http;
namespace ws = riwo::websocket;

riwo::awaitable<void> handle(http::server_exchange &exchange)
{
    if (!ws::is_upgrade_request(exchange)) {
        co_await exchange.respond("ready\n", riwo::use_awaitable);
        co_return;
    }

    ws::upgrade_options options;
    options.supported_subprotocols = {"riwo.echo.v1"};
    options.require_subprotocol = true;
    auto [failure, accepted] = co_await ws::upgrade(exchange, std::move(options),
        asio::as_tuple(riwo::use_awaitable));
    if (failure) {
        std::cerr << "Upgrade: " << failure.message() << '\n';
        co_return;
    }

    for (;;) {
        auto [error, message] = co_await accepted.stream.read<std::string>(
            asio::as_tuple(riwo::use_awaitable));
        if (error)
            co_return;
        if (message.type == ws::message_type::text)
            co_await accepted.stream.write_text(message.body, riwo::use_awaitable);
        else
            co_await accepted.stream.write_binary(riwo::buffer(message.body), riwo::use_awaitable);
    }
}

int main(int argc, const char *argv[])
try {
    const auto port = static_cast<std::uint16_t>(argc > 1 ? std::stoul(argv[1]) : 8085);
    riwo::io_context_t io;
    http::server_config config;
    config.protocols.requirement = http::protocol_requirement::v1;
    http::server service(io, config);
    service.bind({riwo::ip_type::v4, port})
        .on_request<http::method::get>("/echo", handle)
        .start();
    io.run();
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
~~~

Configure `request_validator` or `origin_validator` for deployment-specific request policy. Use the async variants with async `upgrade` if the policy itself suspends. For a shared HTTP/2 listener, enable `config.v2.enable_extended_connect` in your HTTP server config, register a `CONNECT` handler for the WebSocket path, and use a client explicitly selecting HTTP/2. An HTTP/1-only build can run the full example above.

## Consume large messages and bound writes

Use `consume` when each incoming message contains more data than you want to hold in one message object. Its callback sees a `message_chunk` with a borrowed buffer, offset, and first/last flags. The operation completes with the full `message_info`. Copy the chunk into owned storage before handing it to asynchronous downstream work. Keep parsing or copying in the callback short because it also advances the stream's read path.

Keep a read operation active while producers send. Set `max_queued_write_bytes` together with `max_queued_write_operations`, so both large messages and a burst of small ones have a limit. On queue saturation, suspend application producers until earlier writes finish. An async `wait_written` provides a barrier for the already-submitted prefix. Use an application-level response or acknowledgment to confirm peer processing.

For permessage-deflate, build zlib support at both endpoints, offer the extension from the client, and include it in the server's supported extensions. Inspect the negotiated extension after opening before requesting compression on every write. Automatic mode also uses `stream_config.compression`, including the message-size threshold and text/binary switches. Keep a meaningful receive message limit even if wire data is compressed.

[Upgrade and policy API](../../../riwo/websocket/server.h) · [Streaming API](../../../riwo/websocket/stream.h) · [Shared listener and negotiation tests](../../../test/functional/websocket/client_server.cpp) · [Compression build options](build.md)
