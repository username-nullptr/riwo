## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/server/server.h>`
- `<riwo/http/server/acceptor_wrap.h>`
- `<riwo/http/server/config.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

Call `bind()` before starting the accept loop with `start()`. Use the explicit service executor overload when handlers should run on a different executor from the listener. Use `serve()` to hand an already negotiated transport to the configured HTTP server. The listener-side error callback receives an error code; a service-side callback receives the affected exchange and exception.

## Declarations {#declarations}

### `basic_acceptor_wrap` {#members-basic-acceptor-wrap}

#### `riwo::http::basic_acceptor_wrap` {#runtime-server-acceptor-wrap-basic-acceptor-wrap}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap}}

Type-erased acceptor that can return a TCP socket or an already negotiated transport.

#### `riwo::http::basic_acceptor_wrap::executor_type` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-executor-type}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_acceptor_wrap::executor_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-executor-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_acceptor_wrap::protocol_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-protocol-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-protocol-t}}

Names the TCP protocol type used for socket and acceptor setup.

#### `riwo::http::basic_acceptor_wrap::socket_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-socket-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-socket-t}}

Names the TCP socket type bound to the declared executor.

#### `riwo::http::basic_acceptor_wrap::transport_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-transport-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-transport-t}}

Alias for `basic_negotiated_transport<executor_t>` in this interface.

#### `riwo::http::basic_acceptor_wrap::acceptor_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor-t}}

Alias for `asio::basic_socket_acceptor<protocol_t, executor_t>` in this interface.

#### `riwo::http::basic_acceptor_wrap::accepted_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-accepted-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accepted-t}}

Variant reported by the acceptor. A successful accept can yield a TCP socket or an already negotiated transport.

#### `riwo::http::basic_acceptor_wrap::accept_handler_t` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-accept-handler-t}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accept-handler-t}}

Completion callback carrying an error code and the accepted transport variant.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-2}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-2}}

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-3}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-3}}

Moves an existing Asio TCP acceptor into the wrapper.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-4}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-4}}

Moves a compatible acceptor implementation into the wrapper. Its accept callback must provide the declared result variant.

#### `riwo::http::basic_acceptor_wrap::~basic_acceptor_wrap` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-destroy-basic-acceptor-wrap}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-destroy-basic-acceptor-wrap}}

Releases resources held by the basic_acceptor_wrap object according to its ownership contract.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-5}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-5}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_acceptor_wrap::operator =` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-operator-assign}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-operator-assign}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_acceptor_wrap::accept` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-accept}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accept}}

Starts asynchronous accept and passes the result variant and error to the handler.

#### `riwo::http::basic_acceptor_wrap::cancel` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-cancel}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-cancel}}

Cancels through the wrapped acceptor implementation.

#### `riwo::http::basic_acceptor_wrap::acceptor` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor}}

Returns a borrowed reference to the wrapped TCP acceptor. The mutable overload permits listener configuration.

#### `riwo::http::basic_acceptor_wrap::acceptor` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor-2}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor-2}}

Returns a borrowed reference to the wrapped TCP acceptor. The mutable overload permits listener configuration.

#### `riwo::http::basic_acceptor_wrap::get_executor` {#runtime-server-acceptor-wrap-basic-acceptor-wrap-get-executor}

{{signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-get-executor}}

Returns the executor associated with this object.

### Types and free functions {#members-types-and-free-functions}

#### `riwo::http::acceptor_wrap` {#runtime-server-acceptor-wrap-acceptor-wrap}

{{signature:riwo.http.runtime.server-acceptor-wrap.acceptor-wrap}}

Default-executor specialization of `basic_acceptor_wrap`.

#### `riwo::http::basic_tcp_server` {#runtime-server-server-basic-tcp-server}

{{signature:riwo.http.runtime.server-server.basic-tcp-server}}

Alias for `basic_server<Exec, ServiceExec>` in this interface.

#### `riwo::http::tcp_server` {#runtime-server-server-tcp-server}

{{signature:riwo.http.runtime.server-server.tcp-server}}

Default-executor specialization of `basic_tcp_server`.

### `v1_config` {#members-v1-config}

#### `riwo::http::v1_config` {#runtime-server-config-v1-config}

{{signature:riwo.http.runtime.server-config.v1-config}}

Settings for HTTP/1 request dispatch.

#### `riwo::http::v1_config::max_pipeline_depth` {#runtime-server-config-v1-config-max-pipeline-depth}

{{signature:riwo.http.runtime.server-config.v1-config-max-pipeline-depth}}

The current HTTP/1 server requires a value of 1. Other depths are rejected as unsupported.

### `default_response_config` {#members-default-response-config}

#### `riwo::http::default_response_config` {#runtime-server-config-default-response-config}

{{signature:riwo.http.runtime.server-config.default-response-config}}

Controls automatic fallback responses and their HTML bodies.

#### `riwo::http::default_response_config::enabled` {#runtime-server-config-default-response-config-enabled}

{{signature:riwo.http.runtime.server-config.default-response-config-enabled}}

Enables generation of default error or fallback response content.

#### `riwo::http::default_response_config::html` {#runtime-server-config-default-response-config-html}

{{signature:riwo.http.runtime.server-config.default-response-config-html}}

Chooses the HTML form for generated responses when default responses are enabled.

### `server_compression_config` {#members-server-compression-config}

#### `riwo::http::server_compression_config` {#runtime-server-config-server-compression-config}

{{signature:riwo.http.runtime.server-config.server-compression-config}}

Controls automatic gzip eligibility for server responses.

#### `riwo::http::server_compression_config::enabled` {#runtime-server-config-server-compression-config-enabled}

{{signature:riwo.http.runtime.server-config.server-compression-config-enabled}}

Allows automatic gzip on eligible responses if negotiated and available in this build.

#### `riwo::http::server_compression_config::minimum_size` {#runtime-server-config-server-compression-config-minimum-size}

{{signature:riwo.http.runtime.server-config.server-compression-config-minimum-size}}

Minimum body size eligible for automatic compression.

### `server_config` {#members-server-config}

#### `riwo::http::server_config::protocols` {#runtime-server-config-server-config-protocols}

{{signature:riwo.http.runtime.server-config.server-config-protocols}}

Controls HTTP versions the listener will accept.

#### `riwo::http::server_config::timeout` {#runtime-server-config-server-config-timeout}

{{signature:riwo.http.runtime.server-config.server-config-timeout}}

Timeout policy used by server connections and operations.

#### `riwo::http::server_config::request_limits` {#runtime-server-config-server-config-request-limits}

{{signature:riwo.http.runtime.server-config.server-config-request-limits}}

Limits applied when parsing requests and incoming message bodies.

#### `riwo::http::server_config::sessions` {#runtime-server-config-server-config-sessions}

{{signature:riwo.http.runtime.server-config.server-config-sessions}}

Policy for application sessions and their cookies.

#### `riwo::http::server_config::default_responses` {#runtime-server-config-server-config-default-responses}

{{signature:riwo.http.runtime.server-config.server-config-default-responses}}

Controls generation and formatting of fallback responses.

#### `riwo::http::server_config::compression` {#runtime-server-config-server-config-compression}

{{signature:riwo.http.runtime.server-config.server-config-compression}}

Controls eligibility for automatic gzip responses.

#### `riwo::http::server_config::resource_root` {#runtime-server-config-server-config-resource-root}

{{signature:riwo.http.runtime.server-config.server-config-resource-root}}

Application resource root exposed through server exchanges.

#### `riwo::http::server_config::v1` {#runtime-server-config-server-config-v1}

{{signature:riwo.http.runtime.server-config.server-config-v1}}

HTTP/1-specific dispatch settings.

#### `riwo::http::server_config::v2` {#runtime-server-config-server-config-v2}

{{signature:riwo.http.runtime.server-config.server-config-v2}}

HTTP/2-specific settings, present only in builds with HTTP/2 support.

### Concept constraints {#members-concept-constraints}

#### `riwo::http::concepts::request_handler` {#runtime-server-server-concepts-request-handler}

{{signature:riwo.http.runtime.server-server.concepts-request-handler}}

Accepts a callable that takes a server exchange reference and returns an awaitable whose result is void.

### `basic_server` {#members-basic-server}

#### `riwo::http::basic_server::executor_type` {#runtime-server-server-basic-server-executor-type}

{{signature:riwo.http.runtime.server-server.basic-server-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_server::executor_t` {#runtime-server-server-basic-server-executor-t}

{{signature:riwo.http.runtime.server-server.basic-server-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_server::service_executor_t` {#runtime-server-server-basic-server-service-executor-t}

{{signature:riwo.http.runtime.server-server.basic-server-service-executor-t}}

Names the executor type used to dispatch connection and request work.

#### `riwo::http::basic_server::config_t` {#runtime-server-server-basic-server-config-t}

{{signature:riwo.http.runtime.server-server.basic-server-config-t}}

Alias for `server_config` in this interface.

#### `riwo::http::basic_server::protocol_t` {#runtime-server-server-basic-server-protocol-t}

{{signature:riwo.http.runtime.server-server.basic-server-protocol-t}}

Names the TCP protocol type used for socket and acceptor setup.

#### `riwo::http::basic_server::socket_t` {#runtime-server-server-basic-server-socket-t}

{{signature:riwo.http.runtime.server-server.basic-server-socket-t}}

Names the TCP socket type bound to the declared executor.

#### `riwo::http::basic_server::negotiated_transport_t` {#runtime-server-server-basic-server-negotiated-transport-t}

{{signature:riwo.http.runtime.server-server.basic-server-negotiated-transport-t}}

Alias for `basic_negotiated_transport<executor_t>` in this interface.

#### `riwo::http::basic_server::acceptor_wrap_t` {#runtime-server-server-basic-server-acceptor-wrap-t}

{{signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap-t}}

Alias for `basic_acceptor_wrap<executor_t>` in this interface.

#### `riwo::http::basic_server::acceptor_t` {#runtime-server-server-basic-server-acceptor-t}

{{signature:riwo.http.runtime.server-server.basic-server-acceptor-t}}

Alias for `acceptor_wrap_t::acceptor_t` in this interface.

#### `riwo::http::basic_server::endpoint_wrapper_t` {#runtime-server-server-basic-server-endpoint-wrapper-t}

{{signature:riwo.http.runtime.server-server.basic-server-endpoint-wrapper-t}}

Alias for `basic_endpoint_wrapper<protocol_t>` in this interface.

#### `riwo::http::basic_server::context_t` {#runtime-server-server-basic-server-context-t}

{{signature:riwo.http.runtime.server-server.basic-server-context-t}}

Names the server exchange bound to the service executor.

#### `riwo::http::basic_server::request_handler_t` {#runtime-server-server-basic-server-request-handler-t}

{{signature:riwo.http.runtime.server-server.basic-server-request-handler-t}}

Stores a coroutine handler taking a server exchange reference.

#### `riwo::http::basic_server::middleware_t` {#runtime-server-server-basic-server-middleware-t}

{{signature:riwo.http.runtime.server-server.basic-server-middleware-t}}

Alias for `basic_middleware<service_executor_t>` in this interface.

#### `riwo::http::basic_server::middleware_ptr` {#runtime-server-server-basic-server-middleware-ptr}

{{signature:riwo.http.runtime.server-server.basic-server-middleware-ptr}}

Shared ownership alias for `middleware_t::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server::controller_t` {#runtime-server-server-basic-server-controller-t}

{{signature:riwo.http.runtime.server-server.basic-server-controller-t}}

Alias for `basic_controller<service_executor_t>` in this interface.

#### `riwo::http::basic_server::controller_ptr` {#runtime-server-server-basic-server-controller-ptr}

{{signature:riwo.http.runtime.server-server.basic-server-controller-ptr}}

Shared ownership alias for `controller_t::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server::server_error_handler_t` {#runtime-server-server-basic-server-server-error-handler-t}

{{signature:riwo.http.runtime.server-server.basic-server-server-error-handler-t}}

Stores a callback accepting the listener error code.

#### `riwo::http::basic_server::service_error_handler_t` {#runtime-server-server-basic-server-service-error-handler-t}

{{signature:riwo.http.runtime.server-server.basic-server-service-error-handler-t}}

Stores a callback accepting the exchange and service exception.

#### `riwo::http::basic_server::basic_server` {#runtime-server-server-basic-server}

{{signature:riwo.http.runtime.server-server.basic-server}}

Initializes this object with the supplied configuration.

#### `riwo::http::basic_server::basic_server` {#runtime-server-server-basic-server-2}

{{signature:riwo.http.runtime.server-server.basic-server-2}}

Initializes this object with the supplied configuration.

#### `riwo::http::basic_server::basic_server` {#runtime-server-server-basic-server-3}

{{signature:riwo.http.runtime.server-server.basic-server-3}}

Moves a supplied acceptor wrapper into the new listener.

#### `riwo::http::basic_server::basic_server` {#runtime-server-server-basic-server-4}

{{signature:riwo.http.runtime.server-server.basic-server-4}}

Moves a supplied acceptor wrapper into the new listener.

#### `riwo::http::basic_server::basic_server` {#runtime-server-server-basic-server-5}

{{signature:riwo.http.runtime.server-server.basic-server-5}}

Constructs the TLS-enabled listener with the supplied shared context and HTTP server configuration. Available in builds with OpenSSL support.

#### `riwo::http::basic_server::basic_server` {#runtime-server-server-basic-server-6}

{{signature:riwo.http.runtime.server-server.basic-server-6}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_server::operator =` {#runtime-server-server-basic-server-operator-assign}

{{signature:riwo.http.runtime.server-server.basic-server-operator-assign}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_server::on_request` {#runtime-server-server-basic-server-on-request}

{{signature:riwo.http.runtime.server-server.basic-server-on-request}}

Registers the supplied coroutine and route-specific middleware for a runtime method and path.

#### `riwo::http::basic_server::on_request` {#runtime-server-server-basic-server-on-request-2}

{{signature:riwo.http.runtime.server-server.basic-server-on-request-2}}

Registers the supplied controller for the compile-time method list at this path. A null controller is rejected.

#### `riwo::http::basic_server::on_server_error` {#runtime-server-server-basic-server-on-server-error}

{{signature:riwo.http.runtime.server-server.basic-server-on-server-error}}

Registers a callback for listener-side errors.

#### `riwo::http::basic_server::on_service_error` {#runtime-server-server-basic-server-on-service-error}

{{signature:riwo.http.runtime.server-server.basic-server-on-service-error}}

Registers a callback for service exceptions. The context reference is borrowed for the callback.

#### `riwo::http::basic_server::use` {#runtime-server-server-basic-server-use}

{{signature:riwo.http.runtime.server-server.basic-server-use}}

Adds middleware to the server-wide middleware chain. A null pointer is rejected.

#### `riwo::http::basic_server::set_config` {#runtime-server-server-basic-server-set-config}

{{signature:riwo.http.runtime.server-server.basic-server-set-config}}

Replaces the configured server policy for subsequent server work.

#### `riwo::http::basic_server::on_default` {#runtime-server-server-basic-server-on-default}

{{signature:riwo.http.runtime.server-server.basic-server-on-default}}

Installs the coroutine handler for requests that do not select a registered route.

#### `riwo::http::basic_server::unbound_request` {#runtime-server-server-basic-server-unbound-request}

{{signature:riwo.http.runtime.server-server.basic-server-unbound-request}}

Removes bindings for the specified route path.

#### `riwo::http::basic_server::unbound_server_error` {#runtime-server-server-basic-server-unbound-server-error}

{{signature:riwo.http.runtime.server-server.basic-server-unbound-server-error}}

Clears the listener-side error handler.

#### `riwo::http::basic_server::unbound_service_error` {#runtime-server-server-basic-server-unbound-service-error}

{{signature:riwo.http.runtime.server-server.basic-server-unbound-service-error}}

Clears the service exception handler.

#### `riwo::http::basic_server::bind` {#runtime-server-server-basic-server-bind}

{{signature:riwo.http.runtime.server-server.basic-server-bind}}

Binds the listener to the supplied endpoint. Bind before starting the accept loop. Failure throws riwo::system_error.

#### `riwo::http::basic_server::bind` {#runtime-server-server-basic-server-bind-2}

{{signature:riwo.http.runtime.server-server.basic-server-bind-2}}

Binds the listener to the supplied endpoint. Bind before starting the accept loop. Failure is written to error.

#### `riwo::http::basic_server::start` {#runtime-server-server-basic-server-start}

{{signature:riwo.http.runtime.server-server.basic-server-start}}

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure throws riwo::system_error.

#### `riwo::http::basic_server::start` {#runtime-server-server-basic-server-start-2}

{{signature:riwo.http.runtime.server-server.basic-server-start-2}}

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::start` {#runtime-server-server-basic-server-start-3}

{{signature:riwo.http.runtime.server-server.basic-server-start-3}}

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::start` {#runtime-server-server-basic-server-start-4}

{{signature:riwo.http.runtime.server-server.basic-server-start-4}}

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure throws riwo::system_error.

#### `riwo::http::basic_server::start` {#runtime-server-server-basic-server-start-5}

{{signature:riwo.http.runtime.server-server.basic-server-start-5}}

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::start` {#runtime-server-server-basic-server-start-6}

{{signature:riwo.http.runtime.server-server.basic-server-start-6}}

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::serve` {#runtime-server-server-basic-server-serve}

{{signature:riwo.http.runtime.server-server.basic-server-serve}}

Moves an already negotiated transport into server processing instead of accepting it on the listener. Failure throws riwo::system_error.

#### `riwo::http::basic_server::serve` {#runtime-server-server-basic-server-serve-2}

{{signature:riwo.http.runtime.server-server.basic-server-serve-2}}

Moves an already negotiated transport into server processing instead of accepting it on the listener. Failure is written to error.

#### `riwo::http::basic_server::cancel` {#runtime-server-server-basic-server-cancel}

{{signature:riwo.http.runtime.server-server.basic-server-cancel}}

Stops the server using the same shutdown path as stop().

#### `riwo::http::basic_server::stop` {#runtime-server-server-basic-server-stop}

{{signature:riwo.http.runtime.server-server.basic-server-stop}}

Stops the accept loop and closes managed server work through the implementation's shutdown path.

#### `riwo::http::basic_server::config` {#runtime-server-server-basic-server-config}

{{signature:riwo.http.runtime.server-server.basic-server-config}}

Returns a copy of the server configuration.

#### `riwo::http::basic_server::acceptor` {#runtime-server-server-basic-server-acceptor}

{{signature:riwo.http.runtime.server-server.basic-server-acceptor}}

Returns a borrowed reference to the underlying TCP acceptor.

#### `riwo::http::basic_server::acceptor` {#runtime-server-server-basic-server-acceptor-2}

{{signature:riwo.http.runtime.server-server.basic-server-acceptor-2}}

Returns a borrowed reference to the underlying TCP acceptor.

#### `riwo::http::basic_server::acceptor_wrap` {#runtime-server-server-basic-server-acceptor-wrap}

{{signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap}}

Returns a borrowed reference to the acceptor wrapper used by the listener.

#### `riwo::http::basic_server::acceptor_wrap` {#runtime-server-server-basic-server-acceptor-wrap-2}

{{signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap-2}}

Returns a borrowed reference to the acceptor wrapper used by the listener.

#### `riwo::http::basic_server::get_executor` {#runtime-server-server-basic-server-get-executor}

{{signature:riwo.http.runtime.server-server.basic-server-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::basic_server::get_service_executor` {#runtime-server-server-basic-server-get-service-executor}

{{signature:riwo.http.runtime.server-server.basic-server-get-service-executor}}

Returns the executor used by service operations.

## Errors and lifetimes {#errors}

The throwing overloads of `bind()`, `start()`, and `serve()` convert failure to a system exception. Their `error_code` overloads return the failure explicitly. `acceptor()` and `acceptor_wrap()` return references to server state. Changing or moving the server can invalidate those references.

## Related pages {#related}

- {{page:api.http.server}}
- {{page:api.http.server-routing}}
- {{page:api.http.transport}}
- {{page:http.example.server-acceptor}}
