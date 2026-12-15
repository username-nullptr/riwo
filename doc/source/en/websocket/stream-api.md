## Overview {#overview}

`basic_stream` owns one WebSocket connection after a successful client open or server upgrade. Use message operations for application data and frame operations only when the application needs to control fragmentation.

## Header and CMake {#header-and-cmake}

Include `<riwo/websocket/stream.h>` and link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Behavior {#behavior}

## Declarations {#declarations}

The following entries cover the stream type, message and frame values, configuration, operations, and callbacks.

## Stream lifecycle {#lifecycle}

### `riwo::websocket::basic_stream` {#stream}

The move-only `riwo::websocket::basic_stream` is bound to its executor. A default-constructed stream is idle; `adopt()` attaches a duplex connection and moves it to the open state. A stream created by `basic_client::open()` or `upgrade()` is already adopted. With multiple executor threads, use a strand for all calls and handlers that access the same stream. One read operation and one write operation may overlap. Message writes are serialized by the bounded write queue. The client API documents the [stream type declaration]({{page:api.websocket.client#stream}}).

### `basic_stream::state()` {#stream-state}

{{signature:riwo.websocket.stream.state}}

Returns `idle`, `open`, `closing`, `closed`, or `failed`. Check `is_open()` before starting application reads or writes. Operations after close or failure report the corresponding `errc` or transport error.

## Message and configuration types {#types}

### `message_type` and `connection_state` {#message-type}

A control frame identifies its operation through `opcode`.

#### `message_type` {#message-type-message-type}

{{signature:riwo.websocket.message-type}}

Distinguishes UTF-8 text messages from binary application messages.

#### `connection_state` {#message-type-connection-state}

{{signature:riwo.websocket.connection-state}}

Reports the stream's lifecycle state, including idle, open, closing, closed, and failed.

### `close_info` {#close-info}

{{signature:riwo.websocket.close-info}}

`code` is empty when the peer did not send a close status. `reason` owns the received reason string. `clean` is set by the close completion result and describes whether the close handshake completed cleanly.

### `basic_message` and `message` {#message}

#### `basic_message<Buffer>` {#message-basic-message}

{{signature:riwo.websocket.basic-message}}

Stores a message type and its body in the selected buffer type. A complete message read returns this value.

#### `message` {#message-message-alias}

{{signature:riwo.websocket.message-alias}}

Uses an owning `std::vector<std::byte>` buffer for the message body.

### `basic_data_frame` and `data_frame` {#data-frame}

#### `basic_data_frame<Buffer>` {#data-frame-basic-data-frame}

{{signature:riwo.websocket.basic-data-frame}}

Stores one data frame in the selected buffer type. The `continuation` and `fin` flags describe its position in a fragmented message.

#### `data_frame` {#data-frame-data-frame-alias}

{{signature:riwo.websocket.data-frame-alias}}

Uses an owning `std::vector<std::byte>` buffer for the frame body.

### `message_chunk` and `message_info` {#message-chunk}

#### `message_chunk` {#message-chunk-message-chunk}

{{signature:riwo.websocket.message-chunk}}

Describes one chunk delivered to a `consume()` callback. Its bytes are borrowed until the callback returns. The offset and flags locate the chunk within the message.

#### `message_info` {#message-chunk-message-info}

{{signature:riwo.websocket.message-info}}

Reports the type and total number of bytes for a complete message consumed by `consume()`.

### `adopt_options` {#adopt-options}

{{signature:riwo.websocket.adopt-options}}

Use `stream_role` to identify which endpoint this stream represents. Supply bytes already read past the HTTP handshake through `pending_data`, and carry negotiated subprotocol and extension values into the adopted stream.

### Compression settings {#compression}

#### `compression_mode` {#compression-compression-mode}

{{signature:riwo.websocket.compression-mode}}

`automatic` follows the negotiated extension and stream policy. `enabled` requires compression for this message. `disabled` sends it uncompressed.

#### `write_options` {#compression-write-options}

{{signature:riwo.websocket.write-options}}

Sets the compression mode for a single message write.

#### `compression_config` {#compression-compression-config}

{{signature:riwo.websocket.compression-config}}

Sets the minimum message size, compressor level, and whether automatic compression applies to text and binary messages.

### `stream_config` {#stream-config}

{{signature:riwo.websocket.stream-config}}

Frame and message limits default to 16 MiB. The queued write limit defaults to 64 MiB and 64 operations. Read and write fragment buffers default to 16 KiB. A positive `ping_interval` enables automatic ping and pong monitoring. `close_timeout` bounds the close handshake. Set limits to match the application's peer and memory budget.

## Adopting a connection {#adopt}

### `basic_stream::adopt()` {#stream-adopt}

#### `adopt(connection, options)` {#stream-adopt-throwing}

{{signature:riwo.websocket.stream.adopt.throwing}}

Attaches the supplied duplex connection to an idle stream. The options carry the local role and negotiated metadata. Failure throws `riwo::system_error`.

#### `adopt(connection, options, error)` {#stream-adopt-error}

{{signature:riwo.websocket.stream.adopt.error}}

Attaches the connection using the same options and reports failure through `error_code`. A failed adoption does not open the stream.

### `basic_stream::read()` {#stream-read}

{{signature:riwo.websocket.stream.read}}

Reads one complete data message and returns its `message_type` and body. The default buffer is `std::vector<std::byte>`. Supply another supported buffer type as the template argument when desired. A message exceeding `stream_config::max_message_size` fails with `errc::message_too_big`. Text messages are checked for valid UTF-8.

### `basic_stream::consume()` {#stream-consume}

{{signature:riwo.websocket.stream.consume}}

Delivers message chunks to a synchronous consumer and returns `message_info` when the message finishes. Each `message_chunk` identifies the message type, byte offset, and whether the chunk is first or last. The consumer must not retain the chunk's borrowed body view after it returns. Use this operation for large messages that should not be assembled into one application buffer.

### `basic_stream::read_frame()` {#stream-read-frame}

{{signature:riwo.websocket.stream.read-frame}}

Reads one data frame, exposing the `continuation` and `fin` flags. A fragmented message can therefore span several calls. Prefer `read()` unless the application implements a framing-aware protocol.

## Sending messages {#writing}

### `basic_stream::write_text()` {#stream-write-text}

{{signature:riwo.websocket.stream.write-text}}

Sends one UTF-8 text message. The string view is borrowed until completion. The result is the number of application payload bytes sent. The asynchronous write queue is bounded by `max_queued_write_bytes` and `max_queued_write_operations`; a full queue reports `errc::write_queue_full`.

### `basic_stream::write_binary()` {#stream-write-binary}

{{signature:riwo.websocket.stream.write-binary}}

Sends one binary message. The buffer must remain valid until asynchronous completion. Use the overload taking `write_options` to select automatic, enabled, or disabled per-message compression.

### Generic `write()` overloads {#stream-write}

For asynchronous writes, keep the input bytes valid until completion. A detached token copies the payload before returning. The `write_options` overloads choose compression for this message.

#### `write<Type>(body, token)` {#stream-write-typed}

{{signature:riwo.websocket.stream.write.typed}}

Sends one buffer as a complete message whose type is selected at compile time.

#### `write(type, body, token)` {#stream-write-buffer}

{{signature:riwo.websocket.stream.write.buffer}}

Sends one buffer as a complete message whose type is selected at runtime.

#### `write(type, buffers, token)` {#stream-write-buffers}

{{signature:riwo.websocket.stream.write.buffers}}

Sends a span of buffers as one complete message whose type is selected at runtime.

#### `write<Type>(body, options, token)` {#stream-write-typed-options}

{{signature:riwo.websocket.stream.write.typed.options}}

Sends one buffer with a compile-time message type and overrides the default compression choice for this write.

#### `write(type, body, options, token)` {#stream-write-buffer-options}

{{signature:riwo.websocket.stream.write.buffer.options}}

Sends one buffer with a runtime message type and the supplied compression option.

#### `write(type, buffers, options, token)` {#stream-write-buffers-options}

{{signature:riwo.websocket.stream.write.buffers.options}}

Sends a span of buffers as one message with the supplied runtime type and compression option.

#### `write_text(text, options, token)` {#stream-write-text-options}

{{signature:riwo.websocket.stream.write-text.options}}

Sends one UTF-8 text message with the supplied compression option.

#### `write_binary(body, options, token)` {#stream-write-binary-options}

{{signature:riwo.websocket.stream.write-binary.options}}

Sends one binary message with the supplied compression option.

### `basic_stream::write_frame()` {#stream-write-frame}

{{signature:riwo.websocket.stream.write-frame}}

Sends one data frame with explicit `fin` and continuation state. The frame type must be text or binary for a new message, and continuation frames must follow a fragmented message. This lower-level operation is for applications that manage fragmentation and should not be mixed with a partially written message.

### `basic_stream::wait_written()` {#stream-wait-written}

{{signature:riwo.websocket.stream.wait-written}}

Waits until queued writes finish. It does not close the connection. Check the operation result because a queued write can fail after it was accepted.

### `basic_stream::on_ping()` and `on_pong()` {#stream-control-callbacks}

Callbacks may return `void` or an awaitable. Use asynchronous reading for awaitable callbacks. A synchronous read reports `operation_not_supported` if it encounters such a callback.

#### `on_ping(callback)` {#stream-control-callbacks-on-ping}

{{signature:riwo.websocket.stream.on-ping}}

Registers a callback for incoming ping frames. The mutable payload can be changed before the automatic pong is sent.

#### `on_pong(callback)` {#stream-control-callbacks-on-pong}

{{signature:riwo.websocket.stream.on-pong}}

Registers a callback to inspect incoming pong frames through a mutable payload reference.

### `ctrl_payload` {#ctrl-payload}

{{api:riwo.websocket.ctrl-payload}}

This owning byte container represents a ping or pong payload. Its `text()` view and `bytes()` spans borrow the container and remain valid only while its storage is unchanged. Control-frame payloads are limited by the WebSocket protocol to 125 bytes.

## Control frames and closing {#control}

### `basic_stream::ping(payload)` {#stream-ping}

{{signature:riwo.websocket.stream.ping}}

Sends a ping carrying the supplied payload and completes with the number of payload bytes written. The payload is borrowed until completion. The no-argument overload sends an empty payload. A stream configured with automatic ping management reserves control-frame handling, so manual ping or pong can report `operation_not_permitted` while that management is active.

### Empty ping and pong operations {#stream-pong}

When automatic ping management is active, manual control writes can complete with `operation_not_permitted`.

#### `ping(token)` {#stream-pong-ping-empty}

{{signature:riwo.websocket.stream.ping.empty}}

Sends a ping frame without a payload and completes with the number of payload bytes written.

#### `pong(token)` {#stream-pong-pong-empty}

{{signature:riwo.websocket.stream.pong.empty}}

Sends a pong frame without a payload.

#### `pong(payload, token)` {#stream-pong-payload}

{{signature:riwo.websocket.stream.pong.payload}}

Sends the supplied bytes in a pong frame. Keep the buffer valid until the operation completes.

### `basic_stream::close()` {#stream-close}

The close sequence is bounded by `close_timeout` and returns information about the peer's close. Use `wait_closed()` to observe closing initiated elsewhere.

#### `close(token)` {#stream-close-default}

{{signature:riwo.websocket.stream.close.default}}

Starts a close handshake using a normal-closure frame with no reason text.

#### `close(frame, token)` {#stream-close-close}

{{signature:riwo.websocket.stream.close}}

Starts the close handshake with the supplied status and reason. The operation takes ownership of the frame value.

### `basic_stream::cancel()` {#stream-cancel}

#### `cancel()` {#stream-cancel-cancel}

{{signature:riwo.websocket.stream.cancel}}

Requests cancellation of active transport operations and returns `*this`. Use `close()` for the WebSocket close handshake.

#### `cancel(error)` {#stream-cancel-error}

{{signature:riwo.websocket.stream.cancel.error}}

Requests the same cancellation through the nonthrowing overload. The implementation clears the supplied `error_code` after requesting transport cancellation.

### `basic_stream::peer_close()` {#peer-close}

{{signature:riwo.websocket.stream.peer-close}}

Returns the close information received from the peer, when available. `close_info::clean` reports whether the close handshake completed cleanly.

### `wait_closed()` and `on_closed()` {#wait-closed}

#### `wait_closed(token)` {#wait-closed-wait-closed}

{{signature:riwo.websocket.stream.wait-closed}}

Waits for stream closure and returns `close_info` without initiating a close handshake.

#### `on_closed(callback)` {#wait-closed-on-closed}

{{signature:riwo.websocket.stream.on-closed}}

Stores a callback for the one-time closure notification. A registration after notification has been delivered is ignored.

### `closed_callback` {#closed-callback}

{{signature:riwo.websocket.closed-callback}}

The callback receives a const reference to `close_info`. Copy the value if it is needed after the callback returns.

### `shutdown()` {#shutdown}

#### `shutdown()` {#shutdown-shutdown}

{{signature:riwo.websocket.stream.shutdown}}

Closes the underlying connection immediately without a WebSocket close handshake. Failure throws `riwo::system_error`.

#### `shutdown(error)` {#shutdown-error}

{{signature:riwo.websocket.stream.shutdown.error}}

Performs the same immediate shutdown and reports any transport shutdown failure through `error_code`.

## Stream observations {#observations}

### `get_executor()` {#observations-get-executor}

{{signature:riwo.websocket.stream.get-executor}}

Returns the executor used by the stream's asynchronous operations.

### `is_open()` {#observations-is-open}

{{signature:riwo.websocket.stream.is-open}}

Returns `true` exactly when the stream state is `connection_state::open`.

### `is_closing()` {#observations-is-closing}

{{signature:riwo.websocket.stream.is-closing}}

Returns `true` exactly when the stream state is `connection_state::closing`.

### `stream_role()` {#observations-role}

{{signature:riwo.websocket.stream.role}}

Returns whether the local endpoint is acting as the WebSocket client or server.

### `negotiated_subprotocol()` {#observations-negotiated-subprotocol}

{{signature:riwo.websocket.stream.negotiated-subprotocol}}

Returns an owning copy of the negotiated subprotocol name. An empty string means no subprotocol was selected.

### `negotiated_extensions()` {#observations-negotiated-extensions}

{{signature:riwo.websocket.stream.negotiated-extensions}}

Returns an owning copy of the negotiated extensions and their parameters.

### `config()` {#observations-config}

{{signature:riwo.websocket.stream.config}}

Returns a copy of the stream configuration, including size limits, timers, and compression policy.

### `remote_endpoint()` {#observations-remote-endpoint}

{{signature:riwo.websocket.stream.remote-endpoint}}

Returns the peer's TCP endpoint by value. Without an attached connection, it returns a default-constructed endpoint.

### `local_endpoint()` {#observations-local-endpoint}

{{signature:riwo.websocket.stream.local-endpoint}}

Returns the local TCP endpoint by value. Without an attached connection, it returns a default-constructed endpoint.

## Limits {#limits}

`stream_config` controls frame and message limits, queued write limits, read and fragment buffer sizes, ping interval, close timeout, and compression. The defaults cap frames and messages at 16 MiB and queued writes at 64 MiB. Keep message-level APIs for ordinary data exchange; frame APIs expose protocol details and require the caller to preserve fragmentation state.

## Errors {#errors}

Stream operations report WebSocket protocol, size limit, queue limit, close state, transport, and cancellation errors through their completion token. The connection must remain alive until each asynchronous operation completes.

## Members, overloads, and values {#member-reference}

### `stream_config` {#members-stream-stream-config}

#### `riwo::websocket::stream_config::max_frame_size` {#stream-config-max-frame-size}

{{signature:riwo.websocket.stream-config.max-frame-size}}

Maximum payload size of one frame in bytes. A zero limit disables the size check.

#### `riwo::websocket::stream_config::max_message_size` {#stream-config-max-message-size}

{{signature:riwo.websocket.stream-config.max-message-size}}

Maximum complete message size in bytes, including decompressed data. Zero disables this message limit.

#### `riwo::websocket::stream_config::max_queued_write_bytes` {#stream-config-max-queued-write-bytes}

{{signature:riwo.websocket.stream-config.max-queued-write-bytes}}

Limits the total bytes charged to the asynchronous application write queue. A zero value leaves no queue capacity.

#### `riwo::websocket::stream_config::max_queued_write_operations` {#stream-config-max-queued-write-operations}

{{signature:riwo.websocket.stream-config.max-queued-write-operations}}

Limits the number of queued application write operations. A zero value leaves no queue capacity.

#### `riwo::websocket::stream_config::read_buffer_size` {#stream-config-read-buffer-size}

{{signature:riwo.websocket.stream-config.read-buffer-size}}

Size of the receive buffer allocation in bytes. Adoption rejects a zero size.

#### `riwo::websocket::stream_config::write_fragment_size` {#stream-config-write-fragment-size}

{{signature:riwo.websocket.stream-config.write-fragment-size}}

Target size in bytes for fragments generated by message writes. Zero sends the message as one frame. Frame and message limits still apply.

#### `riwo::websocket::stream_config::ping_interval` {#stream-config-ping-interval}

{{signature:riwo.websocket.stream-config.ping-interval}}

Interval for automatic pings and pong monitoring. Zero disables automatic ping and pong handling. Adoption rejects negative intervals.

#### `riwo::websocket::stream_config::pong_timeout_retries` {#stream-config-pong-timeout-retries}

{{signature:riwo.websocket.stream-config.pong-timeout-retries}}

Number of retries after a missing matching pong. At the default zero, a missing pong at the next timer tick fails the stream.

#### `riwo::websocket::stream_config::close_timeout` {#stream-config-close-timeout}

{{signature:riwo.websocket.stream-config.close-timeout}}

Time allowed for the close sequence. A nonpositive duration bypasses the wait for the peer close handshake.

#### `riwo::websocket::stream_config::compression` {#stream-config-compression}

{{signature:riwo.websocket.stream-config.compression}}

Controls automatic text and binary compression after permessage-deflate negotiation.

### `compression_config` {#members-stream-compression-config}

#### `riwo::websocket::compression_config::min_message_size` {#compression-config-min-message-size}

{{signature:riwo.websocket.compression-config.min-message-size}}

Minimum uncompressed message size eligible for automatic compression. A forced-compression write can bypass this threshold.

#### `riwo::websocket::compression_config::level` {#compression-config-level}

{{signature:riwo.websocket.compression-config.level}}

Zlib compression level from 0 to 9, or -1 to use its default. Adoption rejects values outside that range.

#### `riwo::websocket::compression_config::compress_text` {#compression-config-compress-text}

{{signature:riwo.websocket.compression-config.compress-text}}

Allows automatic compression for text messages when compression is negotiated and the threshold is met.

#### `riwo::websocket::compression_config::compress_binary` {#compression-config-compress-binary}

{{signature:riwo.websocket.compression-config.compress-binary}}

Allows automatic compression for binary messages when compression is negotiated and the threshold is met.

### `compression_mode` {#members-stream-compression-mode}

#### `riwo::websocket::compression_mode::automatic` {#compression-mode-automatic}

{{signature:riwo.websocket.compression-mode.automatic}}

Allows compression according to negotiation, message size, and per-type configuration.

#### `riwo::websocket::compression_mode::enabled` {#compression-mode-enabled}

{{signature:riwo.websocket.compression-mode.enabled}}

Requires compression for this message. Reports errc::unsupported_extension if permessage-deflate is unavailable on the stream.

#### `riwo::websocket::compression_mode::disabled` {#compression-mode-disabled}

{{signature:riwo.websocket.compression-mode.disabled}}

Writes this message without compression.

### `write_options` {#members-stream-write-options}

#### `riwo::websocket::write_options::compression` {#write-options-compression}

{{signature:riwo.websocket.write-options.compression}}

Selects compression behavior for one message write. Defaults to automatic.

### `message_type` {#members-stream-message-type}

#### `riwo::websocket::message_type::text` {#message-type-text}

{{signature:riwo.websocket.message-type.text}}

Marks a UTF-8 text message. The stream validates UTF-8 when reading or writing text frames.

#### `riwo::websocket::message_type::binary` {#message-type-binary}

{{signature:riwo.websocket.message-type.binary}}

Marks a message whose bytes are treated as binary data.

### `connection_state` {#members-stream-connection-state}

#### `riwo::websocket::connection_state::idle` {#connection-state-idle}

{{signature:riwo.websocket.connection-state.idle}}

The stream has yet to adopt a connection.

#### `riwo::websocket::connection_state::open` {#connection-state-open}

{{signature:riwo.websocket.connection-state.open}}

The connection has been adopted and accepts data operations.

#### `riwo::websocket::connection_state::closing` {#connection-state-closing}

{{signature:riwo.websocket.connection-state.closing}}

The close sequence has started.

#### `riwo::websocket::connection_state::closed` {#connection-state-closed}

{{signature:riwo.websocket.connection-state.closed}}

The transport is closed.

#### `riwo::websocket::connection_state::failed` {#connection-state-failed}

{{signature:riwo.websocket.connection-state.failed}}

The stream recorded a terminal transport or protocol failure.

### `close_info` {#members-stream-close-info}

#### `riwo::websocket::close_info::code` {#close-info-code}

{{signature:riwo.websocket.close-info.code}}

Peer-provided close status, if a status was present in the close frame.

#### `riwo::websocket::close_info::reason` {#close-info-reason}

{{signature:riwo.websocket.close-info.reason}}

Owns the reason bytes supplied by the peer, if any.

#### `riwo::websocket::close_info::clean` {#close-info-clean}

{{signature:riwo.websocket.close-info.clean}}

Indicates whether the close sequence completed cleanly.

### `basic_message` {#members-stream-basic-message}

#### `riwo::websocket::basic_message::type` {#message-body-type}

{{signature:riwo.websocket.message.type}}

Text or binary classification of the complete message. Defaults to binary.

#### `riwo::websocket::basic_message::body` {#message-body}

{{signature:riwo.websocket.message.body}}

Stores the complete message in the caller-selected Buffer type.

### `basic_data_frame` {#members-stream-basic-data-frame}

#### `riwo::websocket::basic_data_frame::type` {#data-frame-type}

{{signature:riwo.websocket.data-frame.type}}

Text or binary classification of the message containing the frame.

#### `riwo::websocket::basic_data_frame::body` {#data-frame-body}

{{signature:riwo.websocket.data-frame.body}}

Stores this frame's payload in the caller-selected Buffer type.

#### `riwo::websocket::basic_data_frame::continuation` {#data-frame-continuation}

{{signature:riwo.websocket.data-frame.continuation}}

True when the frame continues a fragmented message.

#### `riwo::websocket::basic_data_frame::fin` {#data-frame-fin}

{{signature:riwo.websocket.data-frame.fin}}

True for the final fragment or a complete single-frame message.

### `message_chunk` {#members-stream-message-chunk}

#### `riwo::websocket::message_chunk::type` {#message-chunk-type}

{{signature:riwo.websocket.message-chunk.type}}

Text or binary classification of the message containing the chunk.

#### `riwo::websocket::message_chunk::body` {#message-chunk-body}

{{signature:riwo.websocket.message-chunk.body}}

Borrows the chunk bytes. Consume or copy them within the callback before retaining any data.

#### `riwo::websocket::message_chunk::offset` {#message-chunk-offset}

{{signature:riwo.websocket.message-chunk.offset}}

Byte position of the chunk in the message, starting at zero.

#### `riwo::websocket::message_chunk::first` {#message-chunk-first}

{{signature:riwo.websocket.message-chunk.first}}

True for the first delivered chunk of a message.

#### `riwo::websocket::message_chunk::last` {#message-chunk-last}

{{signature:riwo.websocket.message-chunk.last}}

True for the last delivered chunk of a message.

### `message_info` {#members-stream-message-info}

#### `riwo::websocket::message_info::type` {#message-info-type}

{{signature:riwo.websocket.message-info.type}}

Text or binary classification of the consumed message.

#### `riwo::websocket::message_info::size` {#message-info-size}

{{signature:riwo.websocket.message-info.size}}

Total number of message bytes delivered by consume().

### `adopt_options` {#members-stream-adopt-options}

#### `riwo::websocket::adopt_options::stream_role` {#adopt-options-stream-role}

{{signature:riwo.websocket.adopt-options.stream-role}}

Local client or server role. Controls the masking rules.

#### `riwo::websocket::adopt_options::pending_data` {#adopt-options-pending-data}

{{signature:riwo.websocket.adopt-options.pending-data}}

Owns bytes already read from the transport beyond the handshake. The stream consumes them before reading more from the channel.

#### `riwo::websocket::adopt_options::negotiated_subprotocol` {#adopt-options-negotiated-subprotocol}

{{signature:riwo.websocket.adopt-options.negotiated-subprotocol}}

Owns the subprotocol name selected for the connection, if one was selected.

#### `riwo::websocket::adopt_options::negotiated_extensions` {#adopt-options-negotiated-extensions}

{{signature:riwo.websocket.adopt-options.negotiated-extensions}}

Owns the negotiated extensions. Adoption validates that the stream supports the selected extensions.

### `basic_stream` {#members-stream-basic-stream}

#### `riwo::websocket::basic_stream::executor_type` {#stream-executor-type}

{{signature:riwo.websocket.stream.executor-type}}

Executor template argument for the stream.

#### `riwo::websocket::basic_stream::executor_t` {#stream-executor-t}

{{signature:riwo.websocket.stream.executor-t}}

Alias for executor_type.

#### `riwo::websocket::basic_stream::config_t` {#stream-config-t}

{{signature:riwo.websocket.stream.config-t}}

Alias for stream_config.

#### `riwo::websocket::basic_stream::close_frame_t` {#stream-close-frame-t}

{{signature:riwo.websocket.stream.close-frame-t}}

Close frame value used to initiate closing.

#### `riwo::websocket::basic_stream::close_info_t` {#stream-close-info-t}

{{signature:riwo.websocket.stream.close-info-t}}

Close information retained after termination.

#### `riwo::websocket::basic_stream::ctrl_payload_t` {#stream-ctrl-payload-t}

{{signature:riwo.websocket.stream.ctrl-payload-t}}

Owning byte payload for ping and pong.

#### `riwo::websocket::basic_stream::closed_callback_t` {#stream-closed-callback-t}

{{signature:riwo.websocket.stream.closed-callback-t}}

Callback type for receiving close information.

#### `riwo::websocket::basic_stream::message_chunk_t` {#stream-message-chunk-t}

{{signature:riwo.websocket.stream.message-chunk-t}}

Borrowed chunk of an incoming message.

#### `riwo::websocket::basic_stream::message_info_t` {#stream-message-info-t}

{{signature:riwo.websocket.stream.message-info-t}}

Metadata of a consumed incoming message.

#### `riwo::websocket::basic_stream::adopt_options_t` {#stream-adopt-options-t}

{{signature:riwo.websocket.stream.adopt-options-t}}

Options for adopting a connection after a handshake.

#### `riwo::websocket::basic_stream::connection_t` {#stream-connection-t}

{{signature:riwo.websocket.stream.connection-t}}

Underlying HTTP duplex channel, specialized with the stream executor.

#### `riwo::websocket::basic_stream::connection_ptr` {#stream-connection-ptr}

{{signature:riwo.websocket.stream.connection-ptr}}

Shared ownership of a connection_t suitable for adopt().

#### `riwo::websocket::basic_stream::recv_buf` {#stream-recv-buf}

{{signature:riwo.websocket.stream.recv-buf}}

Rebinds basic_message to a caller-selected buffer type.

#### `riwo::websocket::basic_stream::body_type` {#stream-body-type}

{{signature:riwo.websocket.stream.body-type}}

Alias for message_type.

#### `riwo::websocket::basic_stream::task_token_v` {#stream-task-token-v}

{{signature:riwo.websocket.stream.task-token-v}}

Tests completion tokens for tasks requiring a delivered result or error. Detached completion is excluded.

#### `riwo::websocket::basic_stream::completion_token_v` {#stream-completion-token-v}

{{signature:riwo.websocket.stream.completion-token-v}}

Tests completion tokens, including supported timeout wrappers, for operations that allow detached completion.

#### `riwo::websocket::basic_stream::control_callback_v` {#stream-control-callback-v}

{{signature:riwo.websocket.stream.control-callback-v}}

Checks whether a callback can be called with a mutable ctrl_payload reference.

#### `riwo::websocket::basic_stream::~basic_stream` {#stream-destroy-basic-stream}

{{signature:riwo.websocket.stream.destroy-basic-stream}}

Releases the stream and disposes of its transport. Use close() explicitly when the application needs to observe a completed closing handshake.

#### `riwo::websocket::basic_stream::basic_stream` {#stream-constructor-default}

{{signature:riwo.websocket.stream.constructor-default}}

Constructs an idle stream with the current Riwo executor and default configuration.

#### `riwo::websocket::basic_stream::basic_stream` {#stream-constructor-config}

{{signature:riwo.websocket.stream.constructor-config}}

Constructs an idle stream with the current Riwo executor and the supplied limits and settings.

#### `riwo::websocket::basic_stream::basic_stream` {#stream-constructor-executor}

{{signature:riwo.websocket.stream.constructor-executor}}

Constructs an idle stream using the supplied compatible executor and optional configuration.

#### `riwo::websocket::basic_stream::basic_stream` {#stream-move-constructor}

{{signature:riwo.websocket.stream.move-constructor}}

Transfers ownership of stream state to the destination.

#### `riwo::websocket::basic_stream::operator =` {#stream-move-assignment}

{{signature:riwo.websocket.stream.move-assignment}}

Transfers stream state to the destination and returns *this. Complete or close existing work before replacing an active stream.

### Concept constraints {#members-stream-concepts}

#### `riwo::websocket::concepts::buffer` {#stream-buffer-concept}

{{signature:riwo.websocket.stream.buffer-concept}}

Constrains the buffer types accepted by typed WebSocket message and frame operations. It accepts [Core]({{page:module.core}}) buffer types with array buffers excluded.

## Related pages {#related}

- {{page:api.websocket.client}}
- {{page:api.websocket.server}}
- {{page:websocket.example.echo}}
