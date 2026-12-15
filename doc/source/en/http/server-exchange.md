## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/server/exchange.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

Read request metadata and route parameters from the exchange while its handler is running. Send one final response for the request. For streaming responses, start the response with a `body_spec`, write chunks through `response_body()`, and call `finish()` on the writer. Use `inform()` to send appropriate interim responses. A successful `accept_duplex()` transfers access through the returned channel.

## Declarations <a name="declarations"></a>

### `basic_server_exchange` <a name="members-basic-server-exchange"></a>

#### `riwo::http::basic_server_exchange::executor_type` <a name="runtime-server-exchange-basic-server-exchange-executor-type"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_server_exchange::executor_t` <a name="runtime-server-exchange-basic-server-exchange-executor-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_server_exchange::endpoint_t` <a name="runtime-server-exchange-basic-server-exchange-endpoint-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-endpoint-t -->

Names the TCP socket endpoint type used for transport addresses.

#### `riwo::http::basic_server_exchange::body_reader_t` <a name="runtime-server-exchange-basic-server-exchange-body-reader-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-body-reader-t -->

Names the facade used to consume the inbound message body.

#### `riwo::http::basic_server_exchange::body_writer_t` <a name="runtime-server-exchange-basic-server-exchange-body-writer-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-body-writer-t -->

Names the facade used to write the outbound message body.

#### `riwo::http::basic_server_exchange::session_stream_ptr` <a name="runtime-server-exchange-basic-server-exchange-session-stream-ptr"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-session-stream-ptr -->

Shared ownership alias for `std::shared_ptr<session_stream>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server_exchange::request_t` <a name="runtime-server-exchange-basic-server-exchange-request-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-request-t -->

Names the request head type accepted by this exchange.

#### `riwo::http::basic_server_exchange::app_session_ptr` <a name="runtime-server-exchange-basic-server-exchange-app-session-ptr"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-app-session-ptr -->

Shared ownership alias for `std::shared_ptr<app_session>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server_exchange::app_session_manager_ptr` <a name="runtime-server-exchange-basic-server-exchange-app-session-manager-ptr"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-app-session-manager-ptr -->

Shared ownership alias for `std::shared_ptr<app_session_manager>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange -->

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-2"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-2 -->

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-3"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-3 -->

Initializes the exchange with the supplied protocol stream and request head.

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-4"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-4 -->

Initializes the exchange with the supplied protocol stream and request head.

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-5"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-5 -->

Attaches a protocol stream, owns the request head and stores route, session, resource root and compression settings for this handler.

#### `riwo::http::basic_server_exchange::~basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-destroy-basic-server-exchange"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-destroy-basic-server-exchange -->

Releases resources held by the basic_server_exchange object according to its ownership contract.

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond -->

Starts a response using the supplied framing specification. Supply body bytes through response_body() where applicable.

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-2"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-2 -->

Starts a response using the supplied framing specification. Supply body bytes through response_body() where applicable.

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-3"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-3 -->

Sends the supplied body bytes with a default response head. Keep the buffer valid through completion, unless using a detached token that copies it.

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-4"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-4 -->

Streams the supplied body source into the response and finalizes it if supported.

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-5"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-5 -->

Streams the supplied body source into the response and finalizes it if supported.

#### `riwo::http::basic_server_exchange::respond_file` <a name="runtime-server-exchange-basic-server-exchange-respond-file"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-file -->

Builds and sends a file response using the incoming request's conditional and range information.

#### `riwo::http::basic_server_exchange::save_file` <a name="runtime-server-exchange-basic-server-exchange-save-file"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-save-file -->

Pipes this request's incoming body to a file sink and returns the transmitted byte count or completion error.

#### `riwo::http::basic_server_exchange::save_file` <a name="runtime-server-exchange-basic-server-exchange-save-file-2"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-save-file-2 -->

Pipes this request's incoming body to a file sink and returns the transmitted byte count or completion error.

#### `riwo::http::basic_server_exchange::inform` <a name="runtime-server-exchange-basic-server-exchange-inform"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-inform -->

Sends an interim informational response without starting the final response.

#### `riwo::http::basic_server_exchange::accept_duplex` <a name="runtime-server-exchange-basic-server-exchange-accept-duplex"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-accept-duplex -->

Sends the supplied opening response and returns a duplex channel for a compatible upgrade.

#### `riwo::http::basic_server_exchange::response_started` <a name="runtime-server-exchange-basic-server-exchange-response-started"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-response-started -->

Reports whether the exchange has started its final response.

#### `riwo::http::basic_server_exchange::request` <a name="runtime-server-exchange-basic-server-exchange-request"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-request -->

Returns a read-only borrowed request head, valid while the exchange remains alive.

#### `riwo::http::basic_server_exchange::request_body` <a name="runtime-server-exchange-basic-server-exchange-request-body"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-request-body -->

Returns the borrowed body reader for this request.

#### `riwo::http::basic_server_exchange::response_body` <a name="runtime-server-exchange-basic-server-exchange-response-body"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-response-body -->

Returns the borrowed body writer for this response.

#### `riwo::http::basic_server_exchange::path_parameters` <a name="runtime-server-exchange-basic-server-exchange-path-parameters"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-path-parameters -->

Returns a borrowed collection of parameters captured by the matched route.

#### `riwo::http::basic_server_exchange::query_parameters` <a name="runtime-server-exchange-basic-server-exchange-query-parameters"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-query-parameters -->

Returns a borrowed collection of parsed query parameters.

#### `riwo::http::basic_server_exchange::path_parameter` <a name="runtime-server-exchange-basic-server-exchange-path-parameter"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-path-parameter -->

Looks up a named route parameter and returns an empty optional when absent.

#### `riwo::http::basic_server_exchange::query_parameter` <a name="runtime-server-exchange-basic-server-exchange-query-parameter"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-query-parameter -->

Looks up a named query parameter and returns an empty optional when absent.

#### `riwo::http::basic_server_exchange::find_session` <a name="runtime-server-exchange-basic-server-exchange-find-session"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-find-session -->

Looks up a valid application session using the incoming cookie without creating one.

#### `riwo::http::basic_server_exchange::session` <a name="runtime-server-exchange-basic-server-exchange-session"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-session -->

Refreshes and returns an existing session. With a manager attached, it can also create a session and schedule its cookie for the outgoing response. Call before sending the final response.

#### `riwo::http::basic_server_exchange::cancel` <a name="runtime-server-exchange-basic-server-exchange-cancel"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-cancel -->

Requests cancellation of the attached protocol stream.

#### `riwo::http::basic_server_exchange::get_executor` <a name="runtime-server-exchange-basic-server-exchange-get-executor"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-get-executor -->

Returns the executor associated with this object.

#### `riwo::http::basic_server_exchange::selected_protocol` <a name="runtime-server-exchange-basic-server-exchange-selected-protocol"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-selected-protocol -->

Returns the HTTP version selected for this exchange.

#### `riwo::http::basic_server_exchange::capabilities` <a name="runtime-server-exchange-basic-server-exchange-capabilities"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-capabilities -->

Returns operation capabilities reported by the current protocol stream.

#### `riwo::http::basic_server_exchange::remote_address` <a name="runtime-server-exchange-basic-server-exchange-remote-address"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-address -->

Formats the remote transport address when available.

#### `riwo::http::basic_server_exchange::remote_port` <a name="runtime-server-exchange-basic-server-exchange-remote-port"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-port -->

Returns the remote endpoint port or zero when the endpoint is unavailable.

#### `riwo::http::basic_server_exchange::remote_endpoint` <a name="runtime-server-exchange-basic-server-exchange-remote-endpoint"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-endpoint -->

Returns the remote endpoint or an error result if the stream cannot provide one.

#### `riwo::http::basic_server_exchange::local_endpoint` <a name="runtime-server-exchange-basic-server-exchange-local-endpoint"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-local-endpoint -->

Returns the local endpoint or an error result if the stream cannot provide one.

#### `riwo::http::basic_server_exchange::resource_root` <a name="runtime-server-exchange-basic-server-exchange-resource-root"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-resource-root -->

Returns a borrowed path for the configured server resource root.

#### `riwo::http::basic_server_exchange::extension` <a name="runtime-server-exchange-basic-server-exchange-extension"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-extension -->

Returns a borrowed protocol-extension pointer. A null pointer means the stream does not provide the requested extension.

## Errors and lifetimes <a name="errors"></a>

Check the completion error before using any returned channel or byte count. Keep the exchange and any borrowed body buffers alive until completion. Read or discard an incoming body according to the handler's connection-reuse needs.

## Related pages <a name="related"></a>

- [HTTP request handlers and responses](server-api.md)
- [HTTP routing, middleware and file responses](server-routing-api.md)
- [HTTP body readers, writers, sources and sinks](body-api.md)
- [HTTP server example](server-example.md)
