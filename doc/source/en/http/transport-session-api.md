## Overview {#overview}

The HTTP transport and session interfaces connect protocol handling to sockets or custom transports. Most applications use `basic_client` and `basic_server`; implement these abstractions when integrating a custom connection layer.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/transport/connector.h>` for connectors and negotiated transports. Session abstractions are declared by `<riwo/http/session.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

## Declarations {#declarations}

The following entries describe connection policies, transport connectors, negotiated transports, and sessions.

## Client transport {#client-transport}

### `riwo::http::connect_request` {#connect-request}

{{signature:riwo.http.connect-request}}

Describes a connection attempt with scheme, host, port, protocol policy, proxy and TLS policies, deadline, and optional local bind address. The default connection deadline is 30 seconds. A custom connector receives this value by value, so it may retain it for the asynchronous attempt.

### Proxy and TLS policy {#connection-policies}

### `riwo::http::proxy_type` {#proxy-type}

{{signature:riwo.http.proxy-type}}

Select `automatic`, `http`, or `socks5` for a forward proxy. `automatic` lets the connector infer the proxy protocol from its URL.

### `riwo::http::proxy_policy` {#proxy-policy}

{{signature:riwo.http.proxy-policy}}

Controls the explicit forward proxy, environment-based discovery, exclusions and optional credentials. Environment discovery is enabled by default. The policy is copied into a connection request.

### `riwo::http::tls_policy` {#tls-policy}

{{signature:riwo.http.tls-policy}}

Selects an optional certificate authority file and controls peer verification. Verification defaults to true. Turning it off removes authentication of the peer's certificate.

### `riwo::http::basic_transport_connector` {#transport-connector}

{{signature:riwo.http.transport-connector}}

Implement this interface to provide a custom transport to `basic_client`. `connect()` completes with a `basic_negotiated_transport`. `connect_sync()` is the optional synchronous path and may return an error when unsupported. `cancel()` cancels pending connection work. The connector owns its executor association, and its returned stream must use the executor specialization requested by the client.

### `basic_transport_connector::connect()` {#connector-connect}

{{signature:riwo.http.transport-connector.connect}}

Consumes a request and completion handler. On success, the handler receives a stream, selected HTTP protocol, metadata, and any bytes already read beyond the transport handshake. On failure, inspect the error before accessing the result.

### `basic_negotiated_transport` {#negotiated-transport}

{{signature:riwo.http.negotiated-transport}}

Carries the byte stream and selected HTTP protocol together with transport metadata and prefetched input. Preserve `initial_input` when handing a connection to the protocol session because it may contain the first HTTP bytes.

### `transport_connector` {#transport-connector-alias}

{{signature:riwo.http.transport-connector.alias}}

The default-executor specialization of `basic_transport_connector`.

## Sessions {#sessions}

### `riwo::http::client_session` {#client-session}

{{signature:riwo.http.client-session}}

Represents a client-side protocol session that can open request streams. HTTP/1 typically has capacity for one active exchange, while multiplexed protocols can expose more capacity. `try_reserve_stream()` reserves capacity before opening, and `release_stream(reusable)` returns it after the response boundary is known. `graceful_shutdown()` begins draining the session.

### `riwo::http::client_session::open()` {#client-session-open}

{{signature:riwo.http.client-session.open}}

Opens a stream for the request head and body framing. The completion handler receives a `session_stream` on success. `basic_client` manages sessions and calls reservation/release hooks around exchanges, so application code usually does not call this method directly.

### `riwo::http::session_stream` {#session-stream}

{{signature:riwo.http.session-stream}}

Represents one exchange on a protocol session. It exposes the parsed request, inbound and outbound body state, response operations, informational responses, and optional duplex upgrade. `reusable()` and `delivery()` report whether the protocol can reuse the stream and how the request was delivered. Call `cancel()` to abort this exchange.

### `basic_client_exchange` {#client-exchange}

{{signature:riwo.http.client-exchange}}

`basic_client::open()` returns an exchange when the application needs direct streaming or a duplex protocol upgrade. Write the request through `request_body()`, call `wait_reply()` for the response head, and read from `reply_body()`. `release_duplex()` transfers the protocol-neutral bidirectional channel after a successful upgrade. Cancel an unfinished exchange with `cancel()`.

## Errors {#errors}

Connection and session operations report resolver, proxy, TLS, transport, protocol negotiation, and cancellation errors through their completion token.

## Related pages {#related}

- {{page:api.http.client}}
- {{page:api.http.body}}
- {{page:http.example.transport}}
- {{page:api.websocket.server}}
