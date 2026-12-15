## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/session/client_session.h>`
- `<riwo/http/session/server_session.h>`
- `<riwo/http/session/session_stream.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

`client_session` reserves capacity for outgoing request streams. `server_session` accepts incoming streams. Each `session_stream` exposes the request, body state, response handling and protocol capabilities for that exchange. For normal applications use the client and server exchange wrappers, which manage these hooks on the exchange executor.

## Declarations {#declarations}

### `client_session` {#members-client-session}

#### `riwo::http::client_session::executor_type` {#runtime-session-client-session-client-session-executor-type}

{{signature:riwo.http.runtime.session-client-session.client-session-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::client_session::executor_t` {#runtime-session-client-session-client-session-executor-t}

{{signature:riwo.http.runtime.session-client-session.client-session-executor-t}}

Aliases executor_type.

#### `riwo::http::client_session::open_handler_t` {#runtime-session-client-session-client-session-open-handler-t}

{{signature:riwo.http.runtime.session-client-session.client-session-open-handler-t}}

Completion callback carrying an error code and the shared session stream.

#### `riwo::http::client_session::shutdown_handler_t` {#runtime-session-client-session-client-session-shutdown-handler-t}

{{signature:riwo.http.runtime.session-client-session.client-session-shutdown-handler-t}}

Completion callback carrying an error code.

#### `riwo::http::client_session::client_session` {#runtime-session-client-session-client-session}

{{signature:riwo.http.runtime.session-client-session.client-session}}

Initializes the client_session object in its default state.

#### `riwo::http::client_session::~client_session` {#runtime-session-client-session-client-session-destroy-client-session}

{{signature:riwo.http.runtime.session-client-session.client-session-destroy-client-session}}

Releases resources held by the client_session object according to its ownership contract.

#### `riwo::http::client_session::try_reserve_stream` {#runtime-session-client-session-client-session-try-reserve-stream}

{{signature:riwo.http.runtime.session-client-session.client-session-try-reserve-stream}}

Attempts to reserve an outgoing stream slot. The base implementation checks available_stream_capacity(); backends may perform an actual reservation.

#### `riwo::http::client_session::release_stream` {#runtime-session-client-session-client-session-release-stream}

{{signature:riwo.http.runtime.session-client-session.client-session-release-stream}}

Notifies the backend that a stream slot can be released and whether its connection may be reused.

#### `riwo::http::client_session::set_release_handler` {#runtime-session-client-session-client-session-set-release-handler}

{{signature:riwo.http.runtime.session-client-session.client-session-set-release-handler}}

Supplies a callback for backend stream release notifications. The base implementation ignores it.

#### `riwo::http::client_session::open_sync` {#runtime-session-client-session-client-session-open-sync}

{{signature:riwo.http.runtime.session-client-session.client-session-open-sync}}

Attempts to open an outgoing stream for the supplied request head and body description. The default reports operation_not_supported.

#### `riwo::http::client_session::graceful_shutdown` {#runtime-session-client-session-client-session-graceful-shutdown}

{{signature:riwo.http.runtime.session-client-session.client-session-graceful-shutdown}}

Starts draining the session and reports completion or failure through the handler.

#### `riwo::http::client_session::get_executor` {#runtime-session-client-session-client-session-get-executor}

{{signature:riwo.http.runtime.session-client-session.client-session-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::client_session::selected_protocol` {#runtime-session-client-session-client-session-selected-protocol}

{{signature:riwo.http.runtime.session-client-session.client-session-selected-protocol}}

Returns the HTTP version negotiated for the session.

#### `riwo::http::client_session::available_stream_capacity` {#runtime-session-client-session-client-session-available-stream-capacity}

{{signature:riwo.http.runtime.session-client-session.client-session-available-stream-capacity}}

Reports the remaining number of outgoing streams the session can accept.

#### `riwo::http::client_session::draining` {#runtime-session-client-session-client-session-draining}

{{signature:riwo.http.runtime.session-client-session.client-session-draining}}

True while the backend is shutting down the session without accepting ordinary new work.

#### `riwo::http::client_session::closed` {#runtime-session-client-session-client-session-closed}

{{signature:riwo.http.runtime.session-client-session.client-session-closed}}

Reports whether the session has closed.

### Types and free functions {#members-types-and-free-functions}

#### `riwo::http::client_session_ptr` {#runtime-session-client-session-client-session-ptr}

{{signature:riwo.http.runtime.session-client-session.client-session-ptr}}

Shared ownership alias for `std::shared_ptr<client_session>`. Retaining it keeps the referenced object alive.

#### `riwo::http::server_session_ptr` {#runtime-session-server-session-server-session-ptr}

{{signature:riwo.http.runtime.session-server-session.server-session-ptr}}

Shared ownership alias for `std::shared_ptr<server_session>`. Retaining it keeps the referenced object alive.

#### `riwo::http::session_stream_ptr` {#runtime-session-session-stream-session-stream-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-ptr}}

Shared ownership alias for `std::shared_ptr<session_stream>`. Retaining it keeps the referenced object alive.

#### `riwo::http::make_body_duplex_state` {#runtime-session-session-stream-make-body-duplex-state}

{{signature:riwo.http.runtime.session-session-stream.make-body-duplex-state}}

Builds shared duplex state from the supplied body reader and writer, endpoints, owner and cancellation callback. This is an adapter hook for session implementations.

#### `riwo::http::make_body_duplex_state` {#runtime-session-session-stream-make-body-duplex-state-2}

{{signature:riwo.http.runtime.session-session-stream.make-body-duplex-state-2}}

Builds shared duplex state from the supplied body reader and writer, endpoints, owner and cancellation callback. This is an adapter hook for session implementations.

### `server_session` {#members-server-session}

#### `riwo::http::server_session` {#runtime-session-server-session-server-session}

{{signature:riwo.http.runtime.session-server-session.server-session}}

Protocol-independent interface for accepting incoming HTTP request streams and draining a server connection.

#### `riwo::http::server_session::executor_type` {#runtime-session-server-session-server-session-executor-type}

{{signature:riwo.http.runtime.session-server-session.server-session-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::server_session::executor_t` {#runtime-session-server-session-server-session-executor-t}

{{signature:riwo.http.runtime.session-server-session.server-session-executor-t}}

Aliases executor_type.

#### `riwo::http::server_session::accept_handler_t` {#runtime-session-server-session-server-session-accept-handler-t}

{{signature:riwo.http.runtime.session-server-session.server-session-accept-handler-t}}

Completion callback carrying an error code and the shared session stream.

#### `riwo::http::server_session::shutdown_handler_t` {#runtime-session-server-session-server-session-shutdown-handler-t}

{{signature:riwo.http.runtime.session-server-session.server-session-shutdown-handler-t}}

Completion callback carrying an error code.

#### `riwo::http::server_session::server_session` {#runtime-session-server-session-server-session-2}

{{signature:riwo.http.runtime.session-server-session.server-session-2}}

Initializes the server_session object in its default state.

#### `riwo::http::server_session::~server_session` {#runtime-session-server-session-server-session-destroy-server-session}

{{signature:riwo.http.runtime.session-server-session.server-session-destroy-server-session}}

Releases resources held by the server_session object according to its ownership contract.

#### `riwo::http::server_session::accept` {#runtime-session-server-session-server-session-accept}

{{signature:riwo.http.runtime.session-server-session.server-session-accept}}

Waits for an incoming request stream and delivers it with any error through the handler.

#### `riwo::http::server_session::graceful_shutdown` {#runtime-session-server-session-server-session-graceful-shutdown}

{{signature:riwo.http.runtime.session-server-session.server-session-graceful-shutdown}}

Starts draining the session and reports completion or failure through the handler.

#### `riwo::http::server_session::get_executor` {#runtime-session-server-session-server-session-get-executor}

{{signature:riwo.http.runtime.session-server-session.server-session-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::server_session::selected_protocol` {#runtime-session-server-session-server-session-selected-protocol}

{{signature:riwo.http.runtime.session-server-session.server-session-selected-protocol}}

Returns the HTTP version negotiated for the session.

#### `riwo::http::server_session::draining` {#runtime-session-server-session-server-session-draining}

{{signature:riwo.http.runtime.session-server-session.server-session-draining}}

True while the backend is shutting down the session without accepting ordinary new work.

#### `riwo::http::server_session::closed` {#runtime-session-server-session-server-session-closed}

{{signature:riwo.http.runtime.session-server-session.server-session-closed}}

Reports whether the session has closed.

### `session_stream` {#members-session-stream}

#### `riwo::http::session_stream::endpoint_t` {#runtime-session-session-stream-session-stream-endpoint-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-endpoint-t}}

Names the TCP socket endpoint type used for transport addresses.

#### `riwo::http::session_stream::duplex_state_ptr` {#runtime-session-session-stream-session-stream-duplex-state-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-duplex-state-ptr}}

Shared ownership alias for `std::shared_ptr<detail::duplex_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::session_stream::body_reader_state_ptr` {#runtime-session-session-stream-session-stream-body-reader-state-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-body-reader-state-ptr}}

Shared ownership alias for `std::shared_ptr<detail::body_reader_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::session_stream::body_writer_state_ptr` {#runtime-session-session-stream-session-stream-body-writer-state-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-body-writer-state-ptr}}

Shared ownership alias for `std::shared_ptr<detail::body_writer_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::session_stream::response_handler_t` {#runtime-session-session-stream-session-stream-response-handler-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-response-handler-t}}

Completion callback carrying an error code and the response head.

#### `riwo::http::session_stream::operation_handler_t` {#runtime-session-session-stream-session-stream-operation-handler-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-operation-handler-t}}

Completion callback carrying an error code.

#### `riwo::http::session_stream::duplex_handler_t` {#runtime-session-session-stream-session-stream-duplex-handler-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-duplex-handler-t}}

Completion callback carrying an error code and the shared duplex state.

#### `riwo::http::session_stream::session_stream` {#runtime-session-session-stream-session-stream}

{{signature:riwo.http.runtime.session-session-stream.session-stream}}

Initializes the session_stream object in its default state.

#### `riwo::http::session_stream::~session_stream` {#runtime-session-session-stream-session-stream-destroy-session-stream}

{{signature:riwo.http.runtime.session-session-stream.session-stream-destroy-session-stream}}

Releases resources held by the session_stream object according to its ownership contract.

#### `riwo::http::session_stream::capabilities` {#runtime-session-session-stream-session-stream-capabilities}

{{signature:riwo.http.runtime.session-session-stream.session-stream-capabilities}}

Reports the operations available for this HTTP stream and protocol role.

#### `riwo::http::session_stream::request` {#runtime-session-session-stream-session-stream-request}

{{signature:riwo.http.runtime.session-session-stream.session-stream-request}}

Returns a copy of the request head represented by this stream.

#### `riwo::http::session_stream::inbound_body` {#runtime-session-session-stream-session-stream-inbound-body}

{{signature:riwo.http.runtime.session-session-stream.session-stream-inbound-body}}

Returns shared ownership of the state used to read this stream's inbound body.

#### `riwo::http::session_stream::outbound_body` {#runtime-session-session-stream-session-stream-outbound-body}

{{signature:riwo.http.runtime.session-session-stream.session-stream-outbound-body}}

Returns shared ownership of the state used to write this stream's outbound body.

#### `riwo::http::session_stream::wait_response_sync` {#runtime-session-session-stream-session-stream-wait-response-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-wait-response-sync}}

Waits synchronously for a response head on a compatible stream. The default reports operation_not_supported.

#### `riwo::http::session_stream::wait_response` {#runtime-session-session-stream-session-stream-wait-response}

{{signature:riwo.http.runtime.session-session-stream.session-stream-wait-response}}

Delivers the response head or an error to the handler. The default reports operation_not_supported.

#### `riwo::http::session_stream::respond_sync` {#runtime-session-session-stream-session-stream-respond-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-respond-sync}}

Starts a synchronous response with the supplied body framing specification. The default reports operation_not_supported.

#### `riwo::http::session_stream::respond` {#runtime-session-session-stream-session-stream-respond}

{{signature:riwo.http.runtime.session-session-stream.session-stream-respond}}

Starts a response using the supplied head and body specification, completing the handler with an error code.

#### `riwo::http::session_stream::inform_sync` {#runtime-session-session-stream-session-stream-inform-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-inform-sync}}

Sends an informational response synchronously where supported.

#### `riwo::http::session_stream::inform` {#runtime-session-session-stream-session-stream-inform}

{{signature:riwo.http.runtime.session-session-stream.session-stream-inform}}

Sends an informational response and reports the operation status to the callback.

#### `riwo::http::session_stream::open_duplex_sync` {#runtime-session-session-stream-session-stream-open-duplex-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-open-duplex-sync}}

Attempts the protocol's duplex handoff synchronously, with an optional response head for the server role.

#### `riwo::http::session_stream::open_duplex` {#runtime-session-session-stream-session-stream-open-duplex}

{{signature:riwo.http.runtime.session-session-stream.session-stream-open-duplex}}

Attempts protocol-specific duplex handoff and returns shared duplex state through the handler.

#### `riwo::http::session_stream::cancel` {#runtime-session-session-stream-session-stream-cancel}

{{signature:riwo.http.runtime.session-session-stream.session-stream-cancel}}

Requests cancellation of this exchange stream.

#### `riwo::http::session_stream::selected_protocol` {#runtime-session-session-stream-session-stream-selected-protocol}

{{signature:riwo.http.runtime.session-session-stream.session-stream-selected-protocol}}

Returns the negotiated protocol for the stream.

#### `riwo::http::session_stream::response_protocol` {#runtime-session-session-stream-session-stream-response-protocol}

{{signature:riwo.http.runtime.session-session-stream.session-stream-response-protocol}}

Returns the version used when forming a response. The default returns selected_protocol().

#### `riwo::http::session_stream::remote_endpoint` {#runtime-session-session-stream-session-stream-remote-endpoint}

{{signature:riwo.http.runtime.session-session-stream.session-stream-remote-endpoint}}

Returns the remote socket endpoint and reports errors separately. The default reports operation_not_supported.

#### `riwo::http::session_stream::local_endpoint` {#runtime-session-session-stream-session-stream-local-endpoint}

{{signature:riwo.http.runtime.session-session-stream.session-stream-local-endpoint}}

Returns the local socket endpoint and reports errors separately. The default reports operation_not_supported.

#### `riwo::http::session_stream::reusable` {#runtime-session-session-stream-session-stream-reusable}

{{signature:riwo.http.runtime.session-session-stream.session-stream-reusable}}

Reports whether this stream allows session reuse; defaults to false.

#### `riwo::http::session_stream::delivery` {#runtime-session-session-stream-session-stream-delivery}

{{signature:riwo.http.runtime.session-session-stream.session-stream-delivery}}

Reports whether a failed request may have reached processing. The default assumes possibly_processed.

#### `riwo::http::session_stream::protocol_extension` {#runtime-session-session-stream-session-stream-protocol-extension}

{{signature:riwo.http.runtime.session-session-stream.session-stream-protocol-extension}}

Returns a borrowed pointer matching the requested extension type or null. The default returns null.

## Errors and lifetimes {#errors}

Capabilities vary with protocol and role. Unimplemented default session-stream operations report `errc::operation_not_supported`. Check callbacks or `error_code` outputs before using any response or duplex state. Drain a session through `graceful_shutdown()` when existing work should be allowed to finish.

## Related pages {#related}

- {{page:api.http.transport}}
- {{page:api.http.client}}
- {{page:api.http.server}}
- {{page:http.example.protocol}}
