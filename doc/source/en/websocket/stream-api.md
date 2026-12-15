## Overview <a name="overview"></a>

`basic_stream` owns one WebSocket connection after a successful client open or server upgrade. Use message operations for application data and frame operations only when the application needs to control fragmentation.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/websocket/stream.h>` and link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Behavior <a name="behavior"></a>

## Declarations <a name="declarations"></a>

The following entries cover the stream type, message and frame values, configuration, operations, and callbacks.

## Stream lifecycle <a name="lifecycle"></a>

### `riwo::websocket::basic_stream` <a name="stream"></a>

The move-only `riwo::websocket::basic_stream` is bound to its executor. A default-constructed stream is idle; `adopt()` attaches a duplex connection and moves it to the open state. A stream created by `basic_client::open()` or `upgrade()` is already adopted. With multiple executor threads, use a strand for all calls and handlers that access the same stream. One read operation and one write operation may overlap. Message writes are serialized by the bounded write queue. The client API documents the [stream type declaration](client-api.md#stream).

### `basic_stream::state()` <a name="stream-state"></a>

<!-- signature:riwo.websocket.stream.state -->

Returns `idle`, `open`, `closing`, `closed`, or `failed`. Check `is_open()` before starting application reads or writes. Operations after close or failure report the corresponding `errc` or transport error.

## Message and configuration types <a name="types"></a>

### `message_type` and `connection_state` <a name="message-type"></a>

A control frame identifies its operation through `opcode`.

#### `message_type` <a name="message-type-message-type"></a>

<!-- signature:riwo.websocket.message-type -->

Distinguishes UTF-8 text messages from binary application messages.

#### `connection_state` <a name="message-type-connection-state"></a>

<!-- signature:riwo.websocket.connection-state -->

Reports the stream's lifecycle state, including idle, open, closing, closed, and failed.

### `close_info` <a name="close-info"></a>

<!-- signature:riwo.websocket.close-info -->

`code` is empty when the peer did not send a close status. `reason` owns the received reason string. `clean` is set by the close completion result and describes whether the close handshake completed cleanly.

### `basic_message` and `message` <a name="message"></a>

#### `basic_message<Buffer>` <a name="message-basic-message"></a>

<!-- signature:riwo.websocket.basic-message -->

Stores a message type and its body in the selected buffer type. A complete message read returns this value.

#### `message` <a name="message-message-alias"></a>

<!-- signature:riwo.websocket.message-alias -->

Uses an owning `std::vector<std::byte>` buffer for the message body.

### `basic_data_frame` and `data_frame` <a name="data-frame"></a>

#### `basic_data_frame<Buffer>` <a name="data-frame-basic-data-frame"></a>

<!-- signature:riwo.websocket.basic-data-frame -->

Stores one data frame in the selected buffer type. The `continuation` and `fin` flags describe its position in a fragmented message.

#### `data_frame` <a name="data-frame-data-frame-alias"></a>

<!-- signature:riwo.websocket.data-frame-alias -->

Uses an owning `std::vector<std::byte>` buffer for the frame body.

### `message_chunk` and `message_info` <a name="message-chunk"></a>

#### `message_chunk` <a name="message-chunk-message-chunk"></a>

<!-- signature:riwo.websocket.message-chunk -->

Describes one chunk delivered to a `consume()` callback. Its bytes are borrowed until the callback returns. The offset and flags locate the chunk within the message.

#### `message_info` <a name="message-chunk-message-info"></a>

<!-- signature:riwo.websocket.message-info -->

Reports the type and total number of bytes for a complete message consumed by `consume()`.

### `adopt_options` <a name="adopt-options"></a>

<!-- signature:riwo.websocket.adopt-options -->

Use `stream_role` to identify which endpoint this stream represents. Supply bytes already read past the HTTP handshake through `pending_data`, and carry negotiated subprotocol and extension values into the adopted stream.

### Compression settings <a name="compression"></a>

#### `compression_mode` <a name="compression-compression-mode"></a>

<!-- signature:riwo.websocket.compression-mode -->

`automatic` follows the negotiated extension and stream policy. `enabled` requires compression for this message. `disabled` sends it uncompressed.

#### `write_options` <a name="compression-write-options"></a>

<!-- signature:riwo.websocket.write-options -->

Sets the compression mode for a single message write.

#### `compression_config` <a name="compression-compression-config"></a>

<!-- signature:riwo.websocket.compression-config -->

Sets the minimum message size, compressor level, and whether automatic compression applies to text and binary messages.

### `stream_config` <a name="stream-config"></a>

<!-- signature:riwo.websocket.stream-config -->

Frame and message limits default to 16 MiB. The queued write limit defaults to 64 MiB and 64 operations. Read and write fragment buffers default to 16 KiB. A positive `ping_interval` enables automatic ping and pong monitoring. `close_timeout` bounds the close handshake. Set limits to match the application's peer and memory budget.

## Adopting a connection <a name="adopt"></a>

### `basic_stream::adopt()` <a name="stream-adopt"></a>

#### `adopt(connection, options)` <a name="stream-adopt-throwing"></a>

<!-- signature:riwo.websocket.stream.adopt.throwing -->

Attaches the supplied duplex connection to an idle stream. The options carry the local role and negotiated metadata. Failure throws `riwo::system_error`.

#### `adopt(connection, options, error)` <a name="stream-adopt-error"></a>

<!-- signature:riwo.websocket.stream.adopt.error -->

Attaches the connection using the same options and reports failure through `error_code`. A failed adoption does not open the stream.

### `basic_stream::read()` <a name="stream-read"></a>

<!-- signature:riwo.websocket.stream.read -->

Reads one complete data message and returns its `message_type` and body. The default buffer is `std::vector<std::byte>`. Supply another supported buffer type as the template argument when desired. A message exceeding `stream_config::max_message_size` fails with `errc::message_too_big`. Text messages are checked for valid UTF-8.

### `basic_stream::consume()` <a name="stream-consume"></a>

<!-- signature:riwo.websocket.stream.consume -->

Delivers message chunks to a synchronous consumer and returns `message_info` when the message finishes. Each `message_chunk` identifies the message type, byte offset, and whether the chunk is first or last. The consumer must not retain the chunk's borrowed body view after it returns. Use this operation for large messages that should not be assembled into one application buffer.

### `basic_stream::read_frame()` <a name="stream-read-frame"></a>

<!-- signature:riwo.websocket.stream.read-frame -->

Reads one data frame, exposing the `continuation` and `fin` flags. A fragmented message can therefore span several calls. Prefer `read()` unless the application implements a framing-aware protocol.

## Sending messages <a name="writing"></a>

### `basic_stream::write_text()` <a name="stream-write-text"></a>

<!-- signature:riwo.websocket.stream.write-text -->

Sends one UTF-8 text message. The string view is borrowed until completion. The result is the number of application payload bytes sent. The asynchronous write queue is bounded by `max_queued_write_bytes` and `max_queued_write_operations`; a full queue reports `errc::write_queue_full`.

### `basic_stream::write_binary()` <a name="stream-write-binary"></a>

<!-- signature:riwo.websocket.stream.write-binary -->

Sends one binary message. The buffer must remain valid until asynchronous completion. Use the overload taking `write_options` to select automatic, enabled, or disabled per-message compression.

### Generic `write()` overloads <a name="stream-write"></a>

For asynchronous writes, keep the input bytes valid until completion. A detached token copies the payload before returning. The `write_options` overloads choose compression for this message.

#### `write<Type>(body, token)` <a name="stream-write-typed"></a>

<!-- signature:riwo.websocket.stream.write.typed -->

Sends one buffer as a complete message whose type is selected at compile time.

#### `write(type, body, token)` <a name="stream-write-buffer"></a>

<!-- signature:riwo.websocket.stream.write.buffer -->

Sends one buffer as a complete message whose type is selected at runtime.

#### `write(type, buffers, token)` <a name="stream-write-buffers"></a>

<!-- signature:riwo.websocket.stream.write.buffers -->

Sends a span of buffers as one complete message whose type is selected at runtime.

#### `write<Type>(body, options, token)` <a name="stream-write-typed-options"></a>

<!-- signature:riwo.websocket.stream.write.typed.options -->

Sends one buffer with a compile-time message type and overrides the default compression choice for this write.

#### `write(type, body, options, token)` <a name="stream-write-buffer-options"></a>

<!-- signature:riwo.websocket.stream.write.buffer.options -->

Sends one buffer with a runtime message type and the supplied compression option.

#### `write(type, buffers, options, token)` <a name="stream-write-buffers-options"></a>

<!-- signature:riwo.websocket.stream.write.buffers.options -->

Sends a span of buffers as one message with the supplied runtime type and compression option.

#### `write_text(text, options, token)` <a name="stream-write-text-options"></a>

<!-- signature:riwo.websocket.stream.write-text.options -->

Sends one UTF-8 text message with the supplied compression option.

#### `write_binary(body, options, token)` <a name="stream-write-binary-options"></a>

<!-- signature:riwo.websocket.stream.write-binary.options -->

Sends one binary message with the supplied compression option.

### `basic_stream::write_frame()` <a name="stream-write-frame"></a>

<!-- signature:riwo.websocket.stream.write-frame -->

Sends one data frame with explicit `fin` and continuation state. The frame type must be text or binary for a new message, and continuation frames must follow a fragmented message. This lower-level operation is for applications that manage fragmentation and should not be mixed with a partially written message.

### `basic_stream::wait_written()` <a name="stream-wait-written"></a>

<!-- signature:riwo.websocket.stream.wait-written -->

Waits until queued writes finish. It does not close the connection. Check the operation result because a queued write can fail after it was accepted.

### `basic_stream::on_ping()` and `on_pong()` <a name="stream-control-callbacks"></a>

Callbacks may return `void` or an awaitable. Use asynchronous reading for awaitable callbacks. A synchronous read reports `operation_not_supported` if it encounters such a callback.

#### `on_ping(callback)` <a name="stream-control-callbacks-on-ping"></a>

<!-- signature:riwo.websocket.stream.on-ping -->

Registers a callback for incoming ping frames. The mutable payload can be changed before the automatic pong is sent.

#### `on_pong(callback)` <a name="stream-control-callbacks-on-pong"></a>

<!-- signature:riwo.websocket.stream.on-pong -->

Registers a callback to inspect incoming pong frames through a mutable payload reference.

### `ctrl_payload` <a name="ctrl-payload"></a>

[`riwo::websocket::ctrl_payload`](ctrl-payload.md#ctrl-payload)

This owning byte container represents a ping or pong payload. Its `text()` view and `bytes()` spans borrow the container and remain valid only while its storage is unchanged. Control-frame payloads are limited by the WebSocket protocol to 125 bytes.

## Control frames and closing <a name="control"></a>

### `basic_stream::ping(payload)` <a name="stream-ping"></a>

<!-- signature:riwo.websocket.stream.ping -->

Sends a ping carrying the supplied payload and completes with the number of payload bytes written. The payload is borrowed until completion. The no-argument overload sends an empty payload. A stream configured with automatic ping management reserves control-frame handling, so manual ping or pong can report `operation_not_permitted` while that management is active.

### Empty ping and pong operations <a name="stream-pong"></a>

When automatic ping management is active, manual control writes can complete with `operation_not_permitted`.

#### `ping(token)` <a name="stream-pong-ping-empty"></a>

<!-- signature:riwo.websocket.stream.ping.empty -->

Sends a ping frame without a payload and completes with the number of payload bytes written.

#### `pong(token)` <a name="stream-pong-pong-empty"></a>

<!-- signature:riwo.websocket.stream.pong.empty -->

Sends a pong frame without a payload.

#### `pong(payload, token)` <a name="stream-pong-payload"></a>

<!-- signature:riwo.websocket.stream.pong.payload -->

Sends the supplied bytes in a pong frame. Keep the buffer valid until the operation completes.

### `basic_stream::close()` <a name="stream-close"></a>

The close sequence is bounded by `close_timeout` and returns information about the peer's close. Use `wait_closed()` to observe closing initiated elsewhere.

#### `close(token)` <a name="stream-close-default"></a>

<!-- signature:riwo.websocket.stream.close.default -->

Starts a close handshake using a normal-closure frame with no reason text.

#### `close(frame, token)` <a name="stream-close-close"></a>

<!-- signature:riwo.websocket.stream.close -->

Starts the close handshake with the supplied status and reason. The operation takes ownership of the frame value.

### `basic_stream::cancel()` <a name="stream-cancel"></a>

#### `cancel()` <a name="stream-cancel-cancel"></a>

<!-- signature:riwo.websocket.stream.cancel -->

Requests cancellation of active transport operations and returns `*this`. Use `close()` for the WebSocket close handshake.

#### `cancel(error)` <a name="stream-cancel-error"></a>

<!-- signature:riwo.websocket.stream.cancel.error -->

Requests the same cancellation through the nonthrowing overload. The implementation clears the supplied `error_code` after requesting transport cancellation.

### `basic_stream::peer_close()` <a name="peer-close"></a>

<!-- signature:riwo.websocket.stream.peer-close -->

Returns the close information received from the peer, when available. `close_info::clean` reports whether the close handshake completed cleanly.

### `wait_closed()` and `on_closed()` <a name="wait-closed"></a>

#### `wait_closed(token)` <a name="wait-closed-wait-closed"></a>

<!-- signature:riwo.websocket.stream.wait-closed -->

Waits for stream closure and returns `close_info` without initiating a close handshake.

#### `on_closed(callback)` <a name="wait-closed-on-closed"></a>

<!-- signature:riwo.websocket.stream.on-closed -->

Stores a callback for the one-time closure notification. A registration after notification has been delivered is ignored.

### `closed_callback` <a name="closed-callback"></a>

<!-- signature:riwo.websocket.closed-callback -->

The callback receives a const reference to `close_info`. Copy the value if it is needed after the callback returns.

### `shutdown()` <a name="shutdown"></a>

#### `shutdown()` <a name="shutdown-shutdown"></a>

<!-- signature:riwo.websocket.stream.shutdown -->

Closes the underlying connection immediately without a WebSocket close handshake. Failure throws `riwo::system_error`.

#### `shutdown(error)` <a name="shutdown-error"></a>

<!-- signature:riwo.websocket.stream.shutdown.error -->

Performs the same immediate shutdown and reports any transport shutdown failure through `error_code`.

## Stream observations <a name="observations"></a>

### `get_executor()` <a name="observations-get-executor"></a>

<!-- signature:riwo.websocket.stream.get-executor -->

Returns the executor used by the stream's asynchronous operations.

### `is_open()` <a name="observations-is-open"></a>

<!-- signature:riwo.websocket.stream.is-open -->

Returns `true` exactly when the stream state is `connection_state::open`.

### `is_closing()` <a name="observations-is-closing"></a>

<!-- signature:riwo.websocket.stream.is-closing -->

Returns `true` exactly when the stream state is `connection_state::closing`.

### `stream_role()` <a name="observations-role"></a>

<!-- signature:riwo.websocket.stream.role -->

Returns whether the local endpoint is acting as the WebSocket client or server.

### `negotiated_subprotocol()` <a name="observations-negotiated-subprotocol"></a>

<!-- signature:riwo.websocket.stream.negotiated-subprotocol -->

Returns an owning copy of the negotiated subprotocol name. An empty string means no subprotocol was selected.

### `negotiated_extensions()` <a name="observations-negotiated-extensions"></a>

<!-- signature:riwo.websocket.stream.negotiated-extensions -->

Returns an owning copy of the negotiated extensions and their parameters.

### `config()` <a name="observations-config"></a>

<!-- signature:riwo.websocket.stream.config -->

Returns a copy of the stream configuration, including size limits, timers, and compression policy.

### `remote_endpoint()` <a name="observations-remote-endpoint"></a>

<!-- signature:riwo.websocket.stream.remote-endpoint -->

Returns the peer's TCP endpoint by value. Without an attached connection, it returns a default-constructed endpoint.

### `local_endpoint()` <a name="observations-local-endpoint"></a>

<!-- signature:riwo.websocket.stream.local-endpoint -->

Returns the local TCP endpoint by value. Without an attached connection, it returns a default-constructed endpoint.

## Limits <a name="limits"></a>

`stream_config` controls frame and message limits, queued write limits, read and fragment buffer sizes, ping interval, close timeout, and compression. The defaults cap frames and messages at 16 MiB and queued writes at 64 MiB. Keep message-level APIs for ordinary data exchange; frame APIs expose protocol details and require the caller to preserve fragmentation state.

## Errors <a name="errors"></a>

Stream operations report WebSocket protocol, size limit, queue limit, close state, transport, and cancellation errors through their completion token. The connection must remain alive until each asynchronous operation completes.

## Members, overloads, and values <a name="member-reference"></a>

### `stream_config` <a name="members-stream-stream-config"></a>

#### `riwo::websocket::stream_config::max_frame_size` <a name="stream-config-max-frame-size"></a>

<!-- signature:riwo.websocket.stream-config.max-frame-size -->

Maximum payload size of one frame in bytes. A zero limit disables the size check.

#### `riwo::websocket::stream_config::max_message_size` <a name="stream-config-max-message-size"></a>

<!-- signature:riwo.websocket.stream-config.max-message-size -->

Maximum complete message size in bytes, including decompressed data. Zero disables this message limit.

#### `riwo::websocket::stream_config::max_queued_write_bytes` <a name="stream-config-max-queued-write-bytes"></a>

<!-- signature:riwo.websocket.stream-config.max-queued-write-bytes -->

Limits the total bytes charged to the asynchronous application write queue. A zero value leaves no queue capacity.

#### `riwo::websocket::stream_config::max_queued_write_operations` <a name="stream-config-max-queued-write-operations"></a>

<!-- signature:riwo.websocket.stream-config.max-queued-write-operations -->

Limits the number of queued application write operations. A zero value leaves no queue capacity.

#### `riwo::websocket::stream_config::read_buffer_size` <a name="stream-config-read-buffer-size"></a>

<!-- signature:riwo.websocket.stream-config.read-buffer-size -->

Size of the receive buffer allocation in bytes. Adoption rejects a zero size.

#### `riwo::websocket::stream_config::write_fragment_size` <a name="stream-config-write-fragment-size"></a>

<!-- signature:riwo.websocket.stream-config.write-fragment-size -->

Target size in bytes for fragments generated by message writes. Zero sends the message as one frame. Frame and message limits still apply.

#### `riwo::websocket::stream_config::ping_interval` <a name="stream-config-ping-interval"></a>

<!-- signature:riwo.websocket.stream-config.ping-interval -->

Interval for automatic pings and pong monitoring. Zero disables automatic ping and pong handling. Adoption rejects negative intervals.

#### `riwo::websocket::stream_config::pong_timeout_retries` <a name="stream-config-pong-timeout-retries"></a>

<!-- signature:riwo.websocket.stream-config.pong-timeout-retries -->

Number of retries after a missing matching pong. At the default zero, a missing pong at the next timer tick fails the stream.

#### `riwo::websocket::stream_config::close_timeout` <a name="stream-config-close-timeout"></a>

<!-- signature:riwo.websocket.stream-config.close-timeout -->

Time allowed for the close sequence. A nonpositive duration bypasses the wait for the peer close handshake.

#### `riwo::websocket::stream_config::compression` <a name="stream-config-compression"></a>

<!-- signature:riwo.websocket.stream-config.compression -->

Controls automatic text and binary compression after permessage-deflate negotiation.

### `compression_config` <a name="members-stream-compression-config"></a>

#### `riwo::websocket::compression_config::min_message_size` <a name="compression-config-min-message-size"></a>

<!-- signature:riwo.websocket.compression-config.min-message-size -->

Minimum uncompressed message size eligible for automatic compression. A forced-compression write can bypass this threshold.

#### `riwo::websocket::compression_config::level` <a name="compression-config-level"></a>

<!-- signature:riwo.websocket.compression-config.level -->

Zlib compression level from 0 to 9, or -1 to use its default. Adoption rejects values outside that range.

#### `riwo::websocket::compression_config::compress_text` <a name="compression-config-compress-text"></a>

<!-- signature:riwo.websocket.compression-config.compress-text -->

Allows automatic compression for text messages when compression is negotiated and the threshold is met.

#### `riwo::websocket::compression_config::compress_binary` <a name="compression-config-compress-binary"></a>

<!-- signature:riwo.websocket.compression-config.compress-binary -->

Allows automatic compression for binary messages when compression is negotiated and the threshold is met.

### `compression_mode` <a name="members-stream-compression-mode"></a>

#### `riwo::websocket::compression_mode::automatic` <a name="compression-mode-automatic"></a>

<!-- signature:riwo.websocket.compression-mode.automatic -->

Allows compression according to negotiation, message size, and per-type configuration.

#### `riwo::websocket::compression_mode::enabled` <a name="compression-mode-enabled"></a>

<!-- signature:riwo.websocket.compression-mode.enabled -->

Requires compression for this message. Reports errc::unsupported_extension if permessage-deflate is unavailable on the stream.

#### `riwo::websocket::compression_mode::disabled` <a name="compression-mode-disabled"></a>

<!-- signature:riwo.websocket.compression-mode.disabled -->

Writes this message without compression.

### `write_options` <a name="members-stream-write-options"></a>

#### `riwo::websocket::write_options::compression` <a name="write-options-compression"></a>

<!-- signature:riwo.websocket.write-options.compression -->

Selects compression behavior for one message write. Defaults to automatic.

### `message_type` <a name="members-stream-message-type"></a>

#### `riwo::websocket::message_type::text` <a name="message-type-text"></a>

<!-- signature:riwo.websocket.message-type.text -->

Marks a UTF-8 text message. The stream validates UTF-8 when reading or writing text frames.

#### `riwo::websocket::message_type::binary` <a name="message-type-binary"></a>

<!-- signature:riwo.websocket.message-type.binary -->

Marks a message whose bytes are treated as binary data.

### `connection_state` <a name="members-stream-connection-state"></a>

#### `riwo::websocket::connection_state::idle` <a name="connection-state-idle"></a>

<!-- signature:riwo.websocket.connection-state.idle -->

The stream has yet to adopt a connection.

#### `riwo::websocket::connection_state::open` <a name="connection-state-open"></a>

<!-- signature:riwo.websocket.connection-state.open -->

The connection has been adopted and accepts data operations.

#### `riwo::websocket::connection_state::closing` <a name="connection-state-closing"></a>

<!-- signature:riwo.websocket.connection-state.closing -->

The close sequence has started.

#### `riwo::websocket::connection_state::closed` <a name="connection-state-closed"></a>

<!-- signature:riwo.websocket.connection-state.closed -->

The transport is closed.

#### `riwo::websocket::connection_state::failed` <a name="connection-state-failed"></a>

<!-- signature:riwo.websocket.connection-state.failed -->

The stream recorded a terminal transport or protocol failure.

### `close_info` <a name="members-stream-close-info"></a>

#### `riwo::websocket::close_info::code` <a name="close-info-code"></a>

<!-- signature:riwo.websocket.close-info.code -->

Peer-provided close status, if a status was present in the close frame.

#### `riwo::websocket::close_info::reason` <a name="close-info-reason"></a>

<!-- signature:riwo.websocket.close-info.reason -->

Owns the reason bytes supplied by the peer, if any.

#### `riwo::websocket::close_info::clean` <a name="close-info-clean"></a>

<!-- signature:riwo.websocket.close-info.clean -->

Indicates whether the close sequence completed cleanly.

### `basic_message` <a name="members-stream-basic-message"></a>

#### `riwo::websocket::basic_message::type` <a name="message-body-type"></a>

<!-- signature:riwo.websocket.message.type -->

Text or binary classification of the complete message. Defaults to binary.

#### `riwo::websocket::basic_message::body` <a name="message-body"></a>

<!-- signature:riwo.websocket.message.body -->

Stores the complete message in the caller-selected Buffer type.

### `basic_data_frame` <a name="members-stream-basic-data-frame"></a>

#### `riwo::websocket::basic_data_frame::type` <a name="data-frame-type"></a>

<!-- signature:riwo.websocket.data-frame.type -->

Text or binary classification of the message containing the frame.

#### `riwo::websocket::basic_data_frame::body` <a name="data-frame-body"></a>

<!-- signature:riwo.websocket.data-frame.body -->

Stores this frame's payload in the caller-selected Buffer type.

#### `riwo::websocket::basic_data_frame::continuation` <a name="data-frame-continuation"></a>

<!-- signature:riwo.websocket.data-frame.continuation -->

True when the frame continues a fragmented message.

#### `riwo::websocket::basic_data_frame::fin` <a name="data-frame-fin"></a>

<!-- signature:riwo.websocket.data-frame.fin -->

True for the final fragment or a complete single-frame message.

### `message_chunk` <a name="members-stream-message-chunk"></a>

#### `riwo::websocket::message_chunk::type` <a name="message-chunk-type"></a>

<!-- signature:riwo.websocket.message-chunk.type -->

Text or binary classification of the message containing the chunk.

#### `riwo::websocket::message_chunk::body` <a name="message-chunk-body"></a>

<!-- signature:riwo.websocket.message-chunk.body -->

Borrows the chunk bytes. Consume or copy them within the callback before retaining any data.

#### `riwo::websocket::message_chunk::offset` <a name="message-chunk-offset"></a>

<!-- signature:riwo.websocket.message-chunk.offset -->

Byte position of the chunk in the message, starting at zero.

#### `riwo::websocket::message_chunk::first` <a name="message-chunk-first"></a>

<!-- signature:riwo.websocket.message-chunk.first -->

True for the first delivered chunk of a message.

#### `riwo::websocket::message_chunk::last` <a name="message-chunk-last"></a>

<!-- signature:riwo.websocket.message-chunk.last -->

True for the last delivered chunk of a message.

### `message_info` <a name="members-stream-message-info"></a>

#### `riwo::websocket::message_info::type` <a name="message-info-type"></a>

<!-- signature:riwo.websocket.message-info.type -->

Text or binary classification of the consumed message.

#### `riwo::websocket::message_info::size` <a name="message-info-size"></a>

<!-- signature:riwo.websocket.message-info.size -->

Total number of message bytes delivered by consume().

### `adopt_options` <a name="members-stream-adopt-options"></a>

#### `riwo::websocket::adopt_options::stream_role` <a name="adopt-options-stream-role"></a>

<!-- signature:riwo.websocket.adopt-options.stream-role -->

Local client or server role. Controls the masking rules.

#### `riwo::websocket::adopt_options::pending_data` <a name="adopt-options-pending-data"></a>

<!-- signature:riwo.websocket.adopt-options.pending-data -->

Owns bytes already read from the transport beyond the handshake. The stream consumes them before reading more from the channel.

#### `riwo::websocket::adopt_options::negotiated_subprotocol` <a name="adopt-options-negotiated-subprotocol"></a>

<!-- signature:riwo.websocket.adopt-options.negotiated-subprotocol -->

Owns the subprotocol name selected for the connection, if one was selected.

#### `riwo::websocket::adopt_options::negotiated_extensions` <a name="adopt-options-negotiated-extensions"></a>

<!-- signature:riwo.websocket.adopt-options.negotiated-extensions -->

Owns the negotiated extensions. Adoption validates that the stream supports the selected extensions.

### `basic_stream` <a name="members-stream-basic-stream"></a>

#### `riwo::websocket::basic_stream::executor_type` <a name="stream-executor-type"></a>

<!-- signature:riwo.websocket.stream.executor-type -->

Executor template argument for the stream.

#### `riwo::websocket::basic_stream::executor_t` <a name="stream-executor-t"></a>

<!-- signature:riwo.websocket.stream.executor-t -->

Alias for executor_type.

#### `riwo::websocket::basic_stream::config_t` <a name="stream-config-t"></a>

<!-- signature:riwo.websocket.stream.config-t -->

Alias for stream_config.

#### `riwo::websocket::basic_stream::close_frame_t` <a name="stream-close-frame-t"></a>

<!-- signature:riwo.websocket.stream.close-frame-t -->

Close frame value used to initiate closing.

#### `riwo::websocket::basic_stream::close_info_t` <a name="stream-close-info-t"></a>

<!-- signature:riwo.websocket.stream.close-info-t -->

Close information retained after termination.

#### `riwo::websocket::basic_stream::ctrl_payload_t` <a name="stream-ctrl-payload-t"></a>

<!-- signature:riwo.websocket.stream.ctrl-payload-t -->

Owning byte payload for ping and pong.

#### `riwo::websocket::basic_stream::closed_callback_t` <a name="stream-closed-callback-t"></a>

<!-- signature:riwo.websocket.stream.closed-callback-t -->

Callback type for receiving close information.

#### `riwo::websocket::basic_stream::message_chunk_t` <a name="stream-message-chunk-t"></a>

<!-- signature:riwo.websocket.stream.message-chunk-t -->

Borrowed chunk of an incoming message.

#### `riwo::websocket::basic_stream::message_info_t` <a name="stream-message-info-t"></a>

<!-- signature:riwo.websocket.stream.message-info-t -->

Metadata of a consumed incoming message.

#### `riwo::websocket::basic_stream::adopt_options_t` <a name="stream-adopt-options-t"></a>

<!-- signature:riwo.websocket.stream.adopt-options-t -->

Options for adopting a connection after a handshake.

#### `riwo::websocket::basic_stream::connection_t` <a name="stream-connection-t"></a>

<!-- signature:riwo.websocket.stream.connection-t -->

Underlying HTTP duplex channel, specialized with the stream executor.

#### `riwo::websocket::basic_stream::connection_ptr` <a name="stream-connection-ptr"></a>

<!-- signature:riwo.websocket.stream.connection-ptr -->

Shared ownership of a connection_t suitable for adopt().

#### `riwo::websocket::basic_stream::recv_buf` <a name="stream-recv-buf"></a>

<!-- signature:riwo.websocket.stream.recv-buf -->

Rebinds basic_message to a caller-selected buffer type.

#### `riwo::websocket::basic_stream::body_type` <a name="stream-body-type"></a>

<!-- signature:riwo.websocket.stream.body-type -->

Alias for message_type.

#### `riwo::websocket::basic_stream::task_token_v` <a name="stream-task-token-v"></a>

<!-- signature:riwo.websocket.stream.task-token-v -->

Tests completion tokens for tasks requiring a delivered result or error. Detached completion is excluded.

#### `riwo::websocket::basic_stream::completion_token_v` <a name="stream-completion-token-v"></a>

<!-- signature:riwo.websocket.stream.completion-token-v -->

Tests completion tokens, including supported timeout wrappers, for operations that allow detached completion.

#### `riwo::websocket::basic_stream::control_callback_v` <a name="stream-control-callback-v"></a>

<!-- signature:riwo.websocket.stream.control-callback-v -->

Checks whether a callback can be called with a mutable ctrl_payload reference.

#### `riwo::websocket::basic_stream::~basic_stream` <a name="stream-destroy-basic-stream"></a>

<!-- signature:riwo.websocket.stream.destroy-basic-stream -->

Releases the stream and disposes of its transport. Use close() explicitly when the application needs to observe a completed closing handshake.

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-constructor-default"></a>

<!-- signature:riwo.websocket.stream.constructor-default -->

Constructs an idle stream with the current Riwo executor and default configuration.

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-constructor-config"></a>

<!-- signature:riwo.websocket.stream.constructor-config -->

Constructs an idle stream with the current Riwo executor and the supplied limits and settings.

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-constructor-executor"></a>

<!-- signature:riwo.websocket.stream.constructor-executor -->

Constructs an idle stream using the supplied compatible executor and optional configuration.

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-move-constructor"></a>

<!-- signature:riwo.websocket.stream.move-constructor -->

Transfers ownership of stream state to the destination.

#### `riwo::websocket::basic_stream::operator =` <a name="stream-move-assignment"></a>

<!-- signature:riwo.websocket.stream.move-assignment -->

Transfers stream state to the destination and returns *this. Complete or close existing work before replacing an active stream.

### Concept constraints <a name="members-stream-concepts"></a>

#### `riwo::websocket::concepts::buffer` <a name="stream-buffer-concept"></a>

<!-- signature:riwo.websocket.stream.buffer-concept -->

Constrains the buffer types accepted by typed WebSocket message and frame operations. It accepts [Core](../modules/core-index.md) buffer types with array buffers excluded.

## Related pages <a name="related"></a>

- [WebSocket client handshakes and messages](client-api.md)
- [WebSocket server routes and handshakes](server-api.md)
- [WebSocket echo example](echo-example.md)
