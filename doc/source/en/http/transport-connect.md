## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/transport/connect_options.h>`
- `<riwo/http/transport/connector.h>`
- `<riwo/http/transport/negotiated_transport.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

Build a `connect_request` with the destination, protocol policy, proxy and TLS settings. A connector returns the negotiated HTTP version with its byte stream, metadata and any bytes already consumed during negotiation. Pass `initial_input` along when handing off the stream to a session.

## Declarations <a name="declarations"></a>

### `proxy_type` <a name="members-proxy-type"></a>

#### `riwo::http::proxy_type::automatic` <a name="runtime-transport-connect-options-proxy-type-automatic"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-type-automatic -->

Chooses the proxy protocol from the configured proxy URL when possible.

#### `riwo::http::proxy_type::http` <a name="runtime-transport-connect-options-proxy-type-http"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-type-http -->

Selects an HTTP forward proxy or tunnel as appropriate for the target.

#### `riwo::http::proxy_type::socks5` <a name="runtime-transport-connect-options-proxy-type-socks5"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-type-socks5 -->

Selects SOCKS5 negotiation.

### `proxy_policy` <a name="members-proxy-policy"></a>

#### `riwo::http::proxy_policy::forward_proxy` <a name="runtime-transport-connect-options-proxy-policy-forward-proxy"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-forward-proxy -->

Optional proxy URL to use when connecting.

#### `riwo::http::proxy_policy::type` <a name="runtime-transport-connect-options-proxy-policy-type"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-type -->

Chooses how to interpret or override the proxy protocol.

#### `riwo::http::proxy_policy::use_environment` <a name="runtime-transport-connect-options-proxy-policy-use-environment"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-use-environment -->

Allows discovery of proxy settings from the process environment.

#### `riwo::http::proxy_policy::no_proxy` <a name="runtime-transport-connect-options-proxy-policy-no-proxy"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-no-proxy -->

Contains host rules for connecting without the proxy.

#### `riwo::http::proxy_policy::username` <a name="runtime-transport-connect-options-proxy-policy-username"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-username -->

Optional username sent to the selected proxy mechanism.

#### `riwo::http::proxy_policy::password` <a name="runtime-transport-connect-options-proxy-policy-password"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-password -->

Optional password sent to the selected proxy mechanism.

#### `riwo::http::proxy_policy::authorization` <a name="runtime-transport-connect-options-proxy-policy-authorization"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-authorization -->

Optional explicit authorization value for an HTTP proxy.

### `tls_policy` <a name="members-tls-policy"></a>

#### `riwo::http::tls_policy::certificate_authority_file` <a name="runtime-transport-connect-options-tls-policy-certificate-authority-file"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.tls-policy-certificate-authority-file -->

Optional certificate authority file for peer verification.

#### `riwo::http::tls_policy::verify_peer` <a name="runtime-transport-connect-options-tls-policy-verify-peer"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.tls-policy-verify-peer -->

Enables verification of peer certificates. Defaults to true.

### `connect_request` <a name="members-connect-request"></a>

#### `riwo::http::connect_request::scheme` <a name="runtime-transport-connector-connect-request-scheme"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-scheme -->

Destination scheme that determines whether to use cleartext or TLS.

#### `riwo::http::connect_request::host` <a name="runtime-transport-connector-connect-request-host"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-host -->

Destination host used for resolution and connection negotiation.

#### `riwo::http::connect_request::port` <a name="runtime-transport-connector-connect-request-port"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-port -->

Destination TCP port supplied to the connector.

#### `riwo::http::connect_request::protocols` <a name="runtime-transport-connector-connect-request-protocols"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-protocols -->

HTTP versions the caller permits or requires.

#### `riwo::http::connect_request::proxy` <a name="runtime-transport-connector-connect-request-proxy"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-proxy -->

Policy for proxy selection, bypass rules and proxy authentication.

#### `riwo::http::connect_request::tls` <a name="runtime-transport-connector-connect-request-tls"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-tls -->

Peer verification and trust policy for TLS connections.

#### `riwo::http::connect_request::deadline` <a name="runtime-transport-connector-connect-request-deadline"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-deadline -->

Connection establishment and negotiation time budget.

#### `riwo::http::connect_request::local_bind` <a name="runtime-transport-connector-connect-request-local-bind"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-local-bind -->

Optional local binding for the underlying socket.

### `basic_transport_connector` <a name="members-basic-transport-connector"></a>

#### `riwo::http::basic_transport_connector::executor_type` <a name="runtime-transport-connector-basic-transport-connector-executor-type"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_transport_connector::executor_t` <a name="runtime-transport-connector-basic-transport-connector-executor-t"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_transport_connector::result_t` <a name="runtime-transport-connector-basic-transport-connector-result-t"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-result-t -->

Names the negotiated transport carried by a connection result.

#### `riwo::http::basic_transport_connector::connect_handler_t` <a name="runtime-transport-connector-basic-transport-connector-connect-handler-t"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-handler-t -->

Completion callback carrying an error code and the negotiated transport.

#### `riwo::http::basic_transport_connector::basic_transport_connector` <a name="runtime-transport-connector-basic-transport-connector"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector -->

Initializes the basic_transport_connector object in its default state.

#### `riwo::http::basic_transport_connector::~basic_transport_connector` <a name="runtime-transport-connector-basic-transport-connector-destroy-basic-transport-connector"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-destroy-basic-transport-connector -->

Releases resources held by the basic_transport_connector object according to its ownership contract.

#### `riwo::http::basic_transport_connector::get_executor` <a name="runtime-transport-connector-basic-transport-connector-get-executor"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-get-executor -->

Returns the executor associated with this object.

#### `riwo::http::basic_transport_connector::connect_sync` <a name="runtime-transport-connector-basic-transport-connector-connect-sync"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-sync -->

Attempts negotiation synchronously and returns a transport result carrying either the connected value or an error.

#### `riwo::http::basic_transport_connector::cancel` <a name="runtime-transport-connector-basic-transport-connector-cancel"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-cancel -->

Requests cancellation according to the connector backend's contract.

### `basic_negotiated_transport` <a name="members-basic-negotiated-transport"></a>

#### `riwo::http::basic_negotiated_transport::stream` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-stream"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-stream -->

Owns the byte stream for the negotiated connection. Move it into a session when handing off the transport.

#### `riwo::http::basic_negotiated_transport::selected_protocol` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-selected-protocol"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-selected-protocol -->

HTTP version chosen by negotiation.

#### `riwo::http::basic_negotiated_transport::metadata` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-metadata"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-metadata -->

Owns endpoint, TLS and other metadata for the connection.

#### `riwo::http::basic_negotiated_transport::initial_input` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-initial-input"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-initial-input -->

Owns bytes read during negotiation that must be consumed before any subsequent reads from the transport.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::negotiated_transport` <a name="runtime-transport-negotiated-transport-negotiated-transport"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.negotiated-transport -->

Default-executor specialization of `basic_negotiated_transport`.

## Errors and lifetimes <a name="errors"></a>

Connection establishment and HTTP protocol negotiation can fail independently. Check the connector's error result before taking the stream. A backend that does not implement synchronous connection reports `errc::operation_not_supported`.

## Related pages <a name="related"></a>

- [HTTP transports, sessions and exchanges](transport-session-api.md)
- [HTTP versions, feature flags and errors](protocol-api.md)
- [HTTP custom transport example](transport-example.md)
- [HTTP proxy client example](proxy-client-example.md)
