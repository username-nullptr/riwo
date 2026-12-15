HTTP/2 诊断可检查已交换的设置、待发送积压和关闭进度。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/http/protocol/v2/extension.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 {#behavior}

可直接包含扩展头以获取其中的值和视图类型。访问生成这些数据的 HTTP/2 引擎需要启用 HTTP/2 的构建。比较本端和对端 SETTINGS 可区分各限制的来源。

## 公开 API {#declarations}

### `riwo::http::v2::settings_snapshot` {#v2-settings-snapshot}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot}}

一方 SETTINGS 参数的值快照。

### `riwo::http::v2::settings_snapshot::header_table_size` {#v2-settings-snapshot-header-table-size}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-header-table-size}}

当前头部压缩表大小设置。

### `riwo::http::v2::settings_snapshot::enable_push` {#v2-settings-snapshot-enable-push}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-enable-push}}

SETTINGS 中的推送开关数值。

### `riwo::http::v2::settings_snapshot::max_concurrent_streams` {#v2-settings-snapshot-max-concurrent-streams}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-concurrent-streams}}

最大并发流数设置。

### `riwo::http::v2::settings_snapshot::initial_window_size` {#v2-settings-snapshot-initial-window-size}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-initial-window-size}}

流级流控窗口的初始大小。

### `riwo::http::v2::settings_snapshot::max_frame_size` {#v2-settings-snapshot-max-frame-size}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-frame-size}}

允许的帧载荷大小上限。

### `riwo::http::v2::settings_snapshot::max_header_list_size` {#v2-settings-snapshot-max-header-list-size}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-header-list-size}}

允许的头字段列表大小上限设置。

### `riwo::http::v2::settings_snapshot::enable_connect_protocol` {#v2-settings-snapshot-enable-connect-protocol}

{{signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-enable-connect-protocol}}

对端或本端是否在设置中启用了 CONNECT 协议。

### `riwo::http::v2::connection_diagnostics` {#v2-connection-diagnostics}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics}}

保存两端设置快照与输出及关闭进度的值对象。

### `riwo::http::v2::connection_diagnostics::local_settings` {#v2-connection-diagnostics-local-settings}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-local-settings}}

引擎报告的本端设置。

### `riwo::http::v2::connection_diagnostics::peer_settings` {#v2-connection-diagnostics-peer-settings}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-peer-settings}}

引擎报告的对端设置。

### `riwo::http::v2::connection_diagnostics::pending_output` {#v2-connection-diagnostics-pending-output}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-pending-output}}

引擎已跟踪缓冲区中待发送的字节数。

### `riwo::http::v2::connection_diagnostics::draining` {#v2-connection-diagnostics-draining}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-draining}}

连接是否处于排空阶段，而非继续打开新流。

### `riwo::http::v2::stream_extension` {#v2-stream-extension}

{{signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension}}

保存原生 HTTP/2 流 ID 的值类型。

### `riwo::http::v2::stream_extension::stream_extension` {#v2-stream-extension-stream-extension}

{{signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-extension}}

构造未关联扩展，其流 ID 为 -1。

### `riwo::http::v2::stream_extension::stream_extension` {#v2-stream-extension-stream-extension-2}

{{signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-extension-2}}

用所给 ID 构造流扩展。

### `riwo::http::v2::stream_extension::stream_id` {#v2-stream-extension-stream-id}

{{signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-id}}

返回已保存的流 ID。

### `riwo::http::v2::connection_extension` {#v2-connection-extension}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension}}

连接诊断的值包装器。

### `riwo::http::v2::connection_extension::connection_extension` {#v2-connection-extension-connection-extension}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-connection-extension}}

构造包含默认诊断值的包装器。

### `riwo::http::v2::connection_extension::connection_extension` {#v2-connection-extension-connection-extension-2}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-connection-extension-2}}

构造复制指定诊断快照的包装器。

### `riwo::http::v2::connection_extension::local_settings` {#v2-connection-extension-local-settings}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-local-settings}}

按值返回已保存的本端设置快照。

### `riwo::http::v2::connection_extension::peer_settings` {#v2-connection-extension-peer-settings}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-peer-settings}}

按值返回已保存的对端设置快照。

### `riwo::http::v2::connection_extension::pending_output` {#v2-connection-extension-pending-output}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-pending-output}}

返回已保存的待发送字节数。

### `riwo::http::v2::connection_extension::draining` {#v2-connection-extension-draining}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-draining}}

返回已保存的连接排空标志。

### `riwo::http::v2::connection_extension::diagnostics` {#v2-connection-extension-diagnostics}

{{signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-diagnostics}}

按值返回已保存的诊断记录。

## 错误 {#errors}

存储的诊断记录是值。未关联的 stream_extension 的流 ID 为 -1。向运行中的引擎查询扩展时可能返回 nullptr。

## 参见 {#related}

{{page:api.http.protocol}}
