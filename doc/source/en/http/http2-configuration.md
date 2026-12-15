v2_config controls HTTP/2 flow-control, header and buffer limits used by higher-level HTTP components.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/v2/config.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

The type is declared when RIWO_HTTP_HTTP2_SUPPORT is enabled. Sending or receiving DATA consumes stream and connection flow-control windows; the buffer limits control locally queued bytes rather than a peer's wire window.

## Public API <a name="declarations"></a>

### `riwo::http::v2_config` <a name="v2-config"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config -->

Settings for HTTP/2 sessions exposed by higher-level HTTP components.

### `riwo::http::v2_config::initial_stream_window` <a name="v2-config-initial-stream-window"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-initial-stream-window -->

Initial stream-level flow-control window in bytes, default 65,535.

### `riwo::http::v2_config::initial_connection_window` <a name="v2-config-initial-connection-window"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-initial-connection-window -->

Initial connection-level flow-control window in bytes, default 1 MiB.

### `riwo::http::v2_config::max_concurrent_streams` <a name="v2-config-max-concurrent-streams"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-max-concurrent-streams -->

Maximum concurrent streams, default 100.

### `riwo::http::v2_config::max_frame_size` <a name="v2-config-max-frame-size"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-max-frame-size -->

Maximum HTTP/2 frame payload size, default 16 KiB.

### `riwo::http::v2_config::max_header_list_size` <a name="v2-config-max-header-list-size"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-max-header-list-size -->

Header list size limit, default 64 KiB.

### `riwo::http::v2_config::max_dynamic_table_size` <a name="v2-config-max-dynamic-table-size"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-max-dynamic-table-size -->

HPACK dynamic table budget, default 4 KiB.

### `riwo::http::v2_config::inbound_stream_buffer` <a name="v2-config-inbound-stream-buffer"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-inbound-stream-buffer -->

Maximum retained inbound bytes per stream, default 256 KiB.

### `riwo::http::v2_config::outbound_stream_buffer` <a name="v2-config-outbound-stream-buffer"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-outbound-stream-buffer -->

Maximum queued outbound bytes per stream, default 256 KiB.

### `riwo::http::v2_config::inbound_connection_buffer` <a name="v2-config-inbound-connection-buffer"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-inbound-connection-buffer -->

Maximum retained inbound bytes per connection, default 8 MiB.

### `riwo::http::v2_config::outbound_connection_buffer` <a name="v2-config-outbound-connection-buffer"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-outbound-connection-buffer -->

Maximum queued outbound bytes per connection, default 8 MiB.

### `riwo::http::v2_config::enable_extended_connect` <a name="v2-config-enable-extended-connect"></a>

<!-- signature:riwo.http.protocol.http2-configuration.v2-config-enable-extended-connect -->

Allows Extended CONNECT support to be enabled; false by default.

## Errors <a name="errors"></a>

A failed HTTP/2 configuration or a budget violation is reported by the connection or session that uses these values.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
