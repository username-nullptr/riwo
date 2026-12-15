Use a `connect_request` to describe a client handshake and a `stream` to exchange messages after it succeeds.

## Header and CMake {#header-and-cmake}

Include `<riwo/websocket/client.h>` and link the installed WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Declarations {#declarations}

### `riwo::websocket::connect_request` {#connect-request}

`<riwo/websocket/client.h>`

{{signature:riwo.websocket.connect-request}}

Sets the destination in `endpoint`. `subprotocols` lists the protocols to offer. Additional headers, extensions, stream options and a handshake timeout can be set per request. `max_redirects` defaults to zero and `allow_insecure_redirects` defaults to `false`.

### `riwo::websocket::basic_client` {#client}

`<riwo/websocket/client.h>`

{{signature:riwo.websocket.client}}

The `basic_client` class opens WebSocket connections. `client` uses `asio::any_io_executor`. Pass an I/O context to the constructor to choose its executor. `pending_open_count()` reports outstanding opens. `cancel()` cancels pending open operations.

### `riwo::websocket::basic_client::open` {#client-open}

`<riwo/websocket/client.h>`

{{signature:riwo.websocket.client.open}}

Opens `request.endpoint` and records the HTTP response head and selected protocol in `diagnostics` when available. Keep `diagnostics` alive through asynchronous completion. On success, the result is a stream associated with the client's executor. Other overloads accept a URL or omit diagnostics.

### `riwo::websocket::basic_stream` {#stream}

`<riwo/websocket/stream.h>`

{{signature:riwo.websocket.stream}}

The `basic_stream` class reads and writes WebSocket messages. `stream` is its default executor specialization. `write_text()` sends a text message. `read<std::string>()` reads one complete message and returns its `type` and `body`. `read_frame()` exposes an individual data frame. `close()` initiates a close handshake and supplies `close_info` on completion.

### `riwo::websocket::client` {#client-alias}

{{signature:riwo.websocket.client.alias}}

Use this spelling for the default specialization of {{api:riwo.websocket.client}}.

### `riwo::websocket::stream` {#stream-alias}

{{signature:riwo.websocket.stream.alias}}

Use this spelling for the default specialization of {{api:riwo.websocket.stream}}.

## Behavior {#behavior}

Open the client's endpoint with an offer for `riwo.echo.v1` and write the message after `open()` succeeds. When several threads run the executor, use a single strand for calls and handlers that access the same stream. One read-side and one write-side operation may overlap.

{{snippet:websocket.client.text-roundtrip}}

## Errors {#errors}

The default redirect budget of zero causes a redirect response to complete with `errc::redirect_limit_exceeded`. When redirects are enabled, a `wss` to `ws` downgrade requires `allow_insecure_redirects`. Otherwise it reports `errc::insecure_redirect`. Writing text to an unopened stream reports `errc::not_open`.

## Members, overloads, and values {#member-reference}

### `basic_client` {#members-client-basic-client}

#### `riwo::websocket::basic_client::executor_type` {#client-executor-type}

{{signature:riwo.websocket.client.executor-type}}

Executor template argument for the client and its returned streams.

#### `riwo::websocket::basic_client::executor_t` {#client-executor-t}

{{signature:riwo.websocket.client.executor-t}}

Alias for executor_type.

#### `riwo::websocket::basic_client::config_t` {#client-config-t}

{{signature:riwo.websocket.client.config-t}}

Alias for client_config, used by constructors and config().

#### `riwo::websocket::basic_client::stream_t` {#client-stream-t}

{{signature:riwo.websocket.client.stream-t}}

WebSocket stream specialization using the client executor type.

#### `riwo::websocket::basic_client::connect_request_t` {#client-connect-request-t}

{{signature:riwo.websocket.client.connect-request-t}}

Alias for the owning connect_request value.

#### `riwo::websocket::basic_client::http_client_t` {#client-http-client-t}

{{signature:riwo.websocket.client.http-client-t}}

HTTP client specialization using the client executor type.

#### `riwo::websocket::basic_client::diagnostics_t` {#client-diagnostics-t}

{{signature:riwo.websocket.client.diagnostics-t}}

Diagnostics specialization compatible with this client.

#### `riwo::websocket::basic_client::open_token_v` {#client-open-token-v}

{{signature:riwo.websocket.client.open-token-v}}

Tests whether Token supports error_code and stream_t completion, including supported timeout wrappers. Detached completion is excluded because open returns a stream.

#### `riwo::websocket::basic_client::pending_open_count` {#client-pending-open-count}

{{signature:riwo.websocket.client.pending-open-count}}

Returns an atomic snapshot of outstanding managed opens. It can change as operations start or finish.

#### `riwo::websocket::basic_client::config` {#client-config}

{{signature:riwo.websocket.client.config}}

Returns a copy of the WebSocket configuration supplied at construction.

#### `riwo::websocket::basic_client::cookie_store` {#client-cookie-store}

{{signature:riwo.websocket.client.cookie-store}}

Returns shared ownership of the cookie jar currently installed on the underlying HTTP client, if any.

#### `riwo::websocket::basic_client::get_executor` {#client-get-executor}

{{signature:riwo.websocket.client.get-executor}}

Returns the client's executor by value. A successful open uses that executor for its stream.

#### `riwo::websocket::basic_client::cancel` {#client-cancel}

{{signature:riwo.websocket.client.cancel}}

Requests cancellation of pending opens managed by this client and returns *this. It does not close previously opened streams or affect free open() operations.

#### `riwo::websocket::basic_client::basic_client` {#client-default}

{{signature:riwo.websocket.client.default}}

Uses the current Riwo executor and default configuration. Available when the default executor is compatible with executor_type.

#### `riwo::websocket::basic_client::basic_client` {#client-constructor-config}

{{signature:riwo.websocket.client.constructor-config}}

Uses the current Riwo executor and moves the supplied configuration into the client.

#### `riwo::websocket::basic_client::basic_client` {#client-constructor-executor}

{{signature:riwo.websocket.client.constructor-executor}}

Uses the compatible executor or execution context supplied by the caller, with optional client defaults.

#### `riwo::websocket::basic_client::basic_client` {#client-constructor-http-client}

{{signature:riwo.websocket.client.constructor-http-client}}

Takes ownership of an existing HTTP client. Opens use that client's executor, connection pool and cookie configuration.

#### `riwo::websocket::basic_client::basic_client` {#client-move-constructor}

{{signature:riwo.websocket.client.move-constructor}}

Transfers client state, including managed opens, to the destination. The source is reset with default settings on the same executor.

#### `riwo::websocket::basic_client::operator =` {#client-move-assignment}

{{signature:riwo.websocket.client.move-assignment}}

Replaces the destination state with the source state and returns *this. The source is reset with default settings on the same executor.

#### `riwo::websocket::basic_client::~basic_client` {#client-destructor}

{{signature:riwo.websocket.client.destructor}}

Releases the client's state. Keep the client and any borrowed diagnostics alive until outstanding opens complete.

#### `riwo::websocket::basic_client::open` {#client-open-request}

{{signature:riwo.websocket.client.open-request}}

Opens a configured request and yields the connected stream. Handshake diagnostics are not retained for the caller.

#### `riwo::websocket::basic_client::open` {#client-open-endpoint}

{{signature:riwo.websocket.client.open-endpoint}}

Builds a default request for endpoint, then opens it. Use a connect_request to supply per-connection options.

#### `riwo::websocket::basic_client::http_client` {#client-http-client-const}

{{signature:riwo.websocket.client.http-client-const}}

Returns read-only access to the underlying HTTP client. The reference is tied to the owning client state.

#### `riwo::websocket::basic_client::http_client` {#client-http-client-mutable}

{{signature:riwo.websocket.client.http-client-mutable}}

Returns mutable access to the underlying HTTP client. Apply configuration changes before starting concurrent opens.

## Related pages {#related}

- {{page:websocket.echo}}
- {{page:websocket.example.echo}}
- {{page:api.websocket.stream}}
- {{page:api.websocket.retry}}
- {{page:module.websocket}}
