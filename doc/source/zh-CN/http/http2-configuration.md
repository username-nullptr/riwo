v2_config 控制上层 HTTP 组件的 HTTP/2 流量控制、头部和缓冲区限制。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/http/protocol/v2/config.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 {#behavior}

启用 RIWO_HTTP_HTTP2_SUPPORT 后声明此类型。发送或接收 DATA 会消费各流和整条连接的流控窗口；缓冲区限制控制本地排队字节，与对端的线路窗口分开。

## 公开 API {#declarations}

### `riwo::http::v2_config` {#v2-config}

{{signature:riwo.http.protocol.http2-configuration.v2-config}}

上层 HTTP 组件提供的 HTTP/2 会话配置。

### `riwo::http::v2_config::initial_stream_window` {#v2-config-initial-stream-window}

{{signature:riwo.http.protocol.http2-configuration.v2-config-initial-stream-window}}

每条流的初始流控窗口，单位为字节，默认 65,535。

### `riwo::http::v2_config::initial_connection_window` {#v2-config-initial-connection-window}

{{signature:riwo.http.protocol.http2-configuration.v2-config-initial-connection-window}}

连接级初始流控窗口，单位为字节，默认 1 MiB。

### `riwo::http::v2_config::max_concurrent_streams` {#v2-config-max-concurrent-streams}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-concurrent-streams}}

最大并发流数量，默认 100。

### `riwo::http::v2_config::max_frame_size` {#v2-config-max-frame-size}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-frame-size}}

HTTP/2 帧载荷大小上限，默认 16 KiB。

### `riwo::http::v2_config::max_header_list_size` {#v2-config-max-header-list-size}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-header-list-size}}

头字段列表大小上限，默认 64 KiB。

### `riwo::http::v2_config::max_dynamic_table_size` {#v2-config-max-dynamic-table-size}

{{signature:riwo.http.protocol.http2-configuration.v2-config-max-dynamic-table-size}}

HPACK 动态表预算，默认 4 KiB。

### `riwo::http::v2_config::inbound_stream_buffer` {#v2-config-inbound-stream-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-inbound-stream-buffer}}

每条流最多保留的入站字节数，默认 256 KiB。

### `riwo::http::v2_config::outbound_stream_buffer` {#v2-config-outbound-stream-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-outbound-stream-buffer}}

每条流最多排队的出站字节数，默认 256 KiB。

### `riwo::http::v2_config::inbound_connection_buffer` {#v2-config-inbound-connection-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-inbound-connection-buffer}}

每条连接最多保留的入站字节数，默认 8 MiB。

### `riwo::http::v2_config::outbound_connection_buffer` {#v2-config-outbound-connection-buffer}

{{signature:riwo.http.protocol.http2-configuration.v2-config-outbound-connection-buffer}}

每条连接最多排队的出站字节数，默认 8 MiB。

### `riwo::http::v2_config::enable_extended_connect` {#v2-config-enable-extended-connect}

{{signature:riwo.http.protocol.http2-configuration.v2-config-enable-extended-connect}}

允许启用扩展 CONNECT 支持，默认 false。

## 错误 {#errors}

HTTP/2 配置失败或超出预算时，由使用这些值的连接或会话报告错误。

## 参见 {#related}

{{page:api.http.protocol}}
