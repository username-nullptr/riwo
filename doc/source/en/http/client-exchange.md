## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/client/exchange.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

The client exchange exposes an outbound writer through `request_body()` and an inbound reader through `reply_body()` for a single request. Stream the request if required, finish its writer, then call `wait_reply()` for the reply head and consume the reply body. A successful `release_duplex()` transfers the stream to the returned channel.

## Declarations <a name="declarations"></a>

### `basic_client_exchange` <a name="members-basic-client-exchange"></a>

#### `riwo::http::basic_client_exchange::executor_type` <a name="runtime-client-exchange-basic-client-exchange-executor-type"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_client_exchange::executor_t` <a name="runtime-client-exchange-basic-client-exchange-executor-t"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_client_exchange::body_reader_t` <a name="runtime-client-exchange-basic-client-exchange-body-reader-t"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-body-reader-t -->

Names the facade used to consume the inbound message body.

#### `riwo::http::basic_client_exchange::body_writer_t` <a name="runtime-client-exchange-basic-client-exchange-body-writer-t"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-body-writer-t -->

Names the facade used to write the outbound message body.

#### `riwo::http::basic_client_exchange::session_stream_ptr` <a name="runtime-client-exchange-basic-client-exchange-session-stream-ptr"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-session-stream-ptr -->

Shared ownership alias for `std::shared_ptr<session_stream>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange -->

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-2"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-2 -->

Attaches the supplied shared session stream and initializes exchange state from it.

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-3"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-3 -->

Attaches the supplied shared session stream and initializes exchange state from it.

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-4"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-4 -->

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_client_exchange::~basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-destroy-basic-client-exchange"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-destroy-basic-client-exchange -->

Releases resources held by the basic_client_exchange object according to its ownership contract.

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-5"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-5 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_client_exchange::operator =` <a name="runtime-client-exchange-basic-client-exchange-operator-assign"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::basic_client_exchange::wait_reply` <a name="runtime-client-exchange-basic-client-exchange-wait-reply"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-wait-reply -->

Waits for the final reply head; use the returned error before accessing response data.

#### `riwo::http::basic_client_exchange::release_duplex` <a name="runtime-client-exchange-basic-client-exchange-release-duplex"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-release-duplex -->

Attempts to take a duplex channel from the session stream after a compatible handshake. Use the channel for subsequent I/O on success.

#### `riwo::http::basic_client_exchange::cancel` <a name="runtime-client-exchange-basic-client-exchange-cancel"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-cancel -->

Requests cancellation of the exchange's attached session stream.

#### `riwo::http::basic_client_exchange::request_body` <a name="runtime-client-exchange-basic-client-exchange-request-body"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-request-body -->

Returns a borrowed writer for the outgoing request; finish the body when its last chunk is sent.

#### `riwo::http::basic_client_exchange::reply_body` <a name="runtime-client-exchange-basic-client-exchange-reply-body"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-reply-body -->

Returns a borrowed reader for the incoming reply body.

#### `riwo::http::basic_client_exchange::selected_protocol` <a name="runtime-client-exchange-basic-client-exchange-selected-protocol"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-selected-protocol -->

Returns the HTTP version negotiated by the underlying session.

#### `riwo::http::basic_client_exchange::capabilities` <a name="runtime-client-exchange-basic-client-exchange-capabilities"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-capabilities -->

Returns the capabilities of the attached session stream.

#### `riwo::http::basic_client_exchange::get_executor` <a name="runtime-client-exchange-basic-client-exchange-get-executor"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-get-executor -->

Returns the executor associated with this object.

#### `riwo::http::basic_client_exchange::extension` <a name="runtime-client-exchange-basic-client-exchange-extension"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-extension -->

Returns a borrowed protocol-specific extension pointer or null when the stream does not supply the requested type.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::client_exchange` <a name="runtime-client-exchange-client-exchange"></a>

<!-- signature:riwo.http.runtime.client-exchange.client-exchange -->

Default-executor specialization of `basic_client_exchange`.

## Errors and lifetimes <a name="errors"></a>

Completion tokens report transport and protocol errors. The default synchronous token `use_sync_t` throws on failure. Borrowed writer and reader references remain valid only while their exchange remains alive and attached. A protocol extension pointer is borrowed and may be null.

## Related pages <a name="related"></a>

- [HTTP transports, sessions and exchanges](transport-session-api.md)
- [HTTP requests and replies](client-api.md)
- [HTTP body readers, writers, sources and sinks](body-api.md)
- [HTTP buffered and streaming client example](client-example.md)
