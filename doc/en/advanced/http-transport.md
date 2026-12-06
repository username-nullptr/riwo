# Custom HTTP transport and offline protocol engines

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/http-transport.md)

## Choose the integration point

| Existing application component | Riwo entry point | Work Riwo handles |
| --- | --- | --- |
| Own dialer, in-memory connection, or tunneled byte stream | Inject `basic_transport_connector` into `basic_client` | Sessions, request and reply streaming, and the client pool |
| Own listener or accepted streams | Pass `basic_acceptor_wrap` to `basic_server` | Session selection, exchanges, routing, and body handling |
| Own all I/O and drive wire protocol frames directly | Use a protocol `connection_engine` | Parsing, framing, actions, and protocol events |

## Plug a byte stream into the client

~~~mermaid
sequenceDiagram
    participant C as HTTP client
    participant D as Custom connector
    participant B as Byte stream
    C->>D: connect with target and policies
    D-->>C: Stream, protocol, and retained input
    C->>B: Write request bytes
    C->>B: Read reply bytes
    B-->>C: Bytes or terminal error
~~~

1. Implement `get_executor`, `read_some`, `write`, `close`, `cancel`, and `is_open`. The required async signatures are checked by `concepts::byte_stream_model`. Write receives a buffer that must remain valid until completion. Report counts and errors from the underlying transport and settle each outstanding handler once when closing or cancelling.
2. Return `make_byte_stream(stream)` in the connector's negotiated result. Set the protocol selected by the carrier and supply transport metadata and initial input where needed. Hand over prefetched bytes exactly once. Keep the buffers and any shared connection state alive for pending callbacks.
3. Run the example executable `transport`. It sends a GET through a scripted in-memory carrier. Look for `served without a socket` and the `Captured request` block. That block should contain the request line and Host for `memory.example`. Use the async client APIs with this example. Sync support requires the corresponding connector and stream operations.

The connector receives endpoint, proxy, protocol, TLS, bind, and timeout choices in `connect_request`. A custom connector owns the actual negotiation. Match the advertised protocol and metadata to the connection you established, and decide how the custom path handles the supplied policies. For instance, an in-memory test can explicitly select HTTP/1.1, while a TLS carrier should report the actual TLS and ALPN result.

[Byte-stream contract](../../../riwo/http/transport/byte_stream.h) · [Connector contract](../../../riwo/http/transport/connector.h) · [Negotiated result](../../../riwo/http/transport/negotiated_transport.h) · [Transport example](../../../examples/http/transport.cpp)

## Supply an acceptor

The server wraps a listener via `basic_acceptor_wrap`. Return an accepted socket or a negotiated transport through its accept handler. A transport may include already-read bytes. Coordinate `cancel` with the listener so stopping the server releases outstanding accept work. Keep the acceptor's executor running until that completion settles.

Run `server_acceptor 8086` and request `http://127.0.0.1:8086/`. The listener logs `Accepted` with the peer endpoint and the client receives `Hello from a custom acceptor`. Start with this tracing acceptor when integrating a different listener. The HTTP handler stays the same while the socket or byte stream comes from the surrounding service.

[Acceptor wrapper](../../../riwo/http/server/acceptor_wrap.h) · [Acceptor example](../../../examples/http/server_acceptor.cpp)

## Check TLS and proxy selection

Build with `RIWO_OPENSSL_SUPPORT=ON` and prepare a PEM certificate and key for `localhost`. Start `https_server server.pem server-key.pem 8443 http1` and run the following command with the test CA that signed the server certificate. The body should be `Hello over TLS`.

~~~sh
curl --noproxy "*" --cacert ca.pem https://localhost:8443/
~~~

In a Riwo client, set `client_config.tls.certificate_authority_file` if your CA needs to be supplied explicitly. Keep peer verification enabled and use the hostname on the certificate. If both peers have HTTP/2 and ALPN enabled, run the server with `auto` for negotiation or require `v2` on both peers when the application needs HTTP/2. Check `selected_protocol()` on the reply or exchange to verify the result.

| Proxy configuration | How to exercise it |
| --- | --- |
| Environment proxy | Leave `use_environment` enabled. Use `NO_PROXY` for direct hosts and choose the scheme-specific environment variable for your target. |
| Explicit proxy for one request | Supply `proxy_policy.forward_proxy` via `request.set_proxy`. Use `proxy_policy.no_proxy` for explicit-config exceptions. An environment `NO_PROXY` entry only bypasses a proxy selected from the environment. |
| HTTP or SOCKS5 carrier | Run `proxy_client TARGET_URL PROXY_URL` with an existing test proxy. Plain HTTP can use absolute-form forwarding. HTTPS through an HTTP proxy tunnels with CONNECT before TLS. Select SOCKS5 with a `socks5://` URL or the explicit proxy type. |

An HTTP target reached through a local forward proxy can be the same `/hello/Proxy` route from the HTTP example. The proxy client prints the final status and body. A failed connection or certificate verification follows the operation's error path. A response sent by a reachable HTTP proxy can carry a non-success HTTP status.

[TLS server example](../../../examples/http/https_server.cpp) · [Proxy client example](../../../examples/http/proxy_client.cpp) · [TLS and proxy policies](../../../riwo/http/transport/connect_options.h) · [Build capabilities](build.md)

## Drive an offline engine by bytes

Run `protocol` to pass output bytes between client and server engines without opening a socket. It prints transferred byte counts and status 200 for HTTP/1.1, and a second result for HTTP/2 when built with that feature.

| Driver step | What to do |
| --- | --- |
| Submit | Build an `open_request_action` or `send_response_action` with the logical stream token. Check the result from `submit`. |
| Feed input | Call `ingest` with available bytes and consume exactly the count in `ingest_result`. Keep any unread suffix across pauses or partial input. A body event can borrow the input buffer, so copy it if retaining it after the callback. |
| Drain output | Call `produce` when the engine wants to write. Forward only the produced bytes and preserve any suffix that the destination has yet to accept. Check further progress after the next read, submission, or output drain. |
| Finish | Call `finish_input` at carrier EOF. Process its events and any remaining output. A temporary zero count means the driver needs another source of progress. |

For a driver with bounded buffers, use `event_flow::pause` while the application cannot accept more data and resume feeding from the reported consumed offset. When debugging framing, replay the same input with different read boundaries and compare request heads, body bytes, and end-of-stream events.

[Offline example](../../../examples/http/protocol.cpp) · [Engine API](../../../riwo/http/protocol/engine.h) · [Event and action types](../../../riwo/http/protocol/event.h) · [HTTP layer design](../detail/http.md)
