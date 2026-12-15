在 `server` 上注册 HTTP 路由。处理函数接收一个 `server_exchange`，用它读取请求并发送响应。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/server.h>`，并链接已安装的 HTTP 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 声明 <a name="declarations"></a>

### `riwo::http::basic_server` <a name="server"></a>

`<riwo/http/server/server.h>`

<!-- signature:riwo.http.server -->

`basic_server` 类负责绑定端点、按路由分派请求，也支持接入自定义传输。`server` 使用默认执行器接受连接并处理请求。调用 `bind()` 绑定端点，用 `on_request()` 注册路由，然后调用 `start()` 并运行 I/O 上下文。`on_default()` 设置默认处理函数。

### `riwo::http::basic_server::on_request` <a name="server-on-request"></a>

`<riwo/http/server/server.h>`

<!-- signature:riwo.http.server.on-request -->

将 `path` 和指定的请求方法关联到 `func`。处理函数接收 `basic_server_exchange<ServiceExec>&`，返回结果类型为 `void` 的可等待对象。另一个重载可接收运行时确定的 `method`。处理函数之后的参数是该路由的中间件。返回服务端自身的引用，可继续链式注册。

### `riwo::http::basic_server_exchange` <a name="server-exchange"></a>

`<riwo/http/server/exchange.h>`

<!-- signature:riwo.http.server-exchange -->

`basic_server_exchange` 类表示一次请求及其对应响应。用 `request()` 读取请求头，`path_parameter(name)` 取得路径变量，`query_parameters().find_all(name)` 取得同名查询参数，`request_body()` 读取请求体。`respond_file()` 用于发送文件。`response_started()` 可判断最终响应是否已开始或正在启动。

### `riwo::http::basic_server_exchange::respond` <a name="server-exchange-respond"></a>

`<riwo/http/server/exchange.h>`

<!-- signature:riwo.http.server-exchange.respond -->

先发送 `head`，再发送 `body` 中的字节。异步发送借用这些字节直到操作完成，detached 形式持有一份副本。流式响应使用 `body_spec::streaming()` 指定消息体，然后通过 `response_body().write()` 分块写入，最后调用 `response_body().finish()`。其他重载支持消息体数据源或默认响应头。

### `riwo::http::response_head` <a name="response-head"></a>

`<riwo/http/protocol/response_head.h>`

<!-- signature:riwo.http.response-head -->

保存状态码、头字段和可选的升级协议。默认响应头使用 `status::ok`，头字段为空。在发送前设置 `head.status` 并用 `head.headers.add(name, value)` 添加字段。`content_length()` 在字段缺失或无法解析为无符号长度时返回空的 optional。

### `riwo::http::body_spec` <a name="body-spec"></a>

`<riwo/http/protocol/body_spec.h>`

<!-- signature:riwo.http.body-spec -->

描述消息体的传输方式。`empty()` 表示空消息体，`known(size)` 记录确定的长度，`streaming(trailers)` 表示长度未定并声明尾部字段名，`head(content_length)` 记录 HEAD 响应描述的长度。可通过 `type()`、`length()` 和 `trailers()` 读取模式、可选长度和声明的尾部字段。

### `riwo::http::server` <a name="server-alias"></a>

<!-- signature:riwo.http.server.alias -->

使用这个别名可直接引用 [`riwo::http::basic_server`](server-api.md#server) 的默认特化。

### `riwo::http::server_exchange` <a name="server-exchange-alias"></a>

<!-- signature:riwo.http.server-exchange.alias -->

使用这个别名可直接引用 [`riwo::http::basic_server_exchange`](server-api.md#server-exchange) 的默认特化。

## 用法 <a name="behavior"></a>

注册 `GET /hello/{name}` 后，处理函数从路径取出 `name` 并统计 `tag` 查询参数的个数。示例的 `respond_text()` 辅助函数构造响应头、设置 `Content-Type`，然后等待 `exchange.respond(head, body, token)` 完成。

<!-- snippet:http.server.hello-route -->
[`examples/http/server.cpp`](../../../../examples/http/server.cpp)
<!-- /snippet -->

## 错误 <a name="errors"></a>

`on_request()` 在路径为空，或相同路径已注册且请求方法重叠时抛出 `riwo::invalid_argument`。若已有最终响应正在启动，`respond()` 报告 `errc::operation_in_progress`。若最终响应已经开始，它报告 `errc::operation_not_permitted`。用 `on_server_error()` 处理服务端错误，用 `on_service_error()` 处理请求执行过程中抛出的异常。

## 相关页面 <a name="related"></a>

- [HTTP 服务端示例](server-example.md)
- [HTTP 服务端文件示例](server-file-example.md)
- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 路由、中间件与文件响应](server-routing-api.md)
- [HTTP 请求与响应](client-api.md)
