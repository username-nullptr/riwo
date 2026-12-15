The HTTP/2 connection engine maps application stream tokens to wire stream IDs and handles multiplexed events.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/v2/engine.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

This engine is declared only when RIWO_HTTP_HTTP2_SUPPORT is enabled. Submit actions using application tokens. Use the mapping methods only when correlating application state with wire diagnostics. Drain pending output into transport buffers with produce().

## Public API <a name="declarations"></a>

### `riwo::http::v2::connection_config` <a name="v2-connection-config"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config -->

Low-level settings for one HTTP/2 protocol engine.

### `riwo::http::v2::connection_config::role` <a name="v2-connection-config-role"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-role -->

Selects client or server protocol state, default client.

### `riwo::http::v2::connection_config::limits` <a name="v2-connection-config-limits"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-limits -->

Message parsing and header-list limits.

### `riwo::http::v2::connection_config::initial_stream_window` <a name="v2-connection-config-initial-stream-window"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-initial-stream-window -->

Initial per-stream flow-control window, default 65,535 bytes.

### `riwo::http::v2::connection_config::initial_connection_window` <a name="v2-connection-config-initial-connection-window"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-initial-connection-window -->

Initial per-connection flow-control window, default 1 MiB.

### `riwo::http::v2::connection_config::max_concurrent_streams` <a name="v2-connection-config-max-concurrent-streams"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-concurrent-streams -->

Concurrent stream setting, default 100.

### `riwo::http::v2::connection_config::max_frame_size` <a name="v2-connection-config-max-frame-size"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-frame-size -->

Maximum frame payload setting, default 16 KiB.

### `riwo::http::v2::connection_config::max_dynamic_table_size` <a name="v2-connection-config-max-dynamic-table-size"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-dynamic-table-size -->

HPACK dynamic table budget, default 4 KiB.

### `riwo::http::v2::connection_config::max_pending_output` <a name="v2-connection-config-max-pending-output"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-pending-output -->

Maximum bytes allowed in pending output, default 8 MiB.

### `riwo::http::v2::connection_config::enable_extended_connect` <a name="v2-connection-config-enable-extended-connect"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-enable-extended-connect -->

Whether the connection can enable Extended CONNECT, false by default.

### `riwo::http::v2::connection_engine` <a name="v2-connection-engine"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine -->

Owns one connection's HTTP/2 session and stream state.

### `riwo::http::v2::connection_engine::connection_engine` <a name="v2-connection-engine-connection-engine"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-connection-engine -->

Constructs the HTTP/2 state machine for the supplied role and limits.

### `riwo::http::v2::connection_engine::~connection_engine` <a name="v2-connection-engine-destroy-connection-engine"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-destroy-connection-engine -->

Releases the engine's session and stream state.

### `riwo::http::v2::connection_engine::connection_engine` <a name="v2-connection-engine-connection-engine-2"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-connection-engine-2 -->

Transfers ownership of the engine's protocol state.

### `riwo::http::v2::connection_engine::operator =` <a name="v2-connection-engine-assign"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-assign -->

Replaces the current engine state by moving from the supplied engine.

### `riwo::http::v2::connection_engine::ingest` <a name="v2-connection-engine-ingest"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-ingest -->

Accepts input bytes and delivers protocol events. Returns the byte count accepted and whether the callback paused event delivery.

### `riwo::http::v2::connection_engine::finish_input` <a name="v2-connection-engine-finish-input"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-finish-input -->

Reports EOF to the engine and delivers applicable completion or closure events.

### `riwo::http::v2::connection_engine::submit` <a name="v2-connection-engine-submit"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-submit -->

Submits a protocol action, such as opening a request or sending data for an existing stream token.

### `riwo::http::v2::connection_engine::produce` <a name="v2-connection-engine-produce"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-produce -->

Copies pending HTTP/2 wire output into the supplied buffer and reports how much was written.

### `riwo::http::v2::connection_engine::wire_stream_id` <a name="v2-connection-engine-wire-stream-id"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-wire-stream-id -->

Maps an active application stream token to its HTTP/2 stream ID, if present.

### `riwo::http::v2::connection_engine::stream_from_wire_id` <a name="v2-connection-engine-stream-from-wire-id"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-stream-from-wire-id -->

Looks up the application token associated with an HTTP/2 stream ID.

### `riwo::http::v2::connection_engine::diagnostics` <a name="v2-connection-engine-diagnostics"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-diagnostics -->

Returns a copy of settings and connection progress for diagnostics.

### `riwo::http::v2::connection_engine::selected_protocol` <a name="v2-connection-engine-selected-protocol"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-selected-protocol -->

Identifies the engine's wire protocol as HTTP/2.

### `riwo::http::v2::connection_engine::wants_write` <a name="v2-connection-engine-wants-write"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-wants-write -->

Whether buffered or newly available HTTP/2 output needs to be sent.

### `riwo::http::v2::connection_engine::extension` <a name="v2-connection-engine-extension"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-extension -->

Use `extension<connection_extension>()` to refresh and borrow the engine's diagnostic snapshot. Requests for other extension types return `nullptr`. Copy values needed beyond the engine's lifetime.

## Errors <a name="errors"></a>

The engine returns expected errors for invalid protocol actions, stream-state conflicts, malformed input and exhausted budgets. A wire mapping lookup yields an empty optional when the association is absent.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)

The [protocol engine walkthrough](protocol-example.md) pumps bytes between a client and a server, checking consumed and produced counts.
