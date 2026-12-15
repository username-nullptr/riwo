## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/transport/byte_stream.h>`
- `<riwo/http/transport/connection.h>`
- `<riwo/http/transport/metadata.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

`basic_byte_stream` erases a transport implementation while preserving the executor type. Its `capabilities()` and `metadata()` can indicate whether synchronous I/O and cancellation are supported. The abstract `connection` interface is suitable for implementing a transport backend. Custom implementations report transfer counts and errors using the declared handlers.

## Declarations {#declarations}

### Concept constraints {#members-concept-constraints}

#### `riwo::http::concepts::byte_stream_model` {#runtime-transport-byte-stream-concepts-byte-stream-model}

{{signature:riwo.http.runtime.transport-byte-stream.concepts-byte-stream-model}}

Requires an executor and asynchronous read, write and close operations, plus noexcept cancellation and open-state observation.

### `basic_byte_stream` {#members-basic-byte-stream}

#### `riwo::http::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream}}

Move-only type-erased byte stream with an executor type and optional transport capabilities.

#### `riwo::http::basic_byte_stream::executor_type` {#runtime-transport-byte-stream-basic-byte-stream-executor-type}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_byte_stream::executor_t` {#runtime-transport-byte-stream-basic-byte-stream-executor-t}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_byte_stream::io_handler_t` {#runtime-transport-byte-stream-basic-byte-stream-io-handler-t}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-io-handler-t}}

Completion callback carrying an error code and the number of bytes transferred.

#### `riwo::http::basic_byte_stream::close_handler_t` {#runtime-transport-byte-stream-basic-byte-stream-close-handler-t}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-close-handler-t}}

Completion callback carrying an error code.

#### `riwo::http::basic_byte_stream::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-2}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-2}}

Moves the provided compatible model into the type-erased wrapper.

#### `riwo::http::basic_byte_stream::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-3}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-3}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_byte_stream::operator =` {#runtime-transport-byte-stream-basic-byte-stream-operator-assign}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-operator-assign}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_byte_stream::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-4}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-4}}

Creates an empty wrapper with no transport attached.

#### `riwo::http::basic_byte_stream::~basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-destroy-basic-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-destroy-basic-byte-stream}}

Releases resources held by the basic_byte_stream object according to its ownership contract.

#### `riwo::http::basic_byte_stream::read_some` {#runtime-transport-byte-stream-basic-byte-stream-read-some}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-read-some}}

Starts an asynchronous read into the caller's buffer. The read may produce fewer bytes than requested. Keep the buffer valid to completion.

#### `riwo::http::basic_byte_stream::write` {#runtime-transport-byte-stream-basic-byte-stream-write}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-write}}

Starts a write from the supplied bytes and delivers the transferred count with the error code.

#### `riwo::http::basic_byte_stream::read_some_sync` {#runtime-transport-byte-stream-basic-byte-stream-read-some-sync}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-read-some-sync}}

Reads available bytes synchronously when the backend supports it, with errors reported through error_code.

#### `riwo::http::basic_byte_stream::write_sync` {#runtime-transport-byte-stream-basic-byte-stream-write-sync}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-write-sync}}

Writes bytes synchronously when the backend supports it. Check the error before relying on the count.

#### `riwo::http::basic_byte_stream::close` {#runtime-transport-byte-stream-basic-byte-stream-close}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-close}}

Starts transport closure and reports its result to the callback.

#### `riwo::http::basic_byte_stream::cancel` {#runtime-transport-byte-stream-basic-byte-stream-cancel}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-cancel}}

Requests cancellation from the transport backend.

#### `riwo::http::basic_byte_stream::capabilities` {#runtime-transport-byte-stream-basic-byte-stream-capabilities}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-capabilities}}

Returns the properties reported by the wrapped backend, including synchronous support.

#### `riwo::http::basic_byte_stream::metadata` {#runtime-transport-byte-stream-basic-byte-stream-metadata}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-metadata}}

Returns a snapshot of transport metadata supplied by the wrapped backend.

#### `riwo::http::basic_byte_stream::is_open` {#runtime-transport-byte-stream-basic-byte-stream-is-open}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-is-open}}

Reports open-state information from the transport implementation.

#### `riwo::http::basic_byte_stream::get_executor` {#runtime-transport-byte-stream-basic-byte-stream-get-executor}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-get-executor}}

Returns the executor associated with this object.

### Types and free functions {#members-types-and-free-functions}

#### `riwo::http::byte_stream` {#runtime-transport-byte-stream-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.byte-stream}}

Default-executor specialization of `basic_byte_stream`.

#### `riwo::http::make_byte_stream` {#runtime-transport-byte-stream-make-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.make-byte-stream}}

Moves a model into a byte-stream wrapper while preserving its executor type.

#### `riwo::http::connection_ptr` {#runtime-transport-connection-connection-ptr}

{{signature:riwo.http.runtime.transport-connection.connection-ptr}}

Shared ownership alias for `std::shared_ptr<connection>`. Retaining it keeps the referenced object alive.

### `connection` {#members-connection}

#### `riwo::http::connection` {#runtime-transport-connection-connection}

{{signature:riwo.http.runtime.transport-connection.connection}}

Virtual transport backend interface for connecting, moving bytes, closing and reporting endpoints.

#### `riwo::http::connection::executor_type` {#runtime-transport-connection-connection-executor-type}

{{signature:riwo.http.runtime.transport-connection.connection-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::connection::executor_t` {#runtime-transport-connection-connection-executor-t}

{{signature:riwo.http.runtime.transport-connection.connection-executor-t}}

Aliases executor_type.

#### `riwo::http::connection::io_handler_t` {#runtime-transport-connection-connection-io-handler-t}

{{signature:riwo.http.runtime.transport-connection.connection-io-handler-t}}

Completion callback carrying an error code and the number of bytes transferred.

#### `riwo::http::connection::close_handler_t` {#runtime-transport-connection-connection-close-handler-t}

{{signature:riwo.http.runtime.transport-connection.connection-close-handler-t}}

Completion callback carrying an error code.

#### `riwo::http::connection::endpoint_t` {#runtime-transport-connection-connection-endpoint-t}

{{signature:riwo.http.runtime.transport-connection.connection-endpoint-t}}

Names the TCP socket endpoint type used for transport addresses.

#### `riwo::http::connection::timeout_t` {#runtime-transport-connection-connection-timeout-t}

{{signature:riwo.http.runtime.transport-connection.connection-timeout-t}}

Names the duration used by transport timeouts.

#### `riwo::http::connection::connection` {#runtime-transport-connection-connection-2}

{{signature:riwo.http.runtime.transport-connection.connection-2}}

Initializes the connection object in its default state.

#### `riwo::http::connection::~connection` {#runtime-transport-connection-connection-destroy-connection}

{{signature:riwo.http.runtime.transport-connection.connection-destroy-connection}}

Releases resources held by the connection object according to its ownership contract.

#### `riwo::http::connection::connect_sync` {#runtime-transport-connection-connection-connect-sync}

{{signature:riwo.http.runtime.transport-connection.connection-connect-sync}}

Attempts to connect to host and port and reports error_code. The default reports operation_not_supported.

#### `riwo::http::connection::connect_async` {#runtime-transport-connection-connection-connect-async}

{{signature:riwo.http.runtime.transport-connection.connection-connect-async}}

Attempts to connect to host and port and reports through the handler. The default reports operation_not_supported.

#### `riwo::http::connection::read_some` {#runtime-transport-connection-connection-read-some}

{{signature:riwo.http.runtime.transport-connection.connection-read-some}}

Starts an asynchronous read into the caller's buffer. The read may produce fewer bytes than requested. Keep the buffer valid to completion.

#### `riwo::http::connection::write` {#runtime-transport-connection-connection-write}

{{signature:riwo.http.runtime.transport-connection.connection-write}}

Starts a write from the supplied bytes and delivers the transferred count with the error code.

#### `riwo::http::connection::write` {#runtime-transport-connection-connection-write-2}

{{signature:riwo.http.runtime.transport-connection.connection-write-2}}

Writes a sequence of buffers using the backend's scatter-write hook.

#### `riwo::http::connection::read_some_sync` {#runtime-transport-connection-connection-read-some-sync}

{{signature:riwo.http.runtime.transport-connection.connection-read-some-sync}}

Reads available bytes synchronously when the backend supports it, with errors reported through error_code.

#### `riwo::http::connection::write_sync` {#runtime-transport-connection-connection-write-sync}

{{signature:riwo.http.runtime.transport-connection.connection-write-sync}}

Writes bytes synchronously when the backend supports it. Check the error before relying on the count.

#### `riwo::http::connection::close` {#runtime-transport-connection-connection-close}

{{signature:riwo.http.runtime.transport-connection.connection-close}}

Starts transport closure and reports its result to the callback.

#### `riwo::http::connection::cancel` {#runtime-transport-connection-connection-cancel}

{{signature:riwo.http.runtime.transport-connection.connection-cancel}}

Requests cancellation from the transport backend.

#### `riwo::http::connection::set_read_timeout` {#runtime-transport-connection-connection-set-read-timeout}

{{signature:riwo.http.runtime.transport-connection.connection-set-read-timeout}}

Sets or clears the backend's read timeout if implemented. The base implementation ignores the setting.

#### `riwo::http::connection::set_write_timeout` {#runtime-transport-connection-connection-set-write-timeout}

{{signature:riwo.http.runtime.transport-connection.connection-set-write-timeout}}

Sets or clears the backend's write timeout if implemented. The base implementation ignores the setting.

#### `riwo::http::connection::get_executor` {#runtime-transport-connection-connection-get-executor}

{{signature:riwo.http.runtime.transport-connection.connection-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::connection::is_open` {#runtime-transport-connection-connection-is-open}

{{signature:riwo.http.runtime.transport-connection.connection-is-open}}

Reports open-state information from the transport implementation.

#### `riwo::http::connection::remote_endpoint` {#runtime-transport-connection-connection-remote-endpoint}

{{signature:riwo.http.runtime.transport-connection.connection-remote-endpoint}}

Returns the remote endpoint if provided. The default reports operation_not_supported.

#### `riwo::http::connection::local_endpoint` {#runtime-transport-connection-connection-local-endpoint}

{{signature:riwo.http.runtime.transport-connection.connection-local-endpoint}}

Returns the local endpoint if provided. The default reports operation_not_supported.

#### `riwo::http::connection::write_span` {#runtime-transport-connection-connection-write-span}

{{signature:riwo.http.runtime.transport-connection.connection-write-span}}

Backend hook for a buffer sequence. The base implementation copies the bytes into one owned buffer before writing.

### `transport_capabilities` {#members-transport-capabilities}

#### `riwo::http::transport_capabilities` {#runtime-transport-metadata-transport-capabilities}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities}}

Transport I/O support flags independent of HTTP message framing.

#### `riwo::http::transport_capabilities::synchronous` {#runtime-transport-metadata-transport-capabilities-synchronous}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities-synchronous}}

Indicates whether the transport supports synchronous I/O.

#### `riwo::http::transport_capabilities::cancellable` {#runtime-transport-metadata-transport-capabilities-cancellable}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities-cancellable}}

Indicates whether operations can be cancelled by the transport.

#### `riwo::http::transport_capabilities::secure` {#runtime-transport-metadata-transport-capabilities-secure}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities-secure}}

Indicates that the transport is secured.

### `transport_metadata` {#members-transport-metadata}

#### `riwo::http::transport_metadata` {#runtime-transport-metadata-transport-metadata}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata}}

Owning snapshot of endpoints and negotiated transport properties.

#### `riwo::http::transport_metadata::local_endpoint` {#runtime-transport-metadata-transport-metadata-local-endpoint}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-local-endpoint}}

Optional textual representation of the local endpoint.

#### `riwo::http::transport_metadata::remote_endpoint` {#runtime-transport-metadata-transport-metadata-remote-endpoint}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-remote-endpoint}}

Optional textual representation of the peer endpoint.

#### `riwo::http::transport_metadata::tls` {#runtime-transport-metadata-transport-metadata-tls}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-tls}}

True when TLS is active on this transport.

#### `riwo::http::transport_metadata::alpn` {#runtime-transport-metadata-transport-metadata-alpn}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-alpn}}

Optional protocol identifier negotiated by ALPN.

#### `riwo::http::transport_metadata::attributes` {#runtime-transport-metadata-transport-metadata-attributes}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-attributes}}

Owns backend-provided extra metadata values.

## Errors and lifetimes {#errors}

Synchronous operations can report `errc::operation_not_supported`. On asynchronous reads and writes retain the caller-owned buffer through completion unless the specific overload documents that it copies the data. Empty stream wrappers do not represent an open connection.

## Related pages {#related}

- {{page:api.http.transport}}
- {{page:api.http.protocol}}
- {{page:http.example.transport}}
