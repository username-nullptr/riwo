A duplex channel transfers bytes after an HTTP upgrade or a successful tunnel setup.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/duplex_channel.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

For HTTP/1 it owns the upgraded connection. For HTTP/2 Extended CONNECT it owns one stream on the connection. The channel is move-only. Keep buffers alive until asynchronous operations complete, and check the selected protocol to interpret endpoint and shutdown behavior.

## Public API <a name="declarations"></a>

### `riwo::http::duplex_channel_io` <a name="duplex-channel-io"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io -->

Type-erased asynchronous read/write interface for an existing channel state.

### `riwo::http::duplex_channel_io_ptr` <a name="duplex-channel-io-ptr"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-ptr -->

Shared ownership handle for a channel's type-erased I/O interface.

### `riwo::http::basic_duplex_channel` <a name="basic-duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel -->

Owns a detached exchange channel and its associated executor.

### `riwo::http::basic_duplex_channel::executor_type` <a name="basic-duplex-channel-executor-type"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-executor-type -->

Executor type selected for this specialization.

### `riwo::http::basic_duplex_channel::executor_t` <a name="basic-duplex-channel-executor-t"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-executor-t -->

Alias spelling for executor_type.

### `riwo::http::basic_duplex_channel::endpoint_t` <a name="basic-duplex-channel-endpoint-t"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-endpoint-t -->

TCP endpoint value used by the endpoint queries.

### `riwo::http::basic_duplex_channel::duplex_state_ptr` <a name="basic-duplex-channel-duplex-state-ptr"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-duplex-state-ptr -->

Shared pointer to the internal channel state, used by constructors that accept a prepared state.

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel -->

Constructs an unbound channel on the default Riwo executor when compatible.

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-2"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-2 -->

Constructs an unbound channel using the supplied executor or scheduling object.

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-3"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-3 -->

Associates existing channel state with the default Riwo executor.

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-4"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-4 -->

Associates existing channel state with the supplied executor or scheduling object.

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-5"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-5 -->

Transfers the channel's state and keeps its executor association.

### `riwo::http::basic_duplex_channel::operator =` <a name="basic-duplex-channel-assign"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-assign -->

Cancels this channel if currently open, then transfers the supplied state and executor.

### `riwo::http::basic_duplex_channel::~basic_duplex_channel` <a name="basic-duplex-channel-destroy-basic-duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-destroy-basic-duplex-channel -->

Cancels the underlying channel if it is still open.

### `riwo::http::basic_duplex_channel::read_some` <a name="basic-duplex-channel-read-some"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-read-some -->

Reads some bytes into the supplied mutable buffer. Completion supplies the error and count; the buffer must remain valid until completion.

### `riwo::http::basic_duplex_channel::write` <a name="basic-duplex-channel-write"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-write -->

Writes bytes from one buffer, reporting the count through the completion token.

### `riwo::http::basic_duplex_channel::write` <a name="basic-duplex-channel-write-2"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-write-2 -->

Writes a sequence of buffers. Backing bytes must remain valid for an asynchronous write.

### `riwo::http::basic_duplex_channel::close` <a name="basic-duplex-channel-close"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-close -->

Closes the channel and reports completion through the supplied token.

### `riwo::http::basic_duplex_channel::cancel` <a name="basic-duplex-channel-cancel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-cancel -->

Requests cancellation on the underlying channel if a state is present.

### `riwo::http::basic_duplex_channel::get_executor` <a name="basic-duplex-channel-get-executor"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-get-executor -->

Returns the executor associated with this channel.

### `riwo::http::basic_duplex_channel::selected_protocol` <a name="basic-duplex-channel-selected-protocol"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-selected-protocol -->

Returns the protocol reported by the state. An unbound channel reports HTTP/1.1 as its fallback value.

### `riwo::http::basic_duplex_channel::is_open` <a name="basic-duplex-channel-is-open"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-is-open -->

Whether a state is bound and reports itself open.

### `riwo::http::basic_duplex_channel::remote_endpoint` <a name="basic-duplex-channel-remote-endpoint"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-remote-endpoint -->

Queries the remote TCP endpoint and writes any failure into error.

### `riwo::http::basic_duplex_channel::local_endpoint` <a name="basic-duplex-channel-local-endpoint"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-local-endpoint -->

Queries the local TCP endpoint and writes any failure into error.

### `riwo::http::basic_duplex_channel::next_layer` <a name="basic-duplex-channel-next-layer"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-next-layer -->

Returns shared access to the underlying asynchronous I/O interface, or an empty pointer when unbound.

### `riwo::http::duplex_channel` <a name="duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel -->

Default basic_duplex_channel specialization using the default executor type.

### `riwo::http::duplex_channel_io::io_handler_t` <a name="duplex-channel-io-io-handler-t"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-io-handler-t -->

Completion handler type receiving an error code and byte count.

### `riwo::http::duplex_channel_io::duplex_channel_io` <a name="duplex-channel-io-duplex-channel-io"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-duplex-channel-io -->

Default constructor for implementations of the type-erased interface.

### `riwo::http::duplex_channel_io::~duplex_channel_io` <a name="duplex-channel-io-destroy-duplex-channel-io"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-destroy-duplex-channel-io -->

Virtual destructor for destruction through the interface pointer.

### `riwo::http::duplex_channel_io::read_some` <a name="duplex-channel-io-read-some"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-read-some -->

Implementation hook for asynchronously reading into caller-owned storage and reporting bytes read.

### `riwo::http::duplex_channel_io::write` <a name="duplex-channel-io-write"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-write -->

Implementation hook for asynchronously writing a sequence of borrowed buffers and reporting bytes written.

## Errors <a name="errors"></a>

Read, write and close deliver errors according to the completion token. An unbound channel reports operation_not_permitted for I/O. Endpoint functions take an explicit error_code output.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
