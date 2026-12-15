`client_config` 配置所有 WebSocket 连接共用的设置，`connect_request` 配置单次连接。带 diagnostics 的重载会在服务器返回响应时报告最终握手响应。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/client.h>` 并链接 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 声明 <a name="declarations"></a>

本页介绍客户端配置、单次连接请求值、握手诊断和客户端复用行为。

## 客户端配置 <a name="client-config"></a>

在建立连接前配置 WebSocket 流和 HTTP 客户端。仅对本次连接生效的参数通过 `connect_request` 传入。

### `riwo::websocket::client_config` <a name="client-config-type"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.client-config -->

汇集客户端打开连接时使用的流、HTTP 与握手默认设置。

#### `riwo::websocket::client_config::stream` <a name="client-config-stream"></a>

<!-- signature:riwo.websocket.client-config.stream -->

连接请求未覆盖流设置时，使用此处的流默认值。

#### `riwo::websocket::client_config::http` <a name="client-config-http"></a>

<!-- signature:riwo.websocket.client-config.http -->

配置客户端底层 HTTP 传输，包括代理、TLS、连接池和 Cookie。

#### `riwo::websocket::client_config::handshake_timeout` <a name="client-config-handshake-timeout"></a>

<!-- signature:riwo.websocket.client-config.handshake-timeout -->

`stream` 提供默认的流限制和压缩设置。`http` 配置底层 HTTP 客户端，包括 TLS 策略、代理、连接池、Cookie 和超时。握手超时默认 30 秒，限制连接建立、连接池等待和响应头等待时长。正数 `connect_request::handshake_timeout` 会覆盖单次连接的客户端默认值。并发连接启动前应完成客户端配置。

可以通过配置，或通过执行器和配置构造客户端。客户端只能移动。`get_executor()` 返回其执行器。`http_client()` 通过引用暴露底层 HTTP 客户端，`cookie_store()` 返回该客户端当前使用的 Cookie jar。存在待处理连接时要保持客户端存活。`cancel()` 会取消尚未完成的连接，`pending_open_count()` 返回其数量。

`connect_request` 是拥有数据的值。endpoint、请求头、子协议和扩展会复制或移动到操作状态中。请求级 `stream_options` 会替换客户端的默认流配置。其重定向次数默认是 0，独立于 HTTP 客户端的重定向策略。设置 `allow_insecure_redirects` 后允许从 `wss` 跳转到 `ws`。

#### `riwo::websocket::connect_request::endpoint` <a name="connect-request-endpoint"></a>

<!-- signature:riwo.websocket.connect-request.endpoint -->

保存本次握手的目标 URL。

#### `riwo::websocket::connect_request::headers` <a name="connect-request-headers"></a>

<!-- signature:riwo.websocket.connect-request.headers -->

本次打开握手携带的额外 HTTP 字段。

#### `riwo::websocket::connect_request::stream_options` <a name="connect-request-stream-options"></a>

<!-- signature:riwo.websocket.connect-request.stream-options -->

设置后替换客户端在本次连接上使用的流配置。

#### `riwo::websocket::connect_request::handshake_timeout` <a name="connect-request-handshake-timeout"></a>

<!-- signature:riwo.websocket.connect-request.handshake-timeout -->

正值覆盖本次请求使用的客户端默认握手超时。

#### `riwo::websocket::connect_request::subprotocols` <a name="connect-request-subprotocols"></a>

<!-- signature:riwo.websocket.connect-request.subprotocols -->

向服务端提出的子协议名称列表。

#### `riwo::websocket::connect_request::extensions` <a name="connect-request-extensions"></a>

<!-- signature:riwo.websocket.connect-request.extensions -->

协商时发送的扩展提议与参数。

#### `riwo::websocket::connect_request::max_redirects` <a name="connect-request-max-redirects"></a>

<!-- signature:riwo.websocket.connect-request.max-redirects -->

本次打开所跟随的重定向次数上限，零表示不跟随。

#### `riwo::websocket::connect_request::allow_insecure_redirects` <a name="connect-request-allow-insecure-redirects"></a>

<!-- signature:riwo.websocket.connect-request.allow-insecure-redirects -->

允许跟随重定向时，准许从 `wss` 降级到 `ws`。

## 连接诊断 <a name="diagnostics"></a>

#### `riwo::websocket::basic_open_diagnostics` <a name="open-diagnostics"></a>

`<riwo/websocket/client.h>`

<!-- signature:riwo.websocket.open-diagnostics -->

保存一次握手的诊断输出。并发打开连接时，每次操作应使用独立实例。

#### `riwo::websocket::basic_open_diagnostics::endpoint` <a name="open-diagnostics-endpoint"></a>

<!-- signature:riwo.websocket.open-diagnostics.endpoint -->

初始保存请求 URL，收到非重定向响应后记录最终端点。

#### `riwo::websocket::basic_open_diagnostics::response` <a name="open-diagnostics-response"></a>

<!-- signature:riwo.websocket.open-diagnostics.response -->

有最终 HTTP 响应时保存其响应头，包括拒绝响应。

#### `riwo::websocket::basic_open_diagnostics::selected_protocol` <a name="open-diagnostics-selected-protocol"></a>

<!-- signature:riwo.websocket.open-diagnostics.selected-protocol -->

存在响应诊断时，记录握手使用的 HTTP 版本。

#### `riwo::websocket::open_diagnostics` <a name="open-diagnostics-alias"></a>

<!-- signature:riwo.websocket.open-diagnostics.alias -->

需要检查失败握手时，将 diagnostics 对象传给 `open()` 重载。连接开始时会清空 `response` 和 `selected_protocol`。`endpoint` 初始为请求 URL，之后更新为最终非重定向响应对应的 endpoint。`response` 保存 HTTP 响应头，包括拒绝状态和响应头字段。`selected_protocol` 保存握手时选择的 HTTP 传输版本。如果操作在收到响应头前失败，`response` 和 `selected_protocol` 保持为空。

diagnostics 对象由调用方持有并按引用传递。异步操作完成前需保持对象存活，且不要并发访问。对象拥有记录下来的 URL 和可选响应值。`open_diagnostics` 是默认执行器特化的别名。

### `basic_client::open(url, diagnostics, token)` <a name="open-url-diagnostics"></a>

`<riwo/websocket/client.h>`

#### `riwo::websocket::basic_client::open` <a name="client-open-url-diagnostics"></a>

<!-- signature:riwo.websocket.client.open-url-diagnostics -->

[`riwo::websocket::basic_client::open`](client-api.md#client-open)

只需要 endpoint 和诊断信息时使用此重载。握手还需要自定义请求头、子协议或扩展、流选项、重定向策略时，应构造 `connect_request`。操作错误通过完成 token 报告。默认 token 会阻塞并在失败时抛出 `riwo::system_error`。在 Riwo 协程中传入 `riwo::use_awaitable` 可以异步等待操作结果。

同时传入 `connect_request` 和 diagnostics 的重载会为完整配置请求提供相同的诊断信息。不带 diagnostics 的重载在操作完成后不会保留握手响应数据。

```cpp
#include <riwo/websocket/client.h>
#include <iostream>

int main()
{
	riwo::url endpoint {"ws://127.0.0.1:8080/"};
	riwo::websocket::client client;
	riwo::websocket::open_diagnostics diagnostics;
	riwo::error_code error;
	auto stream = client.open(endpoint, diagnostics, error);
	if( error )
	{
		if( diagnostics.response )
			std::cerr << diagnostics.response->status.code() << '\n';
	}
}
```

异步调用时，每个并发连接使用独立 diagnostics 对象。完成处理器运行之前，调用方不得读取或修改该对象。

## 行为 <a name="behavior"></a>

多个连接共用的默认设置放在 `client_config`，单次连接的设置放在 `connect_request`。HTTP 与 WebSocket 操作需要共享执行器、连接池、代理、TLS 设置或 Cookie 时，可以显式复用 HTTP 客户端。连接成功后，底层通道由返回的流持有，读取、写入和关闭期间必须保持该流存活。

## 复用 HTTP 客户端 <a name="reuse-http-client"></a>

自由函数 `websocket::open(http_client, request)` 会使用传入 HTTP 客户端的执行器、连接池、代理、TLS 设置和 Cookie jar。连接完成前需保持该 HTTP 客户端存活。HTTP 请求和 WebSocket 握手需要共享配置或 Cookie 时，使用此形式。普通 `basic_client` 自己拥有底层 HTTP 客户端。使用 HTTP 客户端构造它时，传入的 HTTP 客户端会被移动到 WebSocket 客户端中。

连接成功后，`open()` 返回 WebSocket 流。HTTP 交换升级后，流拥有底层通道。读取、写入和关闭握手期间需保持流存活。连接失败时，所选完成 token 会收到错误和配置好的流结果。

## 错误 <a name="errors"></a>

连接建立、握手拒绝、超时、传输和协议失败都会通过所选完成 token 报告。默认 token 会阻塞并抛出 `riwo::system_error`；`error_code` token 不抛异常而是报告错误，awaitable 或回调 token 会异步传递结果。收到响应头时，diagnostics 会保留最终 endpoint 和 HTTP 响应，应用可据此检查拒绝状态。操作完成前需保持 diagnostics 存活，并且每个并发连接使用独立对象。

## 成员、重载与值 <a name="member-reference"></a>

### `connect_request` <a name="members-client-config-connect-request"></a>

#### `riwo::websocket::connect_request::connect_request` <a name="connect-request-default"></a>

<!-- signature:riwo.websocket.connect-request.default -->

创建空请求。打开连接前应设置 endpoint。

#### `riwo::websocket::connect_request::connect_request` <a name="connect-request-endpoint-constructor"></a>

<!-- signature:riwo.websocket.connect-request.endpoint-constructor -->

将 endpoint_value 移入请求。其余字段保留默认值。

### `basic_open_diagnostics` <a name="members-client-config-basic-open-diagnostics"></a>

#### `riwo::websocket::basic_open_diagnostics::executor_type` <a name="open-diagnostics-executor-type"></a>

<!-- signature:riwo.websocket.open-diagnostics.executor-type -->

表示诊断类型的执行器模板参数。

#### `riwo::websocket::basic_open_diagnostics::executor_t` <a name="open-diagnostics-executor-t"></a>

<!-- signature:riwo.websocket.open-diagnostics.executor-t -->

executor_type 的别名。

### 自由函数与常量 <a name="members-client-config-websocket"></a>

#### `riwo::websocket::open` <a name="open-http-request"></a>

<!-- signature:riwo.websocket.open.http-request -->

使用给定的 HTTP 客户端打开已配置的请求并返回流。保持 HTTP 客户端有效直至操作完成。

#### `riwo::websocket::open` <a name="open-http-request-diagnostics"></a>

<!-- signature:riwo.websocket.open.http-request-diagnostics -->

打开已配置的请求并保留握手诊断。保持 HTTP 客户端和此操作独占的诊断对象有效直至完成。

#### `riwo::websocket::open` <a name="open-http-endpoint"></a>

<!-- signature:riwo.websocket.open.http-endpoint -->

使用给定的 HTTP 客户端为 endpoint 打开默认请求。

#### `riwo::websocket::open` <a name="open-http-endpoint-diagnostics"></a>

<!-- signature:riwo.websocket.open.http-endpoint-diagnostics -->

为 endpoint 打开默认请求，并将可用的握手响应写入 diagnostics。

## 相关页面 <a name="related"></a>

- [`riwo::websocket::basic_client`](client-api.md#client)
- [`riwo::websocket::connect_request`](client-api.md#connect-request)
- [WebSocket 连接重试](retry-api.md)
- [WebSocket stream 消息、帧与关闭](stream-api.md)
- [HTTP Cookie 与 Cookie jar](../http/cookies-api.md)
