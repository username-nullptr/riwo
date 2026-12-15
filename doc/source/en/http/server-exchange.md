## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/server/exchange.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

Read request metadata and route parameters from the exchange while its handler is running. Send one final response for the request. For streaming responses, start the response with a `body_spec`, write chunks through `response_body()`, and call `finish()` on the writer. Use `inform()` to send appropriate interim responses. A successful `accept_duplex()` transfers access through the returned channel.

## Declarations {#declarations}

### `basic_server_exchange` {#members-basic-server-exchange}

#### `riwo::http::basic_server_exchange::executor_type` {#runtime-server-exchange-basic-server-exchange-executor-type}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_server_exchange::executor_t` {#runtime-server-exchange-basic-server-exchange-executor-t}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_server_exchange::endpoint_t` {#runtime-server-exchange-basic-server-exchange-endpoint-t}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-endpoint-t}}

Names the TCP socket endpoint type used for transport addresses.

#### `riwo::http::basic_server_exchange::body_reader_t` {#runtime-server-exchange-basic-server-exchange-body-reader-t}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-body-reader-t}}

Names the facade used to consume the inbound message body.

#### `riwo::http::basic_server_exchange::body_writer_t` {#runtime-server-exchange-basic-server-exchange-body-writer-t}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-body-writer-t}}

Names the facade used to write the outbound message body.

#### `riwo::http::basic_server_exchange::session_stream_ptr` {#runtime-server-exchange-basic-server-exchange-session-stream-ptr}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-session-stream-ptr}}

Shared ownership alias for `std::shared_ptr<session_stream>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server_exchange::request_t` {#runtime-server-exchange-basic-server-exchange-request-t}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-request-t}}

Names the request head type accepted by this exchange.

#### `riwo::http::basic_server_exchange::app_session_ptr` {#runtime-server-exchange-basic-server-exchange-app-session-ptr}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-app-session-ptr}}

Shared ownership alias for `std::shared_ptr<app_session>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server_exchange::app_session_manager_ptr` {#runtime-server-exchange-basic-server-exchange-app-session-manager-ptr}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-app-session-manager-ptr}}

Shared ownership alias for `std::shared_ptr<app_session_manager>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server_exchange::basic_server_exchange` {#runtime-server-exchange-basic-server-exchange}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange}}

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_server_exchange::basic_server_exchange` {#runtime-server-exchange-basic-server-exchange-2}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-2}}

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_server_exchange::basic_server_exchange` {#runtime-server-exchange-basic-server-exchange-3}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-3}}

Initializes the exchange with the supplied protocol stream and request head.

#### `riwo::http::basic_server_exchange::basic_server_exchange` {#runtime-server-exchange-basic-server-exchange-4}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-4}}

Initializes the exchange with the supplied protocol stream and request head.

#### `riwo::http::basic_server_exchange::basic_server_exchange` {#runtime-server-exchange-basic-server-exchange-5}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-5}}

Attaches a protocol stream, owns the request head and stores route, session, resource root and compression settings for this handler.

#### `riwo::http::basic_server_exchange::~basic_server_exchange` {#runtime-server-exchange-basic-server-exchange-destroy-basic-server-exchange}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-destroy-basic-server-exchange}}

Releases resources held by the basic_server_exchange object according to its ownership contract.

#### `riwo::http::basic_server_exchange::respond` {#runtime-server-exchange-basic-server-exchange-respond}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond}}

Starts a response using the supplied framing specification. Supply body bytes through response_body() where applicable.

#### `riwo::http::basic_server_exchange::respond` {#runtime-server-exchange-basic-server-exchange-respond-2}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-2}}

Starts a response using the supplied framing specification. Supply body bytes through response_body() where applicable.

#### `riwo::http::basic_server_exchange::respond` {#runtime-server-exchange-basic-server-exchange-respond-3}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-3}}

Sends the supplied body bytes with a default response head. Keep the buffer valid through completion, unless using a detached token that copies it.

#### `riwo::http::basic_server_exchange::respond` {#runtime-server-exchange-basic-server-exchange-respond-4}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-4}}

Streams the supplied body source into the response and finalizes it if supported.

#### `riwo::http::basic_server_exchange::respond` {#runtime-server-exchange-basic-server-exchange-respond-5}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-5}}

Streams the supplied body source into the response and finalizes it if supported.

#### `riwo::http::basic_server_exchange::respond_file` {#runtime-server-exchange-basic-server-exchange-respond-file}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-file}}

Builds and sends a file response using the incoming request's conditional and range information.

#### `riwo::http::basic_server_exchange::save_file` {#runtime-server-exchange-basic-server-exchange-save-file}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-save-file}}

Pipes this request's incoming body to a file sink and returns the transmitted byte count or completion error.

#### `riwo::http::basic_server_exchange::save_file` {#runtime-server-exchange-basic-server-exchange-save-file-2}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-save-file-2}}

Pipes this request's incoming body to a file sink and returns the transmitted byte count or completion error.

#### `riwo::http::basic_server_exchange::inform` {#runtime-server-exchange-basic-server-exchange-inform}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-inform}}

Sends an interim informational response without starting the final response.

#### `riwo::http::basic_server_exchange::accept_duplex` {#runtime-server-exchange-basic-server-exchange-accept-duplex}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-accept-duplex}}

Sends the supplied opening response and returns a duplex channel for a compatible upgrade.

#### `riwo::http::basic_server_exchange::response_started` {#runtime-server-exchange-basic-server-exchange-response-started}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-response-started}}

Reports whether the exchange has started its final response.

#### `riwo::http::basic_server_exchange::request` {#runtime-server-exchange-basic-server-exchange-request}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-request}}

Returns a read-only borrowed request head, valid while the exchange remains alive.

#### `riwo::http::basic_server_exchange::request_body` {#runtime-server-exchange-basic-server-exchange-request-body}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-request-body}}

Returns the borrowed body reader for this request.

#### `riwo::http::basic_server_exchange::response_body` {#runtime-server-exchange-basic-server-exchange-response-body}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-response-body}}

Returns the borrowed body writer for this response.

#### `riwo::http::basic_server_exchange::path_parameters` {#runtime-server-exchange-basic-server-exchange-path-parameters}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-path-parameters}}

Returns a borrowed collection of parameters captured by the matched route.

#### `riwo::http::basic_server_exchange::query_parameters` {#runtime-server-exchange-basic-server-exchange-query-parameters}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-query-parameters}}

Returns a borrowed collection of parsed query parameters.

#### `riwo::http::basic_server_exchange::path_parameter` {#runtime-server-exchange-basic-server-exchange-path-parameter}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-path-parameter}}

Looks up a named route parameter and returns an empty optional when absent.

#### `riwo::http::basic_server_exchange::query_parameter` {#runtime-server-exchange-basic-server-exchange-query-parameter}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-query-parameter}}

Looks up a named query parameter and returns an empty optional when absent.

#### `riwo::http::basic_server_exchange::find_session` {#runtime-server-exchange-basic-server-exchange-find-session}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-find-session}}

Looks up a valid application session using the incoming cookie without creating one.

#### `riwo::http::basic_server_exchange::session` {#runtime-server-exchange-basic-server-exchange-session}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-session}}

Refreshes and returns an existing session. With a manager attached, it can also create a session and schedule its cookie for the outgoing response. Call before sending the final response.

#### `riwo::http::basic_server_exchange::cancel` {#runtime-server-exchange-basic-server-exchange-cancel}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-cancel}}

Requests cancellation of the attached protocol stream.

#### `riwo::http::basic_server_exchange::get_executor` {#runtime-server-exchange-basic-server-exchange-get-executor}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::basic_server_exchange::selected_protocol` {#runtime-server-exchange-basic-server-exchange-selected-protocol}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-selected-protocol}}

Returns the HTTP version selected for this exchange.

#### `riwo::http::basic_server_exchange::capabilities` {#runtime-server-exchange-basic-server-exchange-capabilities}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-capabilities}}

Returns operation capabilities reported by the current protocol stream.

#### `riwo::http::basic_server_exchange::remote_address` {#runtime-server-exchange-basic-server-exchange-remote-address}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-address}}

Formats the remote transport address when available.

#### `riwo::http::basic_server_exchange::remote_port` {#runtime-server-exchange-basic-server-exchange-remote-port}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-port}}

Returns the remote endpoint port or zero when the endpoint is unavailable.

#### `riwo::http::basic_server_exchange::remote_endpoint` {#runtime-server-exchange-basic-server-exchange-remote-endpoint}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-endpoint}}

Returns the remote endpoint or an error result if the stream cannot provide one.

#### `riwo::http::basic_server_exchange::local_endpoint` {#runtime-server-exchange-basic-server-exchange-local-endpoint}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-local-endpoint}}

Returns the local endpoint or an error result if the stream cannot provide one.

#### `riwo::http::basic_server_exchange::resource_root` {#runtime-server-exchange-basic-server-exchange-resource-root}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-resource-root}}

Returns a borrowed path for the configured server resource root.

#### `riwo::http::basic_server_exchange::extension` {#runtime-server-exchange-basic-server-exchange-extension}

{{signature:riwo.http.runtime.server-exchange.basic-server-exchange-extension}}

Returns a borrowed protocol-extension pointer. A null pointer means the stream does not provide the requested extension.

## Errors and lifetimes {#errors}

Check the completion error before using any returned channel or byte count. Keep the exchange and any borrowed body buffers alive until completion. Read or discard an incoming body according to the handler's connection-reuse needs.

## Related pages {#related}

- {{page:api.http.server}}
- {{page:api.http.server-routing}}
- {{page:api.http.body}}
- {{page:http.example.server}}
