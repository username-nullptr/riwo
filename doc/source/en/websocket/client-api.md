Use a `connect_request` to describe a client handshake and a `stream` to exchange messages after it succeeds.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/websocket/client.h>` and link the installed WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Declarations <a name="declarations"></a>

### `riwo::websocket::connect_request` <a name="connect-request"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.connect-request -->

Sets the destination in `endpoint`. `subprotocols` lists the protocols to offer. Additional headers, extensions, stream options and a handshake timeout can be set per request. `max_redirects` defaults to zero and `allow_insecure_redirects` defaults to `false`.

### `riwo::websocket::basic_client` <a name="client"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.client -->

The `basic_client` class opens WebSocket connections. `client` uses `asio::any_io_executor`. Pass an I/O context to the constructor to choose its executor. `pending_open_count()` reports outstanding opens. `cancel()` cancels pending open operations.

### `riwo::websocket::basic_client::open` <a name="client-open"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.client.open -->

Opens `request.endpoint` and records the HTTP response head and selected protocol in `diagnostics` when available. Keep `diagnostics` alive through asynchronous completion. On success, the result is a stream associated with the client's executor. Other overloads accept a URL or omit diagnostics.

### `riwo::websocket::basic_stream` <a name="stream"></a>

`<riwo/websocket/stream.h>`

<!-- signature:riwo.websocket.stream -->

The `basic_stream` class reads and writes WebSocket messages. `stream` is its default executor specialization. `write_text()` sends a text message. `read<std::string>()` reads one complete message and returns its `type` and `body`. `read_frame()` exposes an individual data frame. `close()` initiates a close handshake and supplies `close_info` on completion.

### `riwo::websocket::client` <a name="client-alias"></a>

<!-- signature:riwo.websocket.client.alias -->

Use this spelling for the default specialization of [`riwo::websocket::basic_client`](client-api.md#client).

### `riwo::websocket::stream` <a name="stream-alias"></a>

<!-- signature:riwo.websocket.stream.alias -->

Use this spelling for the default specialization of [`riwo::websocket::basic_stream`](client-api.md#stream).

## Behavior <a name="behavior"></a>

Open the client's endpoint with an offer for `riwo.echo.v1` and write the message after `open()` succeeds. When several threads run the executor, use a single strand for calls and handlers that access the same stream. One read-side and one write-side operation may overlap.

<!-- snippet:websocket.client.text-roundtrip -->
[`examples/websocket/client.cpp`](../../../../examples/websocket/client.cpp)
<!-- /snippet -->

## Errors <a name="errors"></a>

The default redirect budget of zero causes a redirect response to complete with `errc::redirect_limit_exceeded`. When redirects are enabled, a `wss` to `ws` downgrade requires `allow_insecure_redirects`. Otherwise it reports `errc::insecure_redirect`. Writing text to an unopened stream reports `errc::not_open`.

## Members, overloads, and values <a name="member-reference"></a>

### `basic_client` <a name="members-client-basic-client"></a>

#### `riwo::websocket::basic_client::executor_type` <a name="client-executor-type"></a>

<!-- signature:riwo.websocket.client.executor-type -->

Executor template argument for the client and its returned streams.

#### `riwo::websocket::basic_client::executor_t` <a name="client-executor-t"></a>

<!-- signature:riwo.websocket.client.executor-t -->

Alias for executor_type.

#### `riwo::websocket::basic_client::config_t` <a name="client-config-t"></a>

<!-- signature:riwo.websocket.client.config-t -->

Alias for client_config, used by constructors and config().

#### `riwo::websocket::basic_client::stream_t` <a name="client-stream-t"></a>

<!-- signature:riwo.websocket.client.stream-t -->

WebSocket stream specialization using the client executor type.

#### `riwo::websocket::basic_client::connect_request_t` <a name="client-connect-request-t"></a>

<!-- signature:riwo.websocket.client.connect-request-t -->

Alias for the owning connect_request value.

#### `riwo::websocket::basic_client::http_client_t` <a name="client-http-client-t"></a>

<!-- signature:riwo.websocket.client.http-client-t -->

HTTP client specialization using the client executor type.

#### `riwo::websocket::basic_client::diagnostics_t` <a name="client-diagnostics-t"></a>

<!-- signature:riwo.websocket.client.diagnostics-t -->

Diagnostics specialization compatible with this client.

#### `riwo::websocket::basic_client::open_token_v` <a name="client-open-token-v"></a>

<!-- signature:riwo.websocket.client.open-token-v -->

Tests whether Token supports error_code and stream_t completion, including supported timeout wrappers. Detached completion is excluded because open returns a stream.

#### `riwo::websocket::basic_client::pending_open_count` <a name="client-pending-open-count"></a>

<!-- signature:riwo.websocket.client.pending-open-count -->

Returns an atomic snapshot of outstanding managed opens. It can change as operations start or finish.

#### `riwo::websocket::basic_client::config` <a name="client-config"></a>

<!-- signature:riwo.websocket.client.config -->

Returns a copy of the WebSocket configuration supplied at construction.

#### `riwo::websocket::basic_client::cookie_store` <a name="client-cookie-store"></a>

<!-- signature:riwo.websocket.client.cookie-store -->

Returns shared ownership of the cookie jar currently installed on the underlying HTTP client, if any.

#### `riwo::websocket::basic_client::get_executor` <a name="client-get-executor"></a>

<!-- signature:riwo.websocket.client.get-executor -->

Returns the client's executor by value. A successful open uses that executor for its stream.

#### `riwo::websocket::basic_client::cancel` <a name="client-cancel"></a>

<!-- signature:riwo.websocket.client.cancel -->

Requests cancellation of pending opens managed by this client and returns *this. It does not close previously opened streams or affect free open() operations.

#### `riwo::websocket::basic_client::basic_client` <a name="client-default"></a>

<!-- signature:riwo.websocket.client.default -->

Uses the current Riwo executor and default configuration. Available when the default executor is compatible with executor_type.

#### `riwo::websocket::basic_client::basic_client` <a name="client-constructor-config"></a>

<!-- signature:riwo.websocket.client.constructor-config -->

Uses the current Riwo executor and moves the supplied configuration into the client.

#### `riwo::websocket::basic_client::basic_client` <a name="client-constructor-executor"></a>

<!-- signature:riwo.websocket.client.constructor-executor -->

Uses the compatible executor or execution context supplied by the caller, with optional client defaults.

#### `riwo::websocket::basic_client::basic_client` <a name="client-constructor-http-client"></a>

<!-- signature:riwo.websocket.client.constructor-http-client -->

Takes ownership of an existing HTTP client. Opens use that client's executor, connection pool and cookie configuration.

#### `riwo::websocket::basic_client::basic_client` <a name="client-move-constructor"></a>

<!-- signature:riwo.websocket.client.move-constructor -->

Transfers client state, including managed opens, to the destination. The source is reset with default settings on the same executor.

#### `riwo::websocket::basic_client::operator =` <a name="client-move-assignment"></a>

<!-- signature:riwo.websocket.client.move-assignment -->

Replaces the destination state with the source state and returns *this. The source is reset with default settings on the same executor.

#### `riwo::websocket::basic_client::~basic_client` <a name="client-destructor"></a>

<!-- signature:riwo.websocket.client.destructor -->

Releases the client's state. Keep the client and any borrowed diagnostics alive until outstanding opens complete.

#### `riwo::websocket::basic_client::open` <a name="client-open-request"></a>

<!-- signature:riwo.websocket.client.open-request -->

Opens a configured request and yields the connected stream. Handshake diagnostics are not retained for the caller.

#### `riwo::websocket::basic_client::open` <a name="client-open-endpoint"></a>

<!-- signature:riwo.websocket.client.open-endpoint -->

Builds a default request for endpoint, then opens it. Use a connect_request to supply per-connection options.

#### `riwo::websocket::basic_client::http_client` <a name="client-http-client-const"></a>

<!-- signature:riwo.websocket.client.http-client-const -->

Returns read-only access to the underlying HTTP client. The reference is tied to the owning client state.

#### `riwo::websocket::basic_client::http_client` <a name="client-http-client-mutable"></a>

<!-- signature:riwo.websocket.client.http-client-mutable -->

Returns mutable access to the underlying HTTP client. Apply configuration changes before starting concurrent opens.

## Related pages <a name="related"></a>

- [Build a WebSocket echo client](echo.md)
- [WebSocket echo example](echo-example.md)
- [WebSocket stream messages, frames and close](stream-api.md)
- [WebSocket connection retry](retry-api.md)
- [WebSocket Module](../modules/websocket-index.md)
