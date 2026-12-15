## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/transport/byte_stream.h>`
- `<riwo/http/transport/connection.h>`
- `<riwo/http/transport/metadata.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

`basic_byte_stream` erases a transport implementation while preserving the executor type. Its `capabilities()` and `metadata()` can indicate whether synchronous I/O and cancellation are supported. The abstract `connection` interface is suitable for implementing a transport backend. Custom implementations report transfer counts and errors using the declared handlers.

## Declarations <a name="declarations"></a>

### Concept constraints <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::byte_stream_model` <a name="runtime-transport-byte-stream-concepts-byte-stream-model"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.concepts-byte-stream-model -->

Requires an executor and asynchronous read, write and close operations, plus noexcept cancellation and open-state observation.

### `basic_byte_stream` <a name="members-basic-byte-stream"></a>

#### `riwo::http::basic_byte_stream` <a name="runtime-transport-byte-stream-basic-byte-stream"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream -->

Move-only type-erased byte stream with an executor type and optional transport capabilities.

#### `riwo::http::basic_byte_stream::executor_type` <a name="runtime-transport-byte-stream-basic-byte-stream-executor-type"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_byte_stream::executor_t` <a name="runtime-transport-byte-stream-basic-byte-stream-executor-t"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_byte_stream::io_handler_t` <a name="runtime-transport-byte-stream-basic-byte-stream-io-handler-t"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-io-handler-t -->

Completion callback carrying an error code and the number of bytes transferred.

#### `riwo::http::basic_byte_stream::close_handler_t` <a name="runtime-transport-byte-stream-basic-byte-stream-close-handler-t"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-close-handler-t -->

Completion callback carrying an error code.

#### `riwo::http::basic_byte_stream::basic_byte_stream` <a name="runtime-transport-byte-stream-basic-byte-stream-2"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-2 -->

Moves the provided compatible model into the type-erased wrapper.

#### `riwo::http::basic_byte_stream::basic_byte_stream` <a name="runtime-transport-byte-stream-basic-byte-stream-3"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-3 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_byte_stream::operator =` <a name="runtime-transport-byte-stream-basic-byte-stream-operator-assign"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_byte_stream::basic_byte_stream` <a name="runtime-transport-byte-stream-basic-byte-stream-4"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-4 -->

Creates an empty wrapper with no transport attached.

#### `riwo::http::basic_byte_stream::~basic_byte_stream` <a name="runtime-transport-byte-stream-basic-byte-stream-destroy-basic-byte-stream"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-destroy-basic-byte-stream -->

Releases resources held by the basic_byte_stream object according to its ownership contract.

#### `riwo::http::basic_byte_stream::read_some` <a name="runtime-transport-byte-stream-basic-byte-stream-read-some"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-read-some -->

Starts an asynchronous read into the caller's buffer. The read may produce fewer bytes than requested. Keep the buffer valid to completion.

#### `riwo::http::basic_byte_stream::write` <a name="runtime-transport-byte-stream-basic-byte-stream-write"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-write -->

Starts a write from the supplied bytes and delivers the transferred count with the error code.

#### `riwo::http::basic_byte_stream::read_some_sync` <a name="runtime-transport-byte-stream-basic-byte-stream-read-some-sync"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-read-some-sync -->

Reads available bytes synchronously when the backend supports it, with errors reported through error_code.

#### `riwo::http::basic_byte_stream::write_sync` <a name="runtime-transport-byte-stream-basic-byte-stream-write-sync"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-write-sync -->

Writes bytes synchronously when the backend supports it. Check the error before relying on the count.

#### `riwo::http::basic_byte_stream::close` <a name="runtime-transport-byte-stream-basic-byte-stream-close"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-close -->

Starts transport closure and reports its result to the callback.

#### `riwo::http::basic_byte_stream::cancel` <a name="runtime-transport-byte-stream-basic-byte-stream-cancel"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-cancel -->

Requests cancellation from the transport backend.

#### `riwo::http::basic_byte_stream::capabilities` <a name="runtime-transport-byte-stream-basic-byte-stream-capabilities"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-capabilities -->

Returns the properties reported by the wrapped backend, including synchronous support.

#### `riwo::http::basic_byte_stream::metadata` <a name="runtime-transport-byte-stream-basic-byte-stream-metadata"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-metadata -->

Returns a snapshot of transport metadata supplied by the wrapped backend.

#### `riwo::http::basic_byte_stream::is_open` <a name="runtime-transport-byte-stream-basic-byte-stream-is-open"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-is-open -->

Reports open-state information from the transport implementation.

#### `riwo::http::basic_byte_stream::get_executor` <a name="runtime-transport-byte-stream-basic-byte-stream-get-executor"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-get-executor -->

Returns the executor associated with this object.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::byte_stream` <a name="runtime-transport-byte-stream-byte-stream"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.byte-stream -->

Default-executor specialization of `basic_byte_stream`.

#### `riwo::http::make_byte_stream` <a name="runtime-transport-byte-stream-make-byte-stream"></a>

<!-- signature:riwo.http.runtime.transport-byte-stream.make-byte-stream -->

Moves a model into a byte-stream wrapper while preserving its executor type.

#### `riwo::http::connection_ptr` <a name="runtime-transport-connection-connection-ptr"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-ptr -->

Shared ownership alias for `std::shared_ptr<connection>`. Retaining it keeps the referenced object alive.

### `connection` <a name="members-connection"></a>

#### `riwo::http::connection` <a name="runtime-transport-connection-connection"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection -->

Virtual transport backend interface for connecting, moving bytes, closing and reporting endpoints.

#### `riwo::http::connection::executor_type` <a name="runtime-transport-connection-connection-executor-type"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::connection::executor_t` <a name="runtime-transport-connection-connection-executor-t"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-executor-t -->

Aliases executor_type.

#### `riwo::http::connection::io_handler_t` <a name="runtime-transport-connection-connection-io-handler-t"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-io-handler-t -->

Completion callback carrying an error code and the number of bytes transferred.

#### `riwo::http::connection::close_handler_t` <a name="runtime-transport-connection-connection-close-handler-t"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-close-handler-t -->

Completion callback carrying an error code.

#### `riwo::http::connection::endpoint_t` <a name="runtime-transport-connection-connection-endpoint-t"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-endpoint-t -->

Names the TCP socket endpoint type used for transport addresses.

#### `riwo::http::connection::timeout_t` <a name="runtime-transport-connection-connection-timeout-t"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-timeout-t -->

Names the duration used by transport timeouts.

#### `riwo::http::connection::connection` <a name="runtime-transport-connection-connection-2"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-2 -->

Initializes the connection object in its default state.

#### `riwo::http::connection::~connection` <a name="runtime-transport-connection-connection-destroy-connection"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-destroy-connection -->

Releases resources held by the connection object according to its ownership contract.

#### `riwo::http::connection::connect_sync` <a name="runtime-transport-connection-connection-connect-sync"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-connect-sync -->

Attempts to connect to host and port and reports error_code. The default reports operation_not_supported.

#### `riwo::http::connection::connect_async` <a name="runtime-transport-connection-connection-connect-async"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-connect-async -->

Attempts to connect to host and port and reports through the handler. The default reports operation_not_supported.

#### `riwo::http::connection::read_some` <a name="runtime-transport-connection-connection-read-some"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-read-some -->

Starts an asynchronous read into the caller's buffer. The read may produce fewer bytes than requested. Keep the buffer valid to completion.

#### `riwo::http::connection::write` <a name="runtime-transport-connection-connection-write"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-write -->

Starts a write from the supplied bytes and delivers the transferred count with the error code.

#### `riwo::http::connection::write` <a name="runtime-transport-connection-connection-write-2"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-write-2 -->

Writes a sequence of buffers using the backend's scatter-write hook.

#### `riwo::http::connection::read_some_sync` <a name="runtime-transport-connection-connection-read-some-sync"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-read-some-sync -->

Reads available bytes synchronously when the backend supports it, with errors reported through error_code.

#### `riwo::http::connection::write_sync` <a name="runtime-transport-connection-connection-write-sync"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-write-sync -->

Writes bytes synchronously when the backend supports it. Check the error before relying on the count.

#### `riwo::http::connection::close` <a name="runtime-transport-connection-connection-close"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-close -->

Starts transport closure and reports its result to the callback.

#### `riwo::http::connection::cancel` <a name="runtime-transport-connection-connection-cancel"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-cancel -->

Requests cancellation from the transport backend.

#### `riwo::http::connection::set_read_timeout` <a name="runtime-transport-connection-connection-set-read-timeout"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-set-read-timeout -->

Sets or clears the backend's read timeout if implemented. The base implementation ignores the setting.

#### `riwo::http::connection::set_write_timeout` <a name="runtime-transport-connection-connection-set-write-timeout"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-set-write-timeout -->

Sets or clears the backend's write timeout if implemented. The base implementation ignores the setting.

#### `riwo::http::connection::get_executor` <a name="runtime-transport-connection-connection-get-executor"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-get-executor -->

Returns the executor associated with this object.

#### `riwo::http::connection::is_open` <a name="runtime-transport-connection-connection-is-open"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-is-open -->

Reports open-state information from the transport implementation.

#### `riwo::http::connection::remote_endpoint` <a name="runtime-transport-connection-connection-remote-endpoint"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-remote-endpoint -->

Returns the remote endpoint if provided. The default reports operation_not_supported.

#### `riwo::http::connection::local_endpoint` <a name="runtime-transport-connection-connection-local-endpoint"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-local-endpoint -->

Returns the local endpoint if provided. The default reports operation_not_supported.

#### `riwo::http::connection::write_span` <a name="runtime-transport-connection-connection-write-span"></a>

<!-- signature:riwo.http.runtime.transport-connection.connection-write-span -->

Backend hook for a buffer sequence. The base implementation copies the bytes into one owned buffer before writing.

### `transport_capabilities` <a name="members-transport-capabilities"></a>

#### `riwo::http::transport_capabilities` <a name="runtime-transport-metadata-transport-capabilities"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-capabilities -->

Transport I/O support flags independent of HTTP message framing.

#### `riwo::http::transport_capabilities::synchronous` <a name="runtime-transport-metadata-transport-capabilities-synchronous"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-capabilities-synchronous -->

Indicates whether the transport supports synchronous I/O.

#### `riwo::http::transport_capabilities::cancellable` <a name="runtime-transport-metadata-transport-capabilities-cancellable"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-capabilities-cancellable -->

Indicates whether operations can be cancelled by the transport.

#### `riwo::http::transport_capabilities::secure` <a name="runtime-transport-metadata-transport-capabilities-secure"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-capabilities-secure -->

Indicates that the transport is secured.

### `transport_metadata` <a name="members-transport-metadata"></a>

#### `riwo::http::transport_metadata` <a name="runtime-transport-metadata-transport-metadata"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-metadata -->

Owning snapshot of endpoints and negotiated transport properties.

#### `riwo::http::transport_metadata::local_endpoint` <a name="runtime-transport-metadata-transport-metadata-local-endpoint"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-metadata-local-endpoint -->

Optional textual representation of the local endpoint.

#### `riwo::http::transport_metadata::remote_endpoint` <a name="runtime-transport-metadata-transport-metadata-remote-endpoint"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-metadata-remote-endpoint -->

Optional textual representation of the peer endpoint.

#### `riwo::http::transport_metadata::tls` <a name="runtime-transport-metadata-transport-metadata-tls"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-metadata-tls -->

True when TLS is active on this transport.

#### `riwo::http::transport_metadata::alpn` <a name="runtime-transport-metadata-transport-metadata-alpn"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-metadata-alpn -->

Optional protocol identifier negotiated by ALPN.

#### `riwo::http::transport_metadata::attributes` <a name="runtime-transport-metadata-transport-metadata-attributes"></a>

<!-- signature:riwo.http.runtime.transport-metadata.transport-metadata-attributes -->

Owns backend-provided extra metadata values.

## Errors and lifetimes <a name="errors"></a>

Synchronous operations can report `errc::operation_not_supported`. On asynchronous reads and writes retain the caller-owned buffer through completion unless the specific overload documents that it copies the data. Empty stream wrappers do not represent an open connection.

## Related pages <a name="related"></a>

- [HTTP transports, sessions and exchanges](transport-session-api.md)
- [HTTP versions, feature flags and errors](protocol-api.md)
- [HTTP custom transport example](transport-example.md)
