`client_config` separates settings that apply to every WebSocket open from per-connection settings in `connect_request`. The diagnostics overload reports the final handshake response when the server returns one.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/websocket/client.h>` and link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Declarations <a name="declarations"></a>

This page covers the client configuration, per-connection request values, handshake diagnostics and client reuse behavior.

## Client configuration <a name="client-config"></a>

Configure the WebSocket stream and HTTP client before opening a connection. Pass connection-specific values in a `connect_request`.

### `riwo::websocket::client_config` <a name="client-config-type"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.client-config -->

Collects default stream, HTTP, and handshake settings for client opens.

#### `riwo::websocket::client_config::stream` <a name="client-config-stream"></a>

<!-- signature:riwo.websocket.client-config.stream -->

Supplies stream defaults when the connect request has no stream override.

#### `riwo::websocket::client_config::http` <a name="client-config-http"></a>

<!-- signature:riwo.websocket.client-config.http -->

Configures the client's underlying HTTP transport, including proxy, TLS, pooling, and cookies.

#### `riwo::websocket::client_config::handshake_timeout` <a name="client-config-handshake-timeout"></a>

<!-- signature:riwo.websocket.client-config.handshake-timeout -->

`stream` supplies the default stream limits and compression settings. `http` configures the underlying HTTP client, including its TLS policy, proxy, connection pool, cookies and timeouts. The handshake timeout defaults to 30 seconds and bounds connection setup, pool wait and response-header wait. A positive `connect_request::handshake_timeout` overrides the client value for that open. Configure the client before starting concurrent opens.

Construct a client with a configuration or with an executor and configuration. The client is move-only. `get_executor()` returns its executor. `http_client()` exposes the underlying HTTP client by reference, and `cookie_store()` returns that client's active cookie jar. Keep the client alive while opens are pending. `cancel()` cancels outstanding opens and `pending_open_count()` reports their number.

`connect_request` is an owning value. Its endpoint, headers, offered subprotocols and extensions are copied or moved into the operation. Request-level `stream_options` replaces the client's default stream configuration for that connection. Its redirect limit defaults to zero, independent of the HTTP client's redirect setting. Set `allow_insecure_redirects` to permit a `wss` to `ws` redirect.

#### `riwo::websocket::connect_request::endpoint` <a name="connect-request-endpoint"></a>

<!-- signature:riwo.websocket.connect-request.endpoint -->

Owns the destination URL for this handshake.

#### `riwo::websocket::connect_request::headers` <a name="connect-request-headers"></a>

<!-- signature:riwo.websocket.connect-request.headers -->

Additional HTTP fields to send with this opening handshake.

#### `riwo::websocket::connect_request::stream_options` <a name="connect-request-stream-options"></a>

<!-- signature:riwo.websocket.connect-request.stream-options -->

Replaces the client's default stream configuration for this connection when set.

#### `riwo::websocket::connect_request::handshake_timeout` <a name="connect-request-handshake-timeout"></a>

<!-- signature:riwo.websocket.connect-request.handshake-timeout -->

A positive value overrides the client's default handshake timeout for this request.

#### `riwo::websocket::connect_request::subprotocols` <a name="connect-request-subprotocols"></a>

<!-- signature:riwo.websocket.connect-request.subprotocols -->

Subprotocol names to offer to the server.

#### `riwo::websocket::connect_request::extensions` <a name="connect-request-extensions"></a>

<!-- signature:riwo.websocket.connect-request.extensions -->

Extension offers and parameters sent during negotiation.

#### `riwo::websocket::connect_request::max_redirects` <a name="connect-request-max-redirects"></a>

<!-- signature:riwo.websocket.connect-request.max-redirects -->

Maximum redirects followed for this opening attempt. Zero disallows redirects.

#### `riwo::websocket::connect_request::allow_insecure_redirects` <a name="connect-request-allow-insecure-redirects"></a>

<!-- signature:riwo.websocket.connect-request.allow-insecure-redirects -->

Permits redirects from `wss` to `ws` when redirect following is enabled.

## Open diagnostics <a name="diagnostics"></a>

#### `riwo::websocket::basic_open_diagnostics` <a name="open-diagnostics"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.open-diagnostics -->

Owns outputs from one handshake attempt. Pass a distinct instance to each concurrent open.

#### `riwo::websocket::basic_open_diagnostics::endpoint` <a name="open-diagnostics-endpoint"></a>

<!-- signature:riwo.websocket.open-diagnostics.endpoint -->

Starts at the requested URL and records the final endpoint when a non-redirect response is received.

#### `riwo::websocket::basic_open_diagnostics::response` <a name="open-diagnostics-response"></a>

<!-- signature:riwo.websocket.open-diagnostics.response -->

Holds the final HTTP response head when available, including a rejection response.

#### `riwo::websocket::basic_open_diagnostics::selected_protocol` <a name="open-diagnostics-selected-protocol"></a>

<!-- signature:riwo.websocket.open-diagnostics.selected-protocol -->

Records the HTTP version used for the handshake when response diagnostics are available.

#### `riwo::websocket::open_diagnostics` <a name="open-diagnostics-alias"></a>

<!-- signature:riwo.websocket.open-diagnostics.alias -->

Pass a diagnostics object to an `open()` overload when the application needs to inspect a failed handshake. The library clears `response` and `selected_protocol` when opening begins. `endpoint` starts as the requested URL and is updated to the endpoint for the final non-redirect response. `response` contains that HTTP response head, including a rejection status and headers. `selected_protocol` contains the HTTP transport version selected for the handshake. If the operation fails before receiving a response head, `response` and `selected_protocol` remain empty.

The diagnostics object is caller-owned and passed by reference. Keep it alive and avoid concurrent access until asynchronous completion. It owns the URL and optional response values it records. `open_diagnostics` names the default-executor specialization.

### `basic_client::open(url, diagnostics, token)` <a name="open-url-diagnostics"></a>

`<riwo/websocket/client.h>`

#### `riwo::websocket::basic_client::open` <a name="client-open-url-diagnostics"></a>

<!-- signature:riwo.websocket.client.open-url-diagnostics -->

[`riwo::websocket::basic_client::open`](client-api.md#client-open)

Use this overload when only the endpoint and diagnostics are needed. Construct a `connect_request` instead when the handshake needs custom headers, a subprotocol or extension offer, stream options, or a redirect policy. The operation reports failures through the completion token. The default token blocks and throws `riwo::system_error`; `riwo::use_awaitable` returns the operation result from a Riwo coroutine.

The overload taking both `connect_request` and diagnostics provides the same reporting for a fully configured request. The overloads without diagnostics do not retain handshake response data after completion.

```cpp
#include <riwo/websocket/client.h>
#include <iostream>

int main()
{
	riwo::url endpoint {"ws://127.0.0.1:8080/"};
	riwo::websocket::client client;
	riwo::websocket::open_diagnostics diagnostics;
	riwo::error_code error;
	auto stream = client.open(endpoint, diagnostics, error);
	if( error )
	{
		if( diagnostics.response )
			std::cerr << diagnostics.response->status.code() << '\n';
	}
}
```

For asynchronous calls, use one diagnostics object per concurrent open. The caller must not read or mutate it until the completion handler runs.

## Behavior <a name="behavior"></a>

Choose `client_config` for defaults shared by opens and `connect_request` for settings that apply to one connection. The HTTP client can be shared explicitly when HTTP and WebSocket operations need the same executor, pool, proxy, TLS settings or cookies. A successful open transfers channel ownership to the returned stream, which must remain alive through its read, write and close operations.

## Reuse an HTTP client <a name="reuse-http-client"></a>

The free `websocket::open(http_client, request)` overloads use the supplied HTTP client's executor, pool, proxy, TLS settings and cookie jar. Keep that HTTP client alive until open completes. Use this form when HTTP requests and WebSocket handshakes should share configuration or cookies. A `basic_client` owns its underlying HTTP client unless it is constructed from an HTTP client, in which case it takes that client by move.

On success, `open()` returns the connected WebSocket stream. It owns the channel after the HTTP exchange is upgraded. Keep the stream alive for reads, writes and the close handshake. Failed opens return the configured stream result with an error through the selected completion token.

## Errors <a name="errors"></a>

Connection setup, handshake rejection, timeout, transport and protocol failures are reported through the selected completion token. The default token blocks and throws `riwo::system_error`; an `error_code` token reports the failure without throwing, and awaitable or callback tokens deliver it asynchronously. When a response head was received, diagnostics retain the final endpoint and HTTP response so the application can inspect a rejection status. Keep the diagnostics object alive and exclusive to that open until completion.

## Members, overloads, and values <a name="member-reference"></a>

### `connect_request` <a name="members-client-config-connect-request"></a>

#### `riwo::websocket::connect_request::connect_request` <a name="connect-request-default"></a>

<!-- signature:riwo.websocket.connect-request.default -->

Creates an empty request. Set endpoint before opening a connection.

#### `riwo::websocket::connect_request::connect_request` <a name="connect-request-endpoint-constructor"></a>

<!-- signature:riwo.websocket.connect-request.endpoint-constructor -->

Moves endpoint_value into the request. Other fields keep their defaults.

### `basic_open_diagnostics` <a name="members-client-config-basic-open-diagnostics"></a>

#### `riwo::websocket::basic_open_diagnostics::executor_type` <a name="open-diagnostics-executor-type"></a>

<!-- signature:riwo.websocket.open-diagnostics.executor-type -->

Names the executor template argument of this diagnostics type.

#### `riwo::websocket::basic_open_diagnostics::executor_t` <a name="open-diagnostics-executor-t"></a>

<!-- signature:riwo.websocket.open-diagnostics.executor-t -->

Alias for executor_type.

### Free functions and constants <a name="members-client-config-websocket"></a>

#### `riwo::websocket::open` <a name="open-http-request"></a>

<!-- signature:riwo.websocket.open.http-request -->

Opens a configured request using the supplied HTTP client and yields the stream. Keep the HTTP client alive through completion.

#### `riwo::websocket::open` <a name="open-http-request-diagnostics"></a>

<!-- signature:riwo.websocket.open.http-request-diagnostics -->

Opens a configured request and retains handshake diagnostics. Keep the client and one exclusive diagnostics object alive through completion.

#### `riwo::websocket::open` <a name="open-http-endpoint"></a>

<!-- signature:riwo.websocket.open.http-endpoint -->

Opens a default request for endpoint using the supplied HTTP client.

#### `riwo::websocket::open` <a name="open-http-endpoint-diagnostics"></a>

<!-- signature:riwo.websocket.open.http-endpoint-diagnostics -->

Opens a default request for endpoint and writes any available handshake response into diagnostics.

## Related pages <a name="related"></a>

- [`riwo::websocket::basic_client`](client-api.md#client)
- [`riwo::websocket::connect_request`](client-api.md#connect-request)
- [WebSocket connection retry](retry-api.md)
- [WebSocket stream messages, frames and close](stream-api.md)
- [HTTP cookies and cookie jar](../http/cookies-api.md)
