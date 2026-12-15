## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/server/tls.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

These declarations require `RIWO_OPENSSL_SUPPORT`. Construct the TLS context with a certificate chain and private key, then attach it to a server or call `make_tls_acceptor()` to wrap an existing acceptor. The TLS acceptor performs the handshake before publishing the negotiated transport.

## Declarations <a name="declarations"></a>

### `server_tls_config` <a name="members-server-tls-config"></a>

#### `riwo::http::server_tls_config` <a name="runtime-server-tls-server-tls-config"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config -->

Certificate, peer-verification, protocol and timeout parameters for a TLS listener. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_config::certificate_chain_file` <a name="runtime-server-tls-server-tls-config-certificate-chain-file"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-certificate-chain-file -->

Path to the server's certificate chain file. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_config::private_key_file` <a name="runtime-server-tls-server-tls-config-private-key-file"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-private-key-file -->

Path to the private key paired with the server certificate. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_config::certificate_authority_file` <a name="runtime-server-tls-server-tls-config-certificate-authority-file"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-certificate-authority-file -->

Optional trust file for client certificate verification. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_config::protocols` <a name="runtime-server-tls-server-tls-config-protocols"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-protocols -->

Configures HTTP protocol selection during TLS ALPN. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_config::handshake_timeout` <a name="runtime-server-tls-server-tls-config-handshake-timeout"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-handshake-timeout -->

Budget for the server TLS handshake, defaulting to 30 seconds. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_config::verify_peer` <a name="runtime-server-tls-server-tls-config-verify-peer"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-verify-peer -->

Requests peer certificate verification when enabled. Available in builds with OpenSSL support.

### `server_tls_context` <a name="members-server-tls-context"></a>

#### `riwo::http::server_tls_context` <a name="runtime-server-tls-server-tls-context"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context -->

Owns the configured OpenSSL-backed Asio context used by server TLS handshakes.

#### `riwo::http::server_tls_context::server_tls_context` <a name="runtime-server-tls-server-tls-context-2"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-2 -->

Constructs the native TLS context, loading the certificate chain, private key and verification settings. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_context::~server_tls_context` <a name="runtime-server-tls-server-tls-context-destroy-server-tls-context"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-destroy-server-tls-context -->

Releases resources held by the server_tls_context object according to its ownership contract. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_context::native_context` <a name="runtime-server-tls-server-tls-context-native-context"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-native-context -->

Returns a borrowed mutable reference to the underlying Asio SSL context. Available in builds with OpenSSL support.

#### `riwo::http::server_tls_context::config` <a name="runtime-server-tls-server-tls-context-config"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-config -->

Returns a borrowed read-only reference to the configuration used to initialize the context. Available in builds with OpenSSL support.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::server_tls_context_ptr` <a name="runtime-server-tls-server-tls-context-ptr"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-ptr -->

Shared ownership alias for `std::shared_ptr<server_tls_context>`. Retaining it keeps the referenced object alive. Available in builds with OpenSSL support.

#### `riwo::http::make_tls_acceptor` <a name="runtime-server-tls-make-tls-acceptor"></a>

<!-- signature:riwo.http.runtime.server-tls.make-tls-acceptor -->

Moves an acceptor into a TLS wrapper and shares ownership of the TLS context used for accepted connections. Available in builds with OpenSSL support.

## Errors and lifetimes <a name="errors"></a>

Context construction can throw when certificate or key setup fails. Handshake failures are reported by the accept operation. Apply changes to the context borrowed through `native_context()` before handing it to concurrent accepts.

## Related pages <a name="related"></a>

- [HTTP request handlers and responses](server-api.md)
- [HTTP transports, sessions and exchanges](transport-session-api.md)
- [HTTP TLS server example](https-server-example.md)
