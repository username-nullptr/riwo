## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/server/server.h>`
- `<riwo/http/server/acceptor_wrap.h>`
- `<riwo/http/server/config.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

Call `bind()` before starting the accept loop with `start()`. Use the explicit service executor overload when handlers should run on a different executor from the listener. Use `serve()` to hand an already negotiated transport to the configured HTTP server. The listener-side error callback receives an error code; a service-side callback receives the affected exchange and exception.

## Declarations <a name="declarations"></a>

### `basic_acceptor_wrap` <a name="members-basic-acceptor-wrap"></a>

#### `riwo::http::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap -->

Type-erased acceptor that can return a TCP socket or an already negotiated transport.

#### `riwo::http::basic_acceptor_wrap::executor_type` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-executor-type"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_acceptor_wrap::executor_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-executor-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_acceptor_wrap::protocol_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-protocol-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-protocol-t -->

Names the TCP protocol type used for socket and acceptor setup.

#### `riwo::http::basic_acceptor_wrap::socket_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-socket-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-socket-t -->

Names the TCP socket type bound to the declared executor.

#### `riwo::http::basic_acceptor_wrap::transport_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-transport-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-transport-t -->

Alias for `basic_negotiated_transport<executor_t>` in this interface.

#### `riwo::http::basic_acceptor_wrap::acceptor_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor-t -->

Alias for `asio::basic_socket_acceptor<protocol_t, executor_t>` in this interface.

#### `riwo::http::basic_acceptor_wrap::accepted_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-accepted-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accepted-t -->

Variant reported by the acceptor. A successful accept can yield a TCP socket or an already negotiated transport.

#### `riwo::http::basic_acceptor_wrap::accept_handler_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-accept-handler-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accept-handler-t -->

Completion callback carrying an error code and the accepted transport variant.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-2"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-2 -->

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-3"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-3 -->

Moves an existing Asio TCP acceptor into the wrapper.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-4"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-4 -->

Moves a compatible acceptor implementation into the wrapper. Its accept callback must provide the declared result variant.

#### `riwo::http::basic_acceptor_wrap::~basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-destroy-basic-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-destroy-basic-acceptor-wrap -->

Releases resources held by the basic_acceptor_wrap object according to its ownership contract.

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-5"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-5 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_acceptor_wrap::operator =` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_acceptor_wrap::accept` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-accept"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accept -->

Starts asynchronous accept and passes the result variant and error to the handler.

#### `riwo::http::basic_acceptor_wrap::cancel` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-cancel"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-cancel -->

Cancels through the wrapped acceptor implementation.

#### `riwo::http::basic_acceptor_wrap::acceptor` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor -->

Returns a borrowed reference to the wrapped TCP acceptor. The mutable overload permits listener configuration.

#### `riwo::http::basic_acceptor_wrap::acceptor` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor-2"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor-2 -->

Returns a borrowed reference to the wrapped TCP acceptor. The mutable overload permits listener configuration.

#### `riwo::http::basic_acceptor_wrap::get_executor` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-get-executor"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-get-executor -->

Returns the executor associated with this object.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::acceptor_wrap` <a name="runtime-server-acceptor-wrap-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.acceptor-wrap -->

Default-executor specialization of `basic_acceptor_wrap`.

#### `riwo::http::basic_tcp_server` <a name="runtime-server-server-basic-tcp-server"></a>

<!-- signature:riwo.http.runtime.server-server.basic-tcp-server -->

Alias for `basic_server<Exec, ServiceExec>` in this interface.

#### `riwo::http::tcp_server` <a name="runtime-server-server-tcp-server"></a>

<!-- signature:riwo.http.runtime.server-server.tcp-server -->

Default-executor specialization of `basic_tcp_server`.

### `v1_config` <a name="members-v1-config"></a>

#### `riwo::http::v1_config` <a name="runtime-server-config-v1-config"></a>

<!-- signature:riwo.http.runtime.server-config.v1-config -->

Settings for HTTP/1 request dispatch.

#### `riwo::http::v1_config::max_pipeline_depth` <a name="runtime-server-config-v1-config-max-pipeline-depth"></a>

<!-- signature:riwo.http.runtime.server-config.v1-config-max-pipeline-depth -->

The current HTTP/1 server requires a value of 1. Other depths are rejected as unsupported.

### `default_response_config` <a name="members-default-response-config"></a>

#### `riwo::http::default_response_config` <a name="runtime-server-config-default-response-config"></a>

<!-- signature:riwo.http.runtime.server-config.default-response-config -->

Controls automatic fallback responses and their HTML bodies.

#### `riwo::http::default_response_config::enabled` <a name="runtime-server-config-default-response-config-enabled"></a>

<!-- signature:riwo.http.runtime.server-config.default-response-config-enabled -->

Enables generation of default error or fallback response content.

#### `riwo::http::default_response_config::html` <a name="runtime-server-config-default-response-config-html"></a>

<!-- signature:riwo.http.runtime.server-config.default-response-config-html -->

Chooses the HTML form for generated responses when default responses are enabled.

### `server_compression_config` <a name="members-server-compression-config"></a>

#### `riwo::http::server_compression_config` <a name="runtime-server-config-server-compression-config"></a>

<!-- signature:riwo.http.runtime.server-config.server-compression-config -->

Controls automatic gzip eligibility for server responses.

#### `riwo::http::server_compression_config::enabled` <a name="runtime-server-config-server-compression-config-enabled"></a>

<!-- signature:riwo.http.runtime.server-config.server-compression-config-enabled -->

Allows automatic gzip on eligible responses if negotiated and available in this build.

#### `riwo::http::server_compression_config::minimum_size` <a name="runtime-server-config-server-compression-config-minimum-size"></a>

<!-- signature:riwo.http.runtime.server-config.server-compression-config-minimum-size -->

Minimum body size eligible for automatic compression.

### `server_config` <a name="members-server-config"></a>

#### `riwo::http::server_config::protocols` <a name="runtime-server-config-server-config-protocols"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-protocols -->

Controls HTTP versions the listener will accept.

#### `riwo::http::server_config::timeout` <a name="runtime-server-config-server-config-timeout"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-timeout -->

Timeout policy used by server connections and operations.

#### `riwo::http::server_config::request_limits` <a name="runtime-server-config-server-config-request-limits"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-request-limits -->

Limits applied when parsing requests and incoming message bodies.

#### `riwo::http::server_config::sessions` <a name="runtime-server-config-server-config-sessions"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-sessions -->

Policy for application sessions and their cookies.

#### `riwo::http::server_config::default_responses` <a name="runtime-server-config-server-config-default-responses"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-default-responses -->

Controls generation and formatting of fallback responses.

#### `riwo::http::server_config::compression` <a name="runtime-server-config-server-config-compression"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-compression -->

Controls eligibility for automatic gzip responses.

#### `riwo::http::server_config::resource_root` <a name="runtime-server-config-server-config-resource-root"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-resource-root -->

Application resource root exposed through server exchanges.

#### `riwo::http::server_config::v1` <a name="runtime-server-config-server-config-v1"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-v1 -->

HTTP/1-specific dispatch settings.

#### `riwo::http::server_config::v2` <a name="runtime-server-config-server-config-v2"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-v2 -->

HTTP/2-specific settings, present only in builds with HTTP/2 support.

### Concept constraints <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::request_handler` <a name="runtime-server-server-concepts-request-handler"></a>

<!-- signature:riwo.http.runtime.server-server.concepts-request-handler -->

Accepts a callable that takes a server exchange reference and returns an awaitable whose result is void.

### `basic_server` <a name="members-basic-server"></a>

#### `riwo::http::basic_server::executor_type` <a name="runtime-server-server-basic-server-executor-type"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_server::executor_t` <a name="runtime-server-server-basic-server-executor-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_server::service_executor_t` <a name="runtime-server-server-basic-server-service-executor-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-service-executor-t -->

Names the executor type used to dispatch connection and request work.

#### `riwo::http::basic_server::config_t` <a name="runtime-server-server-basic-server-config-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-config-t -->

Alias for `server_config` in this interface.

#### `riwo::http::basic_server::protocol_t` <a name="runtime-server-server-basic-server-protocol-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-protocol-t -->

Names the TCP protocol type used for socket and acceptor setup.

#### `riwo::http::basic_server::socket_t` <a name="runtime-server-server-basic-server-socket-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-socket-t -->

Names the TCP socket type bound to the declared executor.

#### `riwo::http::basic_server::negotiated_transport_t` <a name="runtime-server-server-basic-server-negotiated-transport-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-negotiated-transport-t -->

Alias for `basic_negotiated_transport<executor_t>` in this interface.

#### `riwo::http::basic_server::acceptor_wrap_t` <a name="runtime-server-server-basic-server-acceptor-wrap-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap-t -->

Alias for `basic_acceptor_wrap<executor_t>` in this interface.

#### `riwo::http::basic_server::acceptor_t` <a name="runtime-server-server-basic-server-acceptor-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-t -->

Alias for `acceptor_wrap_t::acceptor_t` in this interface.

#### `riwo::http::basic_server::endpoint_wrapper_t` <a name="runtime-server-server-basic-server-endpoint-wrapper-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-endpoint-wrapper-t -->

Alias for `basic_endpoint_wrapper<protocol_t>` in this interface.

#### `riwo::http::basic_server::context_t` <a name="runtime-server-server-basic-server-context-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-context-t -->

Names the server exchange bound to the service executor.

#### `riwo::http::basic_server::request_handler_t` <a name="runtime-server-server-basic-server-request-handler-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-request-handler-t -->

Stores a coroutine handler taking a server exchange reference.

#### `riwo::http::basic_server::middleware_t` <a name="runtime-server-server-basic-server-middleware-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-middleware-t -->

Alias for `basic_middleware<service_executor_t>` in this interface.

#### `riwo::http::basic_server::middleware_ptr` <a name="runtime-server-server-basic-server-middleware-ptr"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-middleware-ptr -->

Shared ownership alias for `middleware_t::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server::controller_t` <a name="runtime-server-server-basic-server-controller-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-controller-t -->

Alias for `basic_controller<service_executor_t>` in this interface.

#### `riwo::http::basic_server::controller_ptr` <a name="runtime-server-server-basic-server-controller-ptr"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-controller-ptr -->

Shared ownership alias for `controller_t::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_server::server_error_handler_t` <a name="runtime-server-server-basic-server-server-error-handler-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-server-error-handler-t -->

Stores a callback accepting the listener error code.

#### `riwo::http::basic_server::service_error_handler_t` <a name="runtime-server-server-basic-server-service-error-handler-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-service-error-handler-t -->

Stores a callback accepting the exchange and service exception.

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server -->

Initializes this object with the supplied configuration.

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-2 -->

Initializes this object with the supplied configuration.

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-3"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-3 -->

Moves a supplied acceptor wrapper into the new listener.

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-4"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-4 -->

Moves a supplied acceptor wrapper into the new listener.

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-5"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-5 -->

Constructs the TLS-enabled listener with the supplied shared context and HTTP server configuration. Available in builds with OpenSSL support.

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-6"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-6 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_server::operator =` <a name="runtime-server-server-basic-server-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_server::on_request` <a name="runtime-server-server-basic-server-on-request"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-request -->

Registers the supplied coroutine and route-specific middleware for a runtime method and path.

#### `riwo::http::basic_server::on_request` <a name="runtime-server-server-basic-server-on-request-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-request-2 -->

Registers the supplied controller for the compile-time method list at this path. A null controller is rejected.

#### `riwo::http::basic_server::on_server_error` <a name="runtime-server-server-basic-server-on-server-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-server-error -->

Registers a callback for listener-side errors.

#### `riwo::http::basic_server::on_service_error` <a name="runtime-server-server-basic-server-on-service-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-service-error -->

Registers a callback for service exceptions. The context reference is borrowed for the callback.

#### `riwo::http::basic_server::use` <a name="runtime-server-server-basic-server-use"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-use -->

Adds middleware to the server-wide middleware chain. A null pointer is rejected.

#### `riwo::http::basic_server::set_config` <a name="runtime-server-server-basic-server-set-config"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-set-config -->

Replaces the configured server policy for subsequent server work.

#### `riwo::http::basic_server::on_default` <a name="runtime-server-server-basic-server-on-default"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-default -->

Installs the coroutine handler for requests that do not select a registered route.

#### `riwo::http::basic_server::unbound_request` <a name="runtime-server-server-basic-server-unbound-request"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-unbound-request -->

Removes bindings for the specified route path.

#### `riwo::http::basic_server::unbound_server_error` <a name="runtime-server-server-basic-server-unbound-server-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-unbound-server-error -->

Clears the listener-side error handler.

#### `riwo::http::basic_server::unbound_service_error` <a name="runtime-server-server-basic-server-unbound-service-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-unbound-service-error -->

Clears the service exception handler.

#### `riwo::http::basic_server::bind` <a name="runtime-server-server-basic-server-bind"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-bind -->

Binds the listener to the supplied endpoint. Bind before starting the accept loop. Failure throws riwo::system_error.

#### `riwo::http::basic_server::bind` <a name="runtime-server-server-basic-server-bind-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-bind-2 -->

Binds the listener to the supplied endpoint. Bind before starting the accept loop. Failure is written to error.

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start -->

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure throws riwo::system_error.

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-2 -->

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-3"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-3 -->

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-4"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-4 -->

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure throws riwo::system_error.

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-5"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-5 -->

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-6"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-6 -->

Starts accepting connections with the requested or default listen backlog. Overloads accepting a service executor select where connection handling runs. Failure is written to error.

#### `riwo::http::basic_server::serve` <a name="runtime-server-server-basic-server-serve"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-serve -->

Moves an already negotiated transport into server processing instead of accepting it on the listener. Failure throws riwo::system_error.

#### `riwo::http::basic_server::serve` <a name="runtime-server-server-basic-server-serve-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-serve-2 -->

Moves an already negotiated transport into server processing instead of accepting it on the listener. Failure is written to error.

#### `riwo::http::basic_server::cancel` <a name="runtime-server-server-basic-server-cancel"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-cancel -->

Stops the server using the same shutdown path as stop().

#### `riwo::http::basic_server::stop` <a name="runtime-server-server-basic-server-stop"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-stop -->

Stops the accept loop and closes managed server work through the implementation's shutdown path.

#### `riwo::http::basic_server::config` <a name="runtime-server-server-basic-server-config"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-config -->

Returns a copy of the server configuration.

#### `riwo::http::basic_server::acceptor` <a name="runtime-server-server-basic-server-acceptor"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor -->

Returns a borrowed reference to the underlying TCP acceptor.

#### `riwo::http::basic_server::acceptor` <a name="runtime-server-server-basic-server-acceptor-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-2 -->

Returns a borrowed reference to the underlying TCP acceptor.

#### `riwo::http::basic_server::acceptor_wrap` <a name="runtime-server-server-basic-server-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap -->

Returns a borrowed reference to the acceptor wrapper used by the listener.

#### `riwo::http::basic_server::acceptor_wrap` <a name="runtime-server-server-basic-server-acceptor-wrap-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap-2 -->

Returns a borrowed reference to the acceptor wrapper used by the listener.

#### `riwo::http::basic_server::get_executor` <a name="runtime-server-server-basic-server-get-executor"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-get-executor -->

Returns the executor associated with this object.

#### `riwo::http::basic_server::get_service_executor` <a name="runtime-server-server-basic-server-get-service-executor"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-get-service-executor -->

Returns the executor used by service operations.

## Errors and lifetimes <a name="errors"></a>

The throwing overloads of `bind()`, `start()`, and `serve()` convert failure to a system exception. Their `error_code` overloads return the failure explicitly. `acceptor()` and `acceptor_wrap()` return references to server state. Changing or moving the server can invalidate those references.

## Related pages <a name="related"></a>

- [HTTP request handlers and responses](server-api.md)
- [HTTP routing, middleware and file responses](server-routing-api.md)
- [HTTP transports, sessions and exchanges](transport-session-api.md)
- [HTTP custom acceptor example](server-acceptor-example.md)
