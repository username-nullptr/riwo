`basic_server` uses the HTTP server to accept transports, perform WebSocket handshakes and dispatch connected streams. Configure the handshake queue before listening, then register either a route handler or a direct `accept()` waiter.

## Header and CMake {#header-and-cmake}

Include `<riwo/websocket/server.h>` and link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Declarations {#declarations}

The reference below covers server configuration, listener setup, connection dispatch and shutdown operations.

### Server configuration {#server-config}

#### `riwo::websocket::server_config` {#server-config-type}

`<riwo/websocket/server.h>`

{{signature:riwo.websocket.server-config}}

Stores HTTP server settings, default upgrade behavior, and handshake queue limits.

#### `riwo::websocket::server_config::http` {#server-config-http}

{{signature:riwo.websocket.server-config.http}}

Supplies listener and HTTP request policy for the server's underlying HTTP server.

#### `riwo::websocket::server_config::default_upgrade` {#server-config-default-upgrade}

{{signature:riwo.websocket.server-config.default-upgrade}}

Supplies handshake and stream settings when a route or accept has no override.

#### `riwo::websocket::server_config::max_pending_handshakes` {#server-config-max-pending-handshakes}

{{signature:riwo.websocket.server-config.max-pending-handshakes}}

Caps queued handshakes waiting for dispatch. Zero prevents queuing.

#### `riwo::websocket::server_config::pending_handshake_timeout` {#server-config-pending-handshake-timeout}

{{signature:riwo.websocket.server-config.pending-handshake-timeout}}

`http` configures the underlying HTTP server. `default_upgrade` supplies handshake and stream settings for requests without a route-specific override. `max_pending_handshakes` limits connections waiting for an application `accept()` or route handler. It defaults to 64. `pending_handshake_timeout` defaults to 30 seconds and bounds that queue wait. If the queue is full, the limit is zero, or its timeout is non-positive, the server replies with HTTP 503 when its rejection timeout allows a response.

Use `upgrade_options` on a route or on an individual `accept()` when a path needs different validators, subprotocols or stream limits. The server snapshots configuration for operations as they are initiated. `config()` returns a copy; pass the updated value to `set_config()` to change policy.

#### Start accepting connections {#server-start}

### `basic_server::bind()` {#bind}

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::bind` {#server-bind}

{{signature:riwo.websocket.server.bind}}

Binds the underlying listener to the supplied endpoint. Failure throws `riwo::system_error`.

#### `riwo::websocket::basic_server::bind` {#server-bind-error}

{{signature:riwo.websocket.server.bind.error}}

Bind an endpoint before `start()`. The throwing overload reports setup errors as `riwo::system_error`. The overload taking an `error_code&` reports the error there and is `noexcept`.

### `basic_server::start()` {#start}

`<riwo/websocket/server.h>`

{{signature:riwo.websocket.server.start}}

Starts accepting connections with the supplied or default listen backlog. Startup failure throws.

#### `riwo::websocket::basic_server::start` {#server-start-error}

{{signature:riwo.websocket.server.start.error}}

Starts the listener with the requested backlog and reports startup failure through `error`.

#### `riwo::websocket::basic_server::start` {#server-start-error-only}

{{signature:riwo.websocket.server.start.error-only}}

Starts the listener with the default backlog and reports failure through `error`.

#### `riwo::websocket::basic_server::start` {#server-start-service-executor}

{{signature:riwo.websocket.server.start.service-executor}}

Starts listening and dispatches connection work on the supplied compatible service executor.

#### `riwo::websocket::basic_server::start` {#server-start-service-executor-error}

{{signature:riwo.websocket.server.start.service-executor-error}}

Starts with an explicit service executor and backlog. The nonthrowing overload writes any error to `error`.

#### `riwo::websocket::basic_server::start` {#server-start-service-executor-error-only}

{{signature:riwo.websocket.server.start.service-executor-error-only}}

Start listening after binding. The optional `max` argument sets the listen backlog and defaults to `asio::socket_base::max_listen_connections`. An overload can select a service executor as well as the listening executor. Route handlers run on the service executor. An `accept()` completion handler runs on its associated executor, or on the service executor when it has no associated executor. The corresponding `error_code&` overloads report setup failures without throwing.

### `basic_server::serve()` {#serve}

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::serve` {#server-serve}

{{signature:riwo.websocket.server.serve}}

Transfers an already negotiated transport to the server for HTTP and upgrade processing.

#### `riwo::websocket::basic_server::serve` {#server-serve-error}

{{signature:riwo.websocket.server.serve.error}}

Serve a previously negotiated transport through the HTTP server. This is useful when the application has accepted and configured the underlying transport itself. The transport is moved into the server. The overload with `error_code&` reports failure without throwing.

## Dispatch connections {#dispatch}

### `basic_server::accept()` {#accept}

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::accept` {#server-accept-default}

{{signature:riwo.websocket.server.accept-default}}

Waits for an incoming upgrade and uses the current default upgrade options.

#### `riwo::websocket::basic_server::accept` {#server-accept-with-options}

{{signature:riwo.websocket.server.accept-with-options}}

Wait for the next accepted WebSocket connection using `server_config::default_upgrade`. The overload accepting `upgrade_options` applies per-accept settings. Both return `basic_accept_result`, which owns the connected stream, request snapshot and handshake result. Use `riwo::use_awaitable` or a completion handler for asynchronous acceptance. The default token blocks and throws `riwo::system_error` on failure. The accepted stream uses the service executor.

`pending_accept_count()` reports pending direct accept operations. Keep the server and its executors alive while an accept operation is pending. `stop()` or `cancel()` completes pending accepts with `asio::error::operation_aborted`.

### `basic_server::on_connection()` {#on-connection}

`<riwo/websocket/server.h>`

{{api:riwo.websocket.server.on-connection}}
#### `riwo::websocket::basic_server::on_default` {#server-on-default}

{{signature:riwo.websocket.server.on-default}}

Registers the fallback connection coroutine and optional upgrade policy for unmatched routes.

#### `riwo::websocket::basic_server::on_server_error` {#server-on-server-error}

{{signature:riwo.websocket.server.on-server-error}}

Installs the handler used for underlying listener errors.

#### `riwo::websocket::basic_server::on_service_error` {#server-on-service-error}

{{signature:riwo.websocket.server.on-service-error}}

Bind a path to a callable that accepts an `accept_result_t` and returns a void-valued awaitable. The handler receives ownership of the connection result, so it can move the stream into a coroutine. Use `on_default()` for unmatched paths. Pass `upgrade_options` to override the default handshake settings for that route. The handler object is retained by the server until it is replaced or unbound.

`on_server_error()` and `on_service_error()` configure error callbacks on the underlying HTTP server. They are useful for errors that occur outside a particular WebSocket stream handler. `unbound_connection(path)`, `unbound_server_error()` and `unbound_service_error()` remove registered handlers.

### `basic_accept_result` {#accept-result}

{{api:riwo.websocket.accept-result}}

`request` and `handshake` own their values. `request` contains the opening method, target, headers, parsed query and path arguments, and local and remote endpoints. `handshake` records the negotiated subprotocol and extensions. `stream` is the active connection and must remain alive while it is used.

## Shutdown and inspection {#shutdown}

### `basic_server::stop()` and `cancel()` {#stop}

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::stop` {#server-stop}

{{signature:riwo.websocket.server.stop}}

Stops the underlying HTTP server and aborts pending WebSocket accepts.

#### `riwo::websocket::basic_server::cancel` {#server-cancel}

{{signature:riwo.websocket.server.cancel}}

Stop accepting work and cancel pending accepts and queued handshakes. A queued handshake that cannot be assigned to a waiting accept or route handler is rejected or closed. These functions return a reference to the server and are safe to call from shutdown code.

`pending_handshake_count()` reports requests currently waiting in the handshake queue. `http_server()` exposes the underlying HTTP server by reference for HTTP-level customization. `get_executor()` returns its I/O executor and `get_service_executor()` returns the executor used for service handlers.

#### `basic_server::config()` {#server-get-config}

{{signature:riwo.websocket.server.config}}

Returns an independent copy of the current server configuration. Pass an updated copy to `set_config()` to apply changes.

#### `riwo::websocket::basic_server::set_config` {#server-set-config}

{{signature:riwo.websocket.server.set-config}}

Updates the underlying HTTP configuration and the WebSocket policy for subsequent operations.

#### `riwo::websocket::basic_server::unbound_connection` {#server-unbound-connection}

{{signature:riwo.websocket.server.unbound-connection}}

Removes the handler for the supplied path. An empty path removes the fallback handler.

#### `riwo::websocket::basic_server::unbound_server_error` {#server-unbound-server-error}

{{signature:riwo.websocket.server.unbound-server-error}}

Clears the listener error callback.

#### `riwo::websocket::basic_server::unbound_service_error` {#server-unbound-service-error}

{{signature:riwo.websocket.server.unbound-service-error}}

Clears the connection-service exception callback.

#### `riwo::websocket::basic_server::pending_accept_count` {#server-pending-accept-count}

{{signature:riwo.websocket.server.pending-accept-count}}

Returns a snapshot of application accepts still waiting for a handshake.

#### `riwo::websocket::basic_server::pending_handshake_count` {#server-pending-handshake-count}

{{signature:riwo.websocket.server.pending-handshake-count}}

Returns a snapshot of incoming handshakes queued for a matching accept.

#### `riwo::websocket::basic_server::http_server` {#server-http-server-mutable}

{{signature:riwo.websocket.server.http-server.mutable}}

Returns a mutable borrowed reference to the underlying HTTP server.

#### `riwo::websocket::basic_server::http_server` {#server-http-server-const}

{{signature:riwo.websocket.server.http-server.const}}

Returns a read-only borrowed reference to the underlying HTTP server.

#### `riwo::websocket::basic_server::get_executor` {#server-get-executor}

{{signature:riwo.websocket.server.get-executor}}

Returns the executor associated with the HTTP listener.

#### `riwo::websocket::basic_server::get_service_executor` {#server-get-service-executor}

{{signature:riwo.websocket.server.get-service-executor}}

Returns the executor used to handle accepted connections.

## Example {#example}

Register a route before starting the listener. The handler returns an awaitable and owns the accepted stream for the lifetime of its echo loop.

{{snippet:websocket.server.echo-handler}}

For complete executor, listener and shutdown setup, see the server example.

## Behavior {#behavior}

Configure the handshake queue before listening, then bind and start the HTTP listener. A connection is delivered either to a direct `accept()` waiter or to the matching route handler. Route handlers run on the service executor. An accept completion handler uses its associated executor when available and otherwise uses the service executor. Stop the server during shutdown to cancel pending accepts and queued handshakes.

## Errors {#errors}

The throwing `bind()`, `start()` and `serve()` overloads report setup failures with `riwo::system_error`; overloads taking `error_code&` report them without throwing. Accept operations report failures through their completion token. Cancelling a pending accept completes it with `asio::error::operation_aborted`. A full or disabled handshake queue, or an expired queue wait, is rejected with HTTP 503 when the rejection timeout permits a response.

## Members, overloads, and values {#member-reference}

### `basic_server` {#members-server-lifecycle-basic-server}

#### `riwo::websocket::basic_server::executor_type` {#server-executor-type}

{{signature:riwo.websocket.server.executor-type}}

Executor template argument used by the underlying listener.

#### `riwo::websocket::basic_server::executor_t` {#server-executor-t}

{{signature:riwo.websocket.server.executor-t}}

Alias for executor_type.

#### `riwo::websocket::basic_server::service_executor_t` {#server-service-executor-t}

{{signature:riwo.websocket.server.service-executor-t}}

Executor template argument used for accepted connections.

#### `riwo::websocket::basic_server::stream_t` {#server-stream-t}

{{signature:riwo.websocket.server.stream-t}}

Alias for basic_stream specialized with the service executor type.

#### `riwo::websocket::basic_server::config_t` {#server-config-t}

{{signature:riwo.websocket.server.config-t}}

Alias for server_config.

#### `riwo::websocket::basic_server::upgrade_options_t` {#server-upgrade-options-t}

{{signature:riwo.websocket.server.upgrade-options-t}}

Alias for upgrade_options.

#### `riwo::websocket::basic_server::upgrade_result_t` {#server-upgrade-result-t}

{{signature:riwo.websocket.server.upgrade-result-t}}

Alias for upgrade_result.

#### `riwo::websocket::basic_server::request_info_t` {#server-request-info-t}

{{signature:riwo.websocket.server.request-info-t}}

Alias for request_info.

#### `riwo::websocket::basic_server::accept_result_t` {#server-accept-result-t}

{{signature:riwo.websocket.server.accept-result-t}}

Accept result specialization using the service executor type.

#### `riwo::websocket::basic_server::http_server_t` {#server-http-server-t}

{{signature:riwo.websocket.server.http-server-t}}

Underlying HTTP server specialization using the listener and service executor types.

#### `riwo::websocket::basic_server::http_config_t` {#server-http-config-t}

{{signature:riwo.websocket.server.http-config-t}}

Configuration type of the underlying HTTP server.

#### `riwo::websocket::basic_server::context_t` {#server-context-t}

{{signature:riwo.websocket.server.context-t}}

Connection context type of the underlying HTTP server.

#### `riwo::websocket::basic_server::negotiated_transport_t` {#server-negotiated-transport-t}

{{signature:riwo.websocket.server.negotiated-transport-t}}

Negotiated transport type of the underlying HTTP server.

#### `riwo::websocket::basic_server::acceptor_wrap_t` {#server-acceptor-wrap-t}

{{signature:riwo.websocket.server.acceptor-wrap-t}}

Wrapped acceptor type accepted by the listener constructors.

#### `riwo::websocket::basic_server::endpoint_wrapper_t` {#server-endpoint-wrapper-t}

{{signature:riwo.websocket.server.endpoint-wrapper-t}}

Endpoint wrapper type used by the HTTP server's binding interface.

#### `riwo::websocket::basic_server::server_error_handler_t` {#server-server-error-handler-t}

{{signature:riwo.websocket.server.server-error-handler-t}}

Handler type for errors originating from the HTTP listener.

#### `riwo::websocket::basic_server::service_error_handler_t` {#server-service-error-handler-t}

{{signature:riwo.websocket.server.service-error-handler-t}}

Handler type for accepted connection and service errors.

#### `riwo::websocket::basic_server::accept_token_v` {#server-accept-token-v}

{{signature:riwo.websocket.server.accept-token-v}}

Tests completion tokens for error_code and accept_result_t, including supported timeout wrappers. Detached completion is excluded.

#### `riwo::websocket::basic_server::connection_handler_v` {#server-connection-handler-v}

{{signature:riwo.websocket.server.connection-handler-v}}

Tests whether a connection handler accepts a moved accept_result_t and returns an awaitable whose result is void.

#### `riwo::websocket::basic_server::~basic_server` {#server-destroy-basic-server}

{{signature:riwo.websocket.server.destroy-basic-server}}

Destroys the server after stopping its listener. Keep borrowed handler state alive while the server can still dispatch work.

#### `riwo::websocket::basic_server::basic_server` {#server-constructor-default}

{{signature:riwo.websocket.server.constructor-default}}

Constructs with the default Riwo listening executor and a compatible service executor. Bind or start it before accepting connections.

#### `riwo::websocket::basic_server::basic_server` {#server-constructor-acceptor}

{{signature:riwo.websocket.server.constructor-acceptor}}

Moves an acceptor into the HTTP listener. The service executor is derived from the compatible listener executor.

#### `riwo::websocket::basic_server::basic_server` {#server-constructor-service-executor}

{{signature:riwo.websocket.server.constructor-service-executor}}

Moves an acceptor into the HTTP listener and uses the explicitly supplied compatible service executor for connections.

### Free functions and constants {#members-server-lifecycle-websocket}

#### `riwo::websocket::basic_tcp_server` {#server-basic-tcp-alias}

{{signature:riwo.websocket.server.basic-tcp-alias}}

Names basic_server with a single executor type for listener and service operations.

#### `riwo::websocket::tcp_server` {#server-tcp-alias}

{{signature:riwo.websocket.server.tcp-alias}}

Default-executor specialization of basic_tcp_server.

## Related pages {#related}

- {{api:riwo.websocket.server}}
- {{page:api.websocket.client-config}}
- {{page:api.websocket.stream}}
- {{page:websocket.example.server}}
- {{page:api.http.server}}
