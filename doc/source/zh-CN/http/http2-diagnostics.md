HTTP/2 诊断可检查已交换的设置、待发送积压和关闭进度。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/v2/extension.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

可直接包含扩展头以获取其中的值和视图类型。访问生成这些数据的 HTTP/2 引擎需要启用 HTTP/2 的构建。比较本端和对端 SETTINGS 可区分各限制的来源。

## 公开 API <a name="declarations"></a>

### `riwo::http::v2::settings_snapshot` <a name="v2-settings-snapshot"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot -->

一方 SETTINGS 参数的值快照。

### `riwo::http::v2::settings_snapshot::header_table_size` <a name="v2-settings-snapshot-header-table-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-header-table-size -->

当前头部压缩表大小设置。

### `riwo::http::v2::settings_snapshot::enable_push` <a name="v2-settings-snapshot-enable-push"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-enable-push -->

SETTINGS 中的推送开关数值。

### `riwo::http::v2::settings_snapshot::max_concurrent_streams` <a name="v2-settings-snapshot-max-concurrent-streams"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-concurrent-streams -->

最大并发流数设置。

### `riwo::http::v2::settings_snapshot::initial_window_size` <a name="v2-settings-snapshot-initial-window-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-initial-window-size -->

流级流控窗口的初始大小。

### `riwo::http::v2::settings_snapshot::max_frame_size` <a name="v2-settings-snapshot-max-frame-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-frame-size -->

允许的帧载荷大小上限。

### `riwo::http::v2::settings_snapshot::max_header_list_size` <a name="v2-settings-snapshot-max-header-list-size"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-max-header-list-size -->

允许的头字段列表大小上限设置。

### `riwo::http::v2::settings_snapshot::enable_connect_protocol` <a name="v2-settings-snapshot-enable-connect-protocol"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-settings-snapshot-enable-connect-protocol -->

对端或本端是否在设置中启用了 CONNECT 协议。

### `riwo::http::v2::connection_diagnostics` <a name="v2-connection-diagnostics"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics -->

保存两端设置快照与输出及关闭进度的值对象。

### `riwo::http::v2::connection_diagnostics::local_settings` <a name="v2-connection-diagnostics-local-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-local-settings -->

引擎报告的本端设置。

### `riwo::http::v2::connection_diagnostics::peer_settings` <a name="v2-connection-diagnostics-peer-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-peer-settings -->

引擎报告的对端设置。

### `riwo::http::v2::connection_diagnostics::pending_output` <a name="v2-connection-diagnostics-pending-output"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-pending-output -->

引擎已跟踪缓冲区中待发送的字节数。

### `riwo::http::v2::connection_diagnostics::draining` <a name="v2-connection-diagnostics-draining"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-diagnostics-draining -->

连接是否处于排空阶段，而非继续打开新流。

### `riwo::http::v2::stream_extension` <a name="v2-stream-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension -->

保存原生 HTTP/2 流 ID 的值类型。

### `riwo::http::v2::stream_extension::stream_extension` <a name="v2-stream-extension-stream-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-extension -->

构造未关联扩展，其流 ID 为 -1。

### `riwo::http::v2::stream_extension::stream_extension` <a name="v2-stream-extension-stream-extension-2"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-extension-2 -->

用所给 ID 构造流扩展。

### `riwo::http::v2::stream_extension::stream_id` <a name="v2-stream-extension-stream-id"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-stream-extension-stream-id -->

返回已保存的流 ID。

### `riwo::http::v2::connection_extension` <a name="v2-connection-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension -->

连接诊断的值包装器。

### `riwo::http::v2::connection_extension::connection_extension` <a name="v2-connection-extension-connection-extension"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-connection-extension -->

构造包含默认诊断值的包装器。

### `riwo::http::v2::connection_extension::connection_extension` <a name="v2-connection-extension-connection-extension-2"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-connection-extension-2 -->

构造复制指定诊断快照的包装器。

### `riwo::http::v2::connection_extension::local_settings` <a name="v2-connection-extension-local-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-local-settings -->

按值返回已保存的本端设置快照。

### `riwo::http::v2::connection_extension::peer_settings` <a name="v2-connection-extension-peer-settings"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-peer-settings -->

按值返回已保存的对端设置快照。

### `riwo::http::v2::connection_extension::pending_output` <a name="v2-connection-extension-pending-output"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-pending-output -->

返回已保存的待发送字节数。

### `riwo::http::v2::connection_extension::draining` <a name="v2-connection-extension-draining"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-draining -->

返回已保存的连接排空标志。

### `riwo::http::v2::connection_extension::diagnostics` <a name="v2-connection-extension-diagnostics"></a>

<!-- signature:riwo.http.protocol.http2-diagnostics.v2-connection-extension-diagnostics -->

按值返回已保存的诊断记录。

## 错误 <a name="errors"></a>

存储的诊断记录是值。未关联的 stream_extension 的流 ID 为 -1。向运行中的引擎查询扩展时可能返回 nullptr。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
