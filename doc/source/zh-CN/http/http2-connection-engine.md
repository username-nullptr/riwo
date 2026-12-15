HTTP/2 连接引擎在应用层流令牌与线路流 ID 之间建立映射，并处理多路复用事件。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/v2/engine.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

此引擎仅在启用 RIWO_HTTP_HTTP2_SUPPORT 时声明。提交动作用应用层令牌；需要对照应用状态与线路诊断时才查询映射。通过 produce() 将待发送数据写入传输缓冲区。

## 公开 API <a name="declarations"></a>

### `riwo::http::v2::connection_config` <a name="v2-connection-config"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config -->

单个 HTTP/2 协议引擎的底层配置。

### `riwo::http::v2::connection_config::role` <a name="v2-connection-config-role"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-role -->

选择客户端或服务端协议状态，默认为客户端。

### `riwo::http::v2::connection_config::limits` <a name="v2-connection-config-limits"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-limits -->

消息解析及头字段列表限制。

### `riwo::http::v2::connection_config::initial_stream_window` <a name="v2-connection-config-initial-stream-window"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-initial-stream-window -->

每条流的初始流控窗口，默认 65,535 字节。

### `riwo::http::v2::connection_config::initial_connection_window` <a name="v2-connection-config-initial-connection-window"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-initial-connection-window -->

每条连接的初始流控窗口，默认 1 MiB。

### `riwo::http::v2::connection_config::max_concurrent_streams` <a name="v2-connection-config-max-concurrent-streams"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-concurrent-streams -->

并发流设置，默认 100。

### `riwo::http::v2::connection_config::max_frame_size` <a name="v2-connection-config-max-frame-size"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-frame-size -->

帧载荷大小上限设置，默认 16 KiB。

### `riwo::http::v2::connection_config::max_dynamic_table_size` <a name="v2-connection-config-max-dynamic-table-size"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-dynamic-table-size -->

HPACK 动态表预算，默认 4 KiB。

### `riwo::http::v2::connection_config::max_pending_output` <a name="v2-connection-config-max-pending-output"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-max-pending-output -->

待发送输出的字节上限，默认 8 MiB。

### `riwo::http::v2::connection_config::enable_extended_connect` <a name="v2-connection-config-enable-extended-connect"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-config-enable-extended-connect -->

连接是否可启用扩展 CONNECT，默认 false。

### `riwo::http::v2::connection_engine` <a name="v2-connection-engine"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine -->

拥有单条连接的 HTTP/2 会话与流状态。

### `riwo::http::v2::connection_engine::connection_engine` <a name="v2-connection-engine-connection-engine"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-connection-engine -->

按所给角色和限制构造 HTTP/2 状态机。

### `riwo::http::v2::connection_engine::~connection_engine` <a name="v2-connection-engine-destroy-connection-engine"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-destroy-connection-engine -->

释放引擎的会话和流状态。

### `riwo::http::v2::connection_engine::connection_engine` <a name="v2-connection-engine-connection-engine-2"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-connection-engine-2 -->

转移引擎协议状态的所有权。

### `riwo::http::v2::connection_engine::operator =` <a name="v2-connection-engine-assign"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-assign -->

用从传入引擎移动的状态替换当前状态。

### `riwo::http::v2::connection_engine::ingest` <a name="v2-connection-engine-ingest"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-ingest -->

接收输入字节并发送协议事件。返回已接收字节数和回调是否暂停事件传递。

### `riwo::http::v2::connection_engine::finish_input` <a name="v2-connection-engine-finish-input"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-finish-input -->

向引擎报告 EOF，并传递适用的完成或关闭事件。

### `riwo::http::v2::connection_engine::submit` <a name="v2-connection-engine-submit"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-submit -->

提交协议动作，例如打开请求或向已有流令牌发送数据。

### `riwo::http::v2::connection_engine::produce` <a name="v2-connection-engine-produce"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-produce -->

将待发送的 HTTP/2 线路数据复制到所给缓冲区，并报告写入字节数。

### `riwo::http::v2::connection_engine::wire_stream_id` <a name="v2-connection-engine-wire-stream-id"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-wire-stream-id -->

存在映射时，将活动的应用流令牌映射到 HTTP/2 流 ID。

### `riwo::http::v2::connection_engine::stream_from_wire_id` <a name="v2-connection-engine-stream-from-wire-id"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-stream-from-wire-id -->

查找 HTTP/2 流 ID 关联的应用令牌。

### `riwo::http::v2::connection_engine::diagnostics` <a name="v2-connection-engine-diagnostics"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-diagnostics -->

返回设置和连接进度的副本，供诊断使用。

### `riwo::http::v2::connection_engine::selected_protocol` <a name="v2-connection-engine-selected-protocol"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-selected-protocol -->

标识引擎的线路协议为 HTTP/2。

### `riwo::http::v2::connection_engine::wants_write` <a name="v2-connection-engine-wants-write"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-wants-write -->

是否有已缓存或新产生的 HTTP/2 输出需要发送。

### `riwo::http::v2::connection_engine::extension` <a name="v2-connection-engine-extension"></a>

<!-- signature:riwo.http.protocol.http2-connection-engine.v2-connection-engine-extension -->

用 `extension<connection_extension>()` 刷新并借用引擎持有的诊断快照。查询其他扩展类型会返回 `nullptr`。需要在引擎销毁后留用的值应事先复制。

## 错误 <a name="errors"></a>

操作无效、流状态冲突、输入有误或预算耗尽时，引擎返回 expected 错误。没有相应映射时，线路 ID 查询返回空 optional。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)

[协议引擎示例](protocol-example.md)演示了在客户端和服务端之间传输字节，并检查各次调用消费和产生的字节数。
