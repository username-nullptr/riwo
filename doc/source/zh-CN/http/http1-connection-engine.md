HTTP/1 连接引擎协调消息编解码器和应用动作与事件。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/v1/engine.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

配置本端角色与线路版本。输入时仅提供已接收的字节，保留剩余数据并分发事件。提交输出后，可在仍有输出时重复调用 `produce()`。传输输入到达 EOF 后应通知引擎。

## 公开 API <a name="declarations"></a>

### `riwo::http::v1::connection_config` <a name="v1-connection-config"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config -->

单个 HTTP/1 状态机及其字节预算的配置。

### `riwo::http::v1::connection_config::role` <a name="v1-connection-config-role"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-role -->

选择客户端或服务端处理方式，默认为客户端。

### `riwo::http::v1::connection_config::version` <a name="v1-connection-config-version"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-version -->

HTTP/1.0 或 HTTP/1.1 线路版本，默认为 HTTP/1.1。

### `riwo::http::v1::connection_config::limits` <a name="v1-connection-config-limits"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-limits -->

由此连接解析的消息的限制。

### `riwo::http::v1::connection_config::max_pending_output` <a name="v1-connection-config-max-pending-output"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-max-pending-output -->

输出队列的字节上限，默认 8 MiB。

### `riwo::http::v1::connection_config::target_form` <a name="v1-connection-config-target-form"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-target-form -->

客户端序列化请求时使用的目标形式。

### `riwo::http::v1::connection_engine` <a name="v1-connection-engine"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine -->

拥有一条传输连接的 HTTP/1 状态机。

### `riwo::http::v1::connection_engine::connection_engine` <a name="v1-connection-engine-connection-engine"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-connection-engine -->

校验配置后构造引擎，初始化指定角色与版本。

### `riwo::http::v1::connection_engine::~connection_engine` <a name="v1-connection-engine-destroy-connection-engine"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-destroy-connection-engine -->

释放协议状态和队列中的输出。

### `riwo::http::v1::connection_engine::connection_engine` <a name="v1-connection-engine-connection-engine-2"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-connection-engine-2 -->

转移连接的协议状态。

### `riwo::http::v1::connection_engine::operator =` <a name="v1-connection-engine-assign"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-assign -->

用传入引擎转移来的状态替换当前协议状态。

### `riwo::http::v1::connection_engine::ingest` <a name="v1-connection-engine-ingest"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-ingest -->

向引擎输入字节并分发事件。结果报告输入消耗量以及回调是否暂停处理。

### `riwo::http::v1::connection_engine::finish_input` <a name="v1-connection-engine-finish-input"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-finish-input -->

报告 EOF，完成以关闭为边界的输入；若分帧仍需字节则报告截断。

### `riwo::http::v1::connection_engine::submit` <a name="v1-connection-engine-submit"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-submit -->

在当前连接和流状态下，将应用动作排入队列或执行。

### `riwo::http::v1::connection_engine::produce` <a name="v1-connection-engine-produce"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-produce -->

将待发送线路字节写入所给缓冲区并报告字节数。

### `riwo::http::v1::connection_engine::selected_protocol` <a name="v1-connection-engine-selected-protocol"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-selected-protocol -->

标明引擎使用的 HTTP/1 线路版本。

### `riwo::http::v1::connection_engine::wants_write` <a name="v1-connection-engine-wants-write"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-wants-write -->

返回引擎是否仍有待提取的线路数据。

## 错误 <a name="errors"></a>

输入无效、协议动作不适用、输出队列超过限制或过早 EOF 时，引擎调用通过 sys_expected 报告错误。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)

[协议引擎示例](protocol-example.md)演示了在客户端和服务端之间传输字节，并检查各次调用消费和产生的字节数。
