Use HTTP/2 diagnostics to inspect negotiated settings, output backlog and shutdown progress.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/v2/extension.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

The standalone extension header declares value and view types. Access to a live HTTP/2 engine that produces them requires an HTTP/2-enabled build. Compare local and peer SETTINGS to tell which side supplied each limit.

## Public API <a name="declarations"></a>

### `riwo::http::v2::settings_snapshot` <a name="v2-settings-snapshot"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot -->

Value snapshot of one side's SETTINGS parameters.

### `riwo::http::v2::settings_snapshot::header_table_size` <a name="v2-settings-snapshot-header-table-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-header-table-size -->

Current header compression table size setting.

### `riwo::http::v2::settings_snapshot::enable_push` <a name="v2-settings-snapshot-enable-push"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-enable-push -->

The numeric push setting from SETTINGS.

### `riwo::http::v2::settings_snapshot::max_concurrent_streams` <a name="v2-settings-snapshot-max-concurrent-streams"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-concurrent-streams -->

Maximum concurrent streams setting.

### `riwo::http::v2::settings_snapshot::initial_window_size` <a name="v2-settings-snapshot-initial-window-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-initial-window-size -->

Initial stream-level flow-control window size.

### `riwo::http::v2::settings_snapshot::max_frame_size` <a name="v2-settings-snapshot-max-frame-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-frame-size -->

Maximum permitted frame payload size.

### `riwo::http::v2::settings_snapshot::max_header_list_size` <a name="v2-settings-snapshot-max-header-list-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-header-list-size -->

Maximum permitted header list size setting.

### `riwo::http::v2::settings_snapshot::enable_connect_protocol` <a name="v2-settings-snapshot-enable-connect-protocol"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-enable-connect-protocol -->

Whether the peer or local side has enabled the CONNECT protocol setting.

### `riwo::http::v2::connection_diagnostics` <a name="v2-connection-diagnostics"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics -->

Value containing both settings snapshots and output/shutdown progress.

### `riwo::http::v2::connection_diagnostics::local_settings` <a name="v2-connection-diagnostics-local-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-local-settings -->

Local settings reported by the engine.

### `riwo::http::v2::connection_diagnostics::peer_settings` <a name="v2-connection-diagnostics-peer-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-peer-settings -->

Peer settings reported by the engine.

### `riwo::http::v2::connection_diagnostics::pending_output` <a name="v2-connection-diagnostics-pending-output"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-pending-output -->

Byte count pending output in the engine's tracked buffers.

### `riwo::http::v2::connection_diagnostics::draining` <a name="v2-connection-diagnostics-draining"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-draining -->

Whether the connection is draining rather than opening new streams.

### `riwo::http::v2::stream_extension` <a name="v2-stream-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension -->

Value carrying the native HTTP/2 stream ID.

### `riwo::http::v2::stream_extension::stream_extension` <a name="v2-stream-extension-stream-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-extension -->

Constructs an unbound extension with stream ID -1.

### `riwo::http::v2::stream_extension::stream_extension` <a name="v2-stream-extension-stream-extension-2"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-extension-2 -->

Constructs a stream extension with the supplied ID.

### `riwo::http::v2::stream_extension::stream_id` <a name="v2-stream-extension-stream-id"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-id -->

Returns the stored stream ID.

### `riwo::http::v2::connection_extension` <a name="v2-connection-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension -->

Value wrapper for connection diagnostics.

### `riwo::http::v2::connection_extension::connection_extension` <a name="v2-connection-extension-connection-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-connection-extension -->

Constructs a wrapper containing default diagnostics.

### `riwo::http::v2::connection_extension::connection_extension` <a name="v2-connection-extension-connection-extension-2"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-connection-extension-2 -->

Constructs a wrapper that copies a diagnostics snapshot.

### `riwo::http::v2::connection_extension::local_settings` <a name="v2-connection-extension-local-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-local-settings -->

Returns the stored local settings snapshot by value.

### `riwo::http::v2::connection_extension::peer_settings` <a name="v2-connection-extension-peer-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-peer-settings -->

Returns the stored peer settings snapshot by value.

### `riwo::http::v2::connection_extension::pending_output` <a name="v2-connection-extension-pending-output"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-pending-output -->

Returns the stored count of bytes pending output.

### `riwo::http::v2::connection_extension::draining` <a name="v2-connection-extension-draining"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-draining -->

Returns the stored connection-draining flag.

### `riwo::http::v2::connection_extension::diagnostics` <a name="v2-connection-extension-diagnostics"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-diagnostics -->

Returns the stored diagnostics record by value.

## Errors <a name="errors"></a>

The stored diagnostic records are values. An unbound stream_extension uses a stream ID of -1. A live engine's extension lookup can return nullptr.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
