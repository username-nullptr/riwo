通过 `connect_request` 配置客户端握手，握手成功后通过 `stream` 收发消息。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/client.h>`，并链接已安装的 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 声明 <a name="declarations"></a>

### `riwo::websocket::connect_request` <a name="connect-request"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.connect-request -->

通过 `endpoint` 指定连接地址，通过 `subprotocols` 列出向服务端提议的子协议。每次请求都可以单独设置附加头字段、扩展、流选项和握手超时。`max_redirects` 默认为零，`allow_insecure_redirects` 默认为 `false`。

### `riwo::websocket::basic_client` <a name="client"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.client -->

`basic_client` 类用于建立 WebSocket 连接。`client` 使用 `asio::any_io_executor`。构造时传入 I/O 上下文可以指定执行器。`pending_open_count()` 返回尚未完成的打开操作数，`cancel()` 取消待完成的打开操作。

### `riwo::websocket::basic_client::open` <a name="client-open"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.client.open -->

打开 `request.endpoint`，将可用的 HTTP 响应头和选定协议记入 `diagnostics`。异步调用时应让诊断对象存活到操作完成。成功时返回与客户端执行器关联的流。其他重载可以直接接收 URL，也可以省略诊断对象。

### `riwo::websocket::basic_stream` <a name="stream"></a>

`<riwo/websocket/stream.h>`

<!-- signature:riwo.websocket.stream -->

`basic_stream` 类用于收发 WebSocket 消息，`stream` 是其默认执行器特化。`write_text()` 发送文本消息，`read<std::string>()` 读取一条完整消息并返回其 `type` 和 `body`。`read_frame()` 逐个读取数据帧。`close()` 发起关闭握手，完成时返回 `close_info`。

### `riwo::websocket::client` <a name="client-alias"></a>

<!-- signature:riwo.websocket.client.alias -->

使用这个别名可直接引用 [`riwo::websocket::basic_client`](client-api.md#client) 的默认特化。

### `riwo::websocket::stream` <a name="stream-alias"></a>

<!-- signature:riwo.websocket.stream.alias -->

使用这个别名可直接引用 [`riwo::websocket::basic_stream`](client-api.md#stream) 的默认特化。

## 用法 <a name="behavior"></a>

向端点发起握手并提议使用 `riwo.echo.v1`，待 `open()` 成功后写入消息。如果多个线程运行执行器，请让访问同一条流的调用和处理函数都在同一个 strand 上执行。一个读侧操作与一个写侧操作可以重叠执行。

<!-- snippet:websocket.client.text-roundtrip -->
[`examples/websocket/client.cpp`](../../../../examples/websocket/client.cpp)
<!-- /snippet -->

## 错误 <a name="errors"></a>

默认的重定向次数为零，收到重定向响应时会报告 `errc::redirect_limit_exceeded`。启用重定向后，从 `wss` 降级到 `ws` 还需设置 `allow_insecure_redirects`，否则报告 `errc::insecure_redirect`。向尚未打开的流写文本会报告 `errc::not_open`。

## 成员、重载与值 <a name="member-reference"></a>

### `basic_client` <a name="members-client-basic-client"></a>

#### `riwo::websocket::basic_client::executor_type` <a name="client-executor-type"></a>

<!-- signature:riwo.websocket.client.executor-type -->

客户端及其返回的流使用的执行器模板参数。

#### `riwo::websocket::basic_client::executor_t` <a name="client-executor-t"></a>

<!-- signature:riwo.websocket.client.executor-t -->

`executor_type` 的别名。

#### `riwo::websocket::basic_client::config_t` <a name="client-config-t"></a>

<!-- signature:riwo.websocket.client.config-t -->

`client_config` 的别名，供构造函数和 `config()` 使用。

#### `riwo::websocket::basic_client::stream_t` <a name="client-stream-t"></a>

<!-- signature:riwo.websocket.client.stream-t -->

使用该客户端执行器类型的 WebSocket 流特化。

#### `riwo::websocket::basic_client::connect_request_t` <a name="client-connect-request-t"></a>

<!-- signature:riwo.websocket.client.connect-request-t -->

`connect_request` 的别名。请求对象持有自己的连接参数。

#### `riwo::websocket::basic_client::http_client_t` <a name="client-http-client-t"></a>

<!-- signature:riwo.websocket.client.http-client-t -->

使用该客户端执行器类型的 HTTP 客户端特化。

#### `riwo::websocket::basic_client::diagnostics_t` <a name="client-diagnostics-t"></a>

<!-- signature:riwo.websocket.client.diagnostics-t -->

与当前客户端类型匹配的握手诊断类型。

#### `riwo::websocket::basic_client::open_token_v` <a name="client-open-token-v"></a>

<!-- signature:riwo.websocket.client.open-token-v -->

检查 `Token` 能否接收 `error_code` 和 `stream_t` 两个完成参数，也支持符合要求的超时包装器。由于 `open()` 要交付流，此处不接受 `detached` 令牌。

#### `riwo::websocket::basic_client::pending_open_count` <a name="client-pending-open-count"></a>

<!-- signature:riwo.websocket.client.pending-open-count -->

以原子方式读取由此客户端管理、尚未完成的连接操作数。操作开始或结束时，该计数会随之变化。

#### `riwo::websocket::basic_client::config` <a name="client-config"></a>

<!-- signature:riwo.websocket.client.config -->

返回构造时传入的 WebSocket 配置副本。

#### `riwo::websocket::basic_client::cookie_store` <a name="client-cookie-store"></a>

<!-- signature:riwo.websocket.client.cookie-store -->

若底层 HTTP 客户端已配置 Cookie 存储，返回指向该存储的共享指针。

#### `riwo::websocket::basic_client::get_executor` <a name="client-get-executor"></a>

<!-- signature:riwo.websocket.client.get-executor -->

按值返回客户端的执行器。成功建立连接后，返回的流也使用该执行器。

#### `riwo::websocket::basic_client::cancel` <a name="client-cancel"></a>

<!-- signature:riwo.websocket.client.cancel -->

请求取消此客户端管理的待完成连接操作，并返回 `*this`。已经建立的流保持打开，通过自由函数 `open()` 发起的操作也不受影响。

#### `riwo::websocket::basic_client::basic_client` <a name="client-default"></a>

<!-- signature:riwo.websocket.client.default -->

使用当前 Riwo 执行器和默认配置。默认执行器与 `executor_type` 兼容时才可用。

#### `riwo::websocket::basic_client::basic_client` <a name="client-constructor-config"></a>

<!-- signature:riwo.websocket.client.constructor-config -->

使用当前 Riwo 执行器，并将传入的配置移入客户端。

#### `riwo::websocket::basic_client::basic_client` <a name="client-constructor-executor"></a>

<!-- signature:riwo.websocket.client.constructor-executor -->

使用调用方提供的兼容执行器或执行上下文，也可传入客户端的默认配置。

#### `riwo::websocket::basic_client::basic_client` <a name="client-constructor-http-client"></a>

<!-- signature:riwo.websocket.client.constructor-http-client -->

接管已有的 HTTP 客户端。建立连接时沿用它的执行器、连接池和 Cookie 配置。

#### `riwo::websocket::basic_client::basic_client` <a name="client-move-constructor"></a>

<!-- signature:riwo.websocket.client.move-constructor -->

将客户端状态及其管理的连接操作转移到目标对象。源对象继续使用原执行器，配置恢复为默认值。

#### `riwo::websocket::basic_client::operator =` <a name="client-move-assignment"></a>

<!-- signature:riwo.websocket.client.move-assignment -->

用源对象的状态替换目标对象的状态，并返回 `*this`。源对象继续使用原执行器，配置恢复为默认值。

#### `riwo::websocket::basic_client::~basic_client` <a name="client-destructor"></a>

<!-- signature:riwo.websocket.client.destructor -->

释放客户端状态。应让客户端及操作借用的诊断对象保持有效，直到所有连接操作完成。

#### `riwo::websocket::basic_client::open` <a name="client-open-request"></a>

<!-- signature:riwo.websocket.client.open-request -->

按传入的请求建立连接并返回已连接的流。此重载不向调用方提供握手诊断信息。

#### `riwo::websocket::basic_client::open` <a name="client-open-endpoint"></a>

<!-- signature:riwo.websocket.client.open-endpoint -->

为 `endpoint` 构造默认请求并建立连接。要单独配置本次连接，请传入 `connect_request`。

#### `riwo::websocket::basic_client::http_client` <a name="client-http-client-const"></a>

<!-- signature:riwo.websocket.client.http-client-const -->

返回底层 HTTP 客户端的只读引用。引用的有效期取决于所属客户端状态的生命周期。

#### `riwo::websocket::basic_client::http_client` <a name="client-http-client-mutable"></a>

<!-- signature:riwo.websocket.client.http-client-mutable -->

返回底层 HTTP 客户端的可写引用。请在发起并发连接操作前完成配置修改。

## 相关页面 <a name="related"></a>

- [构建 WebSocket echo 客户端](echo.md)
- [WebSocket echo 示例](echo-example.md)
- [WebSocket stream 消息、帧与关闭](stream-api.md)
- [WebSocket 连接重试](retry-api.md)
- [WebSocket 模块](../modules/websocket-index.md)
