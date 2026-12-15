`riwo::websocket::ctrl_payload` owns the bytes carried in a WebSocket ping or pong. Use it to build an outgoing control frame or to inspect and replace bytes in a stream callback.

## Header and CMake {#header-and-cmake}

Include `<riwo/websocket/ctrl_payload.h>` and link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Behavior {#behavior}

The constructors from a string view, C string, Asio buffer or span copy the bytes. Construction from `storage_type` moves the vector. Choose `bytes()` for binary data and `text()` when the application already knows the payload is text. Both views borrow the storage. Copy bytes you need to retain past the callback, or before an operation that can invalidate the view. Synchronize access to the same payload if it is shared across threads.

For a manual ping, use an open stream whose `stream_config::ping_interval` was set to zero. The synchronous call keeps the buffer borrowed until it returns.

```cpp
riwo::websocket::ctrl_payload ping_payload {std::string_view{"probe"}};
stream.ping(ping_payload.as_const_buffer());
```

## Declarations {#declarations}

### `riwo::websocket::ctrl_payload` {#ctrl-payload}

{{signature:riwo.websocket.ctrl-payload}}

Owns the bytes of a control frame. Copy a borrowed view before modifying or destroying its owner if you need to retain the data.

### Public members {#members-ctrl-payload-ctrl-payload}

#### `riwo::websocket::ctrl_payload::storage_type` {#ctrl-payload-storage-type}

{{signature:riwo.websocket.ctrl-payload.storage-type}}

The owning storage type, std::vector<std::byte>.

#### `riwo::websocket::ctrl_payload::value_type` {#ctrl-payload-value-type}

{{signature:riwo.websocket.ctrl-payload.value-type}}

Type of one stored byte.

#### `riwo::websocket::ctrl_payload::clear` {#ctrl-payload-clear}

{{signature:riwo.websocket.ctrl-payload.clear}}

Removes all bytes and invalidates views of the old payload.

#### `riwo::websocket::ctrl_payload::resize` {#ctrl-payload-resize}

{{signature:riwo.websocket.ctrl-payload.resize}}

Sets the byte count. Shrinking discards the suffix; growing appends zero bytes and may reallocate storage.

#### `riwo::websocket::ctrl_payload::empty` {#ctrl-payload-empty}

{{signature:riwo.websocket.ctrl-payload.empty}}

Returns true when no bytes are stored.

#### `riwo::websocket::ctrl_payload::size` {#ctrl-payload-size}

{{signature:riwo.websocket.ctrl-payload.size}}

Returns the number of bytes, including any zero bytes.

#### `riwo::websocket::ctrl_payload::text` {#ctrl-payload-text}

{{signature:riwo.websocket.ctrl-payload.text}}

Returns a borrowed string view of the bytes. It preserves embedded zero bytes and does not perform text validation.

#### `riwo::websocket::ctrl_payload::as_mutable_buffer` {#ctrl-payload-as-mutable-buffer}

{{signature:riwo.websocket.ctrl-payload.as-mutable-buffer}}

Returns a writable Asio view of the entire payload. Writes change the stored bytes.

#### `riwo::websocket::ctrl_payload::as_const_buffer` {#ctrl-payload-as-const-buffer}

{{signature:riwo.websocket.ctrl-payload.as-const-buffer}}

Returns a read-only Asio view of the entire payload. Keep the storage alive and unchanged while the view is in use.

#### `riwo::websocket::ctrl_payload::ctrl_payload` {#ctrl-payload-default}

{{signature:riwo.websocket.ctrl-payload.default}}

Creates an empty payload.

#### `riwo::websocket::ctrl_payload::ctrl_payload` {#ctrl-payload-constructor-storage}

{{signature:riwo.websocket.ctrl-payload.constructor-storage}}

Moves the supplied vector into the payload.

#### `riwo::websocket::ctrl_payload::ctrl_payload` {#ctrl-payload-constructor-string-view}

{{signature:riwo.websocket.ctrl-payload.constructor-string-view}}

Copies the bytes in the specified view, including embedded zeros.

#### `riwo::websocket::ctrl_payload::ctrl_payload` {#ctrl-payload-constructor-c-string}

{{signature:riwo.websocket.ctrl-payload.constructor-c-string}}

Copies a non-null, null-terminated string up to its first zero byte.

#### `riwo::websocket::ctrl_payload::ctrl_payload` {#ctrl-payload-constructor-buffer}

{{signature:riwo.websocket.ctrl-payload.constructor-buffer}}

Copies the bytes from the input Asio buffer.

#### `riwo::websocket::ctrl_payload::ctrl_payload` {#ctrl-payload-constructor-span}

{{signature:riwo.websocket.ctrl-payload.constructor-span}}

Copies the byte span into owned storage.

#### `riwo::websocket::ctrl_payload::assign` {#ctrl-payload-assign-string-view}

{{signature:riwo.websocket.ctrl-payload.assign-string-view}}

Replaces the bytes with a copy of the view and returns *this.

#### `riwo::websocket::ctrl_payload::assign` {#ctrl-payload-assign-c-string}

{{signature:riwo.websocket.ctrl-payload.assign-c-string}}

Replaces the bytes with a copy of a non-null, null-terminated string and returns *this.

#### `riwo::websocket::ctrl_payload::assign` {#ctrl-payload-assign-buffer}

{{signature:riwo.websocket.ctrl-payload.assign-buffer}}

Replaces the bytes with a copy of the input buffer and returns *this.

#### `riwo::websocket::ctrl_payload::assign` {#ctrl-payload-assign-span}

{{signature:riwo.websocket.ctrl-payload.assign-span}}

Replaces the bytes with a copy of the span and returns *this.

#### `riwo::websocket::ctrl_payload::operator =` {#ctrl-payload-assign-operator-string-view}

{{signature:riwo.websocket.ctrl-payload.assign-operator-string-view}}

Replaces the payload with the bytes in the view, as assign(view) does.

#### `riwo::websocket::ctrl_payload::operator =` {#ctrl-payload-assign-operator-c-string}

{{signature:riwo.websocket.ctrl-payload.assign-operator-c-string}}

Replaces the payload with the bytes of a non-null C string, as assign(payload) does.

#### `riwo::websocket::ctrl_payload::data` {#ctrl-payload-data-mutable}

{{signature:riwo.websocket.ctrl-payload.data-mutable}}

Returns a writable pointer to vector storage. Use size() for the range length.

#### `riwo::websocket::ctrl_payload::data` {#ctrl-payload-data-const}

{{signature:riwo.websocket.ctrl-payload.data-const}}

Returns a read-only pointer to vector storage. Use size() for the range length.

#### `riwo::websocket::ctrl_payload::bytes` {#ctrl-payload-bytes-mutable}

{{signature:riwo.websocket.ctrl-payload.bytes-mutable}}

Returns a writable span of the payload; assigning its elements changes the stored bytes.

#### `riwo::websocket::ctrl_payload::bytes` {#ctrl-payload-bytes-const}

{{signature:riwo.websocket.ctrl-payload.bytes-const}}

Returns a read-only span of the payload.

#### `riwo::websocket::ctrl_payload::storage` {#ctrl-payload-storage-mutable}

{{signature:riwo.websocket.ctrl-payload.storage-mutable}}

Returns the backing vector by mutable reference. If it reallocates, any existing borrowed view becomes invalid.

#### `riwo::websocket::ctrl_payload::storage` {#ctrl-payload-storage-const}

{{signature:riwo.websocket.ctrl-payload.storage-const}}

Returns the backing vector by read-only reference.

## Errors {#errors}

The container uses vector storage and can contain more than 125 bytes. Sending a ping or pong above the WebSocket control-frame limit reports `protocol_errc::ctrl_payload_too_large`. Operations that allocate storage can throw. The C-string overloads require a non-null null-terminated string.

## Related pages {#related}

- {{page:api.websocket.stream}}
- {{page:api.websocket.protocol}}

