v2_config controls HTTP/2 flow-control, header and buffer limits used by higher-level HTTP components.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/v2/config.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

The type is declared when RIWO_HTTP_HTTP2_SUPPORT is enabled. Sending or receiving DATA consumes stream and connection flow-control windows; the buffer limits control locally queued bytes rather than a peer's wire window.

## Public API {#declarations}

### `riwo::http::v2_config` {#v2-config}

{{signature:riwo.http.protocol.http2-configuration.v2-config}}

Settings for HTTP/2 sessions exposed by higher-level HTTP components.

### `riwo::http::v2_config::initial_stream_window` {#v2-config-initial-stream-window}

{{signature:riwo.http.protocol.http2-configuration.v2-config-initial-stream-window}}

Initial stream-level flow-control window in bytes, default 65,535.

### `riwo::http::v2_config::initial_connection_window` {#v2-config-initial-connection-window}

{{signature:riwo.http.protocol.http2-configuration.v2-config-initial-connection-window}}

Initial connection-level flow-control window in bytes, default 1 MiB.

### `riwo::http::v2_config::max_concurrent_streams` {#v2-config-max-concurrent-streams}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-concurrent-streams}}

Maximum concurrent streams, default 100.

### `riwo::http::v2_config::max_frame_size` {#v2-config-max-frame-size}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-frame-size}}

Maximum HTTP/2 frame payload size, default 16 KiB.

### `riwo::http::v2_config::max_header_list_size` {#v2-config-max-header-list-size}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-header-list-size}}

Header list size limit, default 64 KiB.

### `riwo::http::v2_config::max_dynamic_table_size` {#v2-config-max-dynamic-table-size}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-dynamic-table-size}}

HPACK dynamic table budget, default 4 KiB.

### `riwo::http::v2_config::inbound_stream_buffer` {#v2-config-inbound-stream-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-inbound-stream-buffer}}

Maximum retained inbound bytes per stream, default 256 KiB.

### `riwo::http::v2_config::outbound_stream_buffer` {#v2-config-outbound-stream-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-outbound-stream-buffer}}

Maximum queued outbound bytes per stream, default 256 KiB.

### `riwo::http::v2_config::inbound_connection_buffer` {#v2-config-inbound-connection-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-inbound-connection-buffer}}

Maximum retained inbound bytes per connection, default 8 MiB.

### `riwo::http::v2_config::outbound_connection_buffer` {#v2-config-outbound-connection-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-outbound-connection-buffer}}

Maximum queued outbound bytes per connection, default 8 MiB.

### `riwo::http::v2_config::enable_extended_connect` {#v2-config-enable-extended-connect}

{{signature:riwo.http.protocol.http2-configuration.v2-config-enable-extended-connect}}

Allows Extended CONNECT support to be enabled; false by default.

## Errors {#errors}

A failed HTTP/2 configuration or a budget violation is reported by the connection or session that uses these values.

## See also {#related}

{{page:api.http.protocol}}
