## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/transport/connect_options.h>`
- `<riwo/http/transport/connector.h>`
- `<riwo/http/transport/negotiated_transport.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

Build a `connect_request` with the destination, protocol policy, proxy and TLS settings. A connector returns the negotiated HTTP version with its byte stream, metadata and any bytes already consumed during negotiation. Pass `initial_input` along when handing off the stream to a session.

## Declarations {#declarations}

### `proxy_type` {#members-proxy-type}

#### `riwo::http::proxy_type::automatic` {#runtime-transport-connect-options-proxy-type-automatic}

{{signature:riwo.http.runtime.transport-connect-options.proxy-type-automatic}}

Chooses the proxy protocol from the configured proxy URL when possible.

#### `riwo::http::proxy_type::http` {#runtime-transport-connect-options-proxy-type-http}

{{signature:riwo.http.runtime.transport-connect-options.proxy-type-http}}

Selects an HTTP forward proxy or tunnel as appropriate for the target.

#### `riwo::http::proxy_type::socks5` {#runtime-transport-connect-options-proxy-type-socks5}

{{signature:riwo.http.runtime.transport-connect-options.proxy-type-socks5}}

Selects SOCKS5 negotiation.

### `proxy_policy` {#members-proxy-policy}

#### `riwo::http::proxy_policy::forward_proxy` {#runtime-transport-connect-options-proxy-policy-forward-proxy}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-forward-proxy}}

Optional proxy URL to use when connecting.

#### `riwo::http::proxy_policy::type` {#runtime-transport-connect-options-proxy-policy-type}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-type}}

Chooses how to interpret or override the proxy protocol.

#### `riwo::http::proxy_policy::use_environment` {#runtime-transport-connect-options-proxy-policy-use-environment}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-use-environment}}

Allows discovery of proxy settings from the process environment.

#### `riwo::http::proxy_policy::no_proxy` {#runtime-transport-connect-options-proxy-policy-no-proxy}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-no-proxy}}

Contains host rules for connecting without the proxy.

#### `riwo::http::proxy_policy::username` {#runtime-transport-connect-options-proxy-policy-username}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-username}}

Optional username sent to the selected proxy mechanism.

#### `riwo::http::proxy_policy::password` {#runtime-transport-connect-options-proxy-policy-password}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-password}}

Optional password sent to the selected proxy mechanism.

#### `riwo::http::proxy_policy::authorization` {#runtime-transport-connect-options-proxy-policy-authorization}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-authorization}}

Optional explicit authorization value for an HTTP proxy.

### `tls_policy` {#members-tls-policy}

#### `riwo::http::tls_policy::certificate_authority_file` {#runtime-transport-connect-options-tls-policy-certificate-authority-file}

{{signature:riwo.http.runtime.transport-connect-options.tls-policy-certificate-authority-file}}

Optional certificate authority file for peer verification.

#### `riwo::http::tls_policy::verify_peer` {#runtime-transport-connect-options-tls-policy-verify-peer}

{{signature:riwo.http.runtime.transport-connect-options.tls-policy-verify-peer}}

Enables verification of peer certificates. Defaults to true.

### `connect_request` {#members-connect-request}

#### `riwo::http::connect_request::scheme` {#runtime-transport-connector-connect-request-scheme}

{{signature:riwo.http.runtime.transport-connector.connect-request-scheme}}

Destination scheme that determines whether to use cleartext or TLS.

#### `riwo::http::connect_request::host` {#runtime-transport-connector-connect-request-host}

{{signature:riwo.http.runtime.transport-connector.connect-request-host}}

Destination host used for resolution and connection negotiation.

#### `riwo::http::connect_request::port` {#runtime-transport-connector-connect-request-port}

{{signature:riwo.http.runtime.transport-connector.connect-request-port}}

Destination TCP port supplied to the connector.

#### `riwo::http::connect_request::protocols` {#runtime-transport-connector-connect-request-protocols}

{{signature:riwo.http.runtime.transport-connector.connect-request-protocols}}

HTTP versions the caller permits or requires.

#### `riwo::http::connect_request::proxy` {#runtime-transport-connector-connect-request-proxy}

{{signature:riwo.http.runtime.transport-connector.connect-request-proxy}}

Policy for proxy selection, bypass rules and proxy authentication.

#### `riwo::http::connect_request::tls` {#runtime-transport-connector-connect-request-tls}

{{signature:riwo.http.runtime.transport-connector.connect-request-tls}}

Peer verification and trust policy for TLS connections.

#### `riwo::http::connect_request::deadline` {#runtime-transport-connector-connect-request-deadline}

{{signature:riwo.http.runtime.transport-connector.connect-request-deadline}}

Connection establishment and negotiation time budget.

#### `riwo::http::connect_request::local_bind` {#runtime-transport-connector-connect-request-local-bind}

{{signature:riwo.http.runtime.transport-connector.connect-request-local-bind}}

Optional local binding for the underlying socket.

### `basic_transport_connector` {#members-basic-transport-connector}

#### `riwo::http::basic_transport_connector::executor_type` {#runtime-transport-connector-basic-transport-connector-executor-type}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_transport_connector::executor_t` {#runtime-transport-connector-basic-transport-connector-executor-t}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_transport_connector::result_t` {#runtime-transport-connector-basic-transport-connector-result-t}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-result-t}}

Names the negotiated transport carried by a connection result.

#### `riwo::http::basic_transport_connector::connect_handler_t` {#runtime-transport-connector-basic-transport-connector-connect-handler-t}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-handler-t}}

Completion callback carrying an error code and the negotiated transport.

#### `riwo::http::basic_transport_connector::basic_transport_connector` {#runtime-transport-connector-basic-transport-connector}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector}}

Initializes the basic_transport_connector object in its default state.

#### `riwo::http::basic_transport_connector::~basic_transport_connector` {#runtime-transport-connector-basic-transport-connector-destroy-basic-transport-connector}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-destroy-basic-transport-connector}}

Releases resources held by the basic_transport_connector object according to its ownership contract.

#### `riwo::http::basic_transport_connector::get_executor` {#runtime-transport-connector-basic-transport-connector-get-executor}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::basic_transport_connector::connect_sync` {#runtime-transport-connector-basic-transport-connector-connect-sync}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-sync}}

Attempts negotiation synchronously and returns a transport result carrying either the connected value or an error.

#### `riwo::http::basic_transport_connector::cancel` {#runtime-transport-connector-basic-transport-connector-cancel}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-cancel}}

Requests cancellation according to the connector backend's contract.

### `basic_negotiated_transport` {#members-basic-negotiated-transport}

#### `riwo::http::basic_negotiated_transport::stream` {#runtime-transport-negotiated-transport-basic-negotiated-transport-stream}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-stream}}

Owns the byte stream for the negotiated connection. Move it into a session when handing off the transport.

#### `riwo::http::basic_negotiated_transport::selected_protocol` {#runtime-transport-negotiated-transport-basic-negotiated-transport-selected-protocol}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-selected-protocol}}

HTTP version chosen by negotiation.

#### `riwo::http::basic_negotiated_transport::metadata` {#runtime-transport-negotiated-transport-basic-negotiated-transport-metadata}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-metadata}}

Owns endpoint, TLS and other metadata for the connection.

#### `riwo::http::basic_negotiated_transport::initial_input` {#runtime-transport-negotiated-transport-basic-negotiated-transport-initial-input}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-initial-input}}

Owns bytes read during negotiation that must be consumed before any subsequent reads from the transport.

### Types and free functions {#members-types-and-free-functions}

#### `riwo::http::negotiated_transport` {#runtime-transport-negotiated-transport-negotiated-transport}

{{signature:riwo.http.runtime.transport-negotiated-transport.negotiated-transport}}

Default-executor specialization of `basic_negotiated_transport`.

## Errors and lifetimes {#errors}

Connection establishment and HTTP protocol negotiation can fail independently. Check the connector's error result before taking the stream. A backend that does not implement synchronous connection reports `errc::operation_not_supported`.

## Related pages {#related}

- {{page:api.http.transport}}
- {{page:api.http.protocol}}
- {{page:http.example.transport}}
- {{page:http.example.proxy-client}}
