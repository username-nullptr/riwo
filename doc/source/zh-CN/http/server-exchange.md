## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/server/exchange.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

在处理器运行期间从交换对象读取请求元数据和路由参数。每个请求发送一个最终响应。流式响应先声明 `body_spec`，再用 `response_body()` 写数据块并调用写入器的 `finish()`。通过 `inform()` 发送适用的临时响应。`accept_duplex()` 成功后通过返回的通道访问双工流。

## 公开声明 <a name="declarations"></a>

### `basic_server_exchange` <a name="members-basic-server-exchange"></a>

#### `riwo::http::basic_server_exchange::executor_type` <a name="runtime-server-exchange-basic-server-exchange-executor-type"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_server_exchange::executor_t` <a name="runtime-server-exchange-basic-server-exchange-executor-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_server_exchange::endpoint_t` <a name="runtime-server-exchange-basic-server-exchange-endpoint-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-endpoint-t -->

表示传输地址使用的 TCP 套接字端点类型。

#### `riwo::http::basic_server_exchange::body_reader_t` <a name="runtime-server-exchange-basic-server-exchange-body-reader-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-body-reader-t -->

表示用于消费传入消息体的封装类型。

#### `riwo::http::basic_server_exchange::body_writer_t` <a name="runtime-server-exchange-basic-server-exchange-body-writer-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-body-writer-t -->

表示用于写入传出消息体的封装类型。

#### `riwo::http::basic_server_exchange::session_stream_ptr` <a name="runtime-server-exchange-basic-server-exchange-session-stream-ptr"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-session-stream-ptr -->

`std::shared_ptr<session_stream>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_server_exchange::request_t` <a name="runtime-server-exchange-basic-server-exchange-request-t"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-request-t -->

表示该交换接受的请求头类型。

#### `riwo::http::basic_server_exchange::app_session_ptr` <a name="runtime-server-exchange-basic-server-exchange-app-session-ptr"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-app-session-ptr -->

`std::shared_ptr<app_session>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_server_exchange::app_session_manager_ptr` <a name="runtime-server-exchange-basic-server-exchange-app-session-manager-ptr"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-app-session-manager-ptr -->

`std::shared_ptr<app_session_manager>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange -->

兼容时使用默认 Riwo 执行器初始化对象。

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-2"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-2 -->

用给定的兼容执行器初始化对象。

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-3"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-3 -->

用给定的协议流和请求头初始化交换。

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-4"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-4 -->

用给定的协议流和请求头初始化交换。

#### `riwo::http::basic_server_exchange::basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-5"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-5 -->

关联协议流、拥有请求头，并保存当前处理器的路由、会话、资源根目录与压缩设置。

#### `riwo::http::basic_server_exchange::~basic_server_exchange` <a name="runtime-server-exchange-basic-server-exchange-destroy-basic-server-exchange"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-destroy-basic-server-exchange -->

按 basic_server_exchange 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond -->

按给定的消息体分帧规格开始响应。需要发送消息体时使用 response_body()。

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-2"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-2 -->

按给定的消息体分帧规格开始响应。需要发送消息体时使用 response_body()。

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-3"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-3 -->

使用默认响应头发送给定的消息体字节。除非所用 detached 令牌会复制内容，否则应保持缓冲区有效直至完成。

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-4"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-4 -->

将给定数据源流式写入响应，并在支持时执行数据源的结束操作。

#### `riwo::http::basic_server_exchange::respond` <a name="runtime-server-exchange-basic-server-exchange-respond-5"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-5 -->

将给定数据源流式写入响应，并在支持时执行数据源的结束操作。

#### `riwo::http::basic_server_exchange::respond_file` <a name="runtime-server-exchange-basic-server-exchange-respond-file"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-respond-file -->

结合传入请求的条件与范围信息构造并发送文件响应。

#### `riwo::http::basic_server_exchange::save_file` <a name="runtime-server-exchange-basic-server-exchange-save-file"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-save-file -->

将传入请求的消息体经管道写入文件接收端，并返回传输字节数或完成错误。

#### `riwo::http::basic_server_exchange::save_file` <a name="runtime-server-exchange-basic-server-exchange-save-file-2"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-save-file-2 -->

将传入请求的消息体经管道写入文件接收端，并返回传输字节数或完成错误。

#### `riwo::http::basic_server_exchange::inform` <a name="runtime-server-exchange-basic-server-exchange-inform"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-inform -->

发送临时信息响应，最终响应仍可随后开始。

#### `riwo::http::basic_server_exchange::accept_duplex` <a name="runtime-server-exchange-basic-server-exchange-accept-duplex"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-accept-duplex -->

发送给定的开启响应，并为兼容的升级返回双工通道。

#### `riwo::http::basic_server_exchange::response_started` <a name="runtime-server-exchange-basic-server-exchange-response-started"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-response-started -->

报告交换是否已开始最终响应。

#### `riwo::http::basic_server_exchange::request` <a name="runtime-server-exchange-basic-server-exchange-request"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-request -->

返回借用的只读请求头，有效期随交换对象。

#### `riwo::http::basic_server_exchange::request_body` <a name="runtime-server-exchange-basic-server-exchange-request-body"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-request-body -->

返回借用的本次请求消息体读取器。

#### `riwo::http::basic_server_exchange::response_body` <a name="runtime-server-exchange-basic-server-exchange-response-body"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-response-body -->

返回借用的本次响应消息体写入器。

#### `riwo::http::basic_server_exchange::path_parameters` <a name="runtime-server-exchange-basic-server-exchange-path-parameters"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-path-parameters -->

返回借用的匹配路由捕获参数集合。

#### `riwo::http::basic_server_exchange::query_parameters` <a name="runtime-server-exchange-basic-server-exchange-query-parameters"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-query-parameters -->

返回借用的已解析查询参数集合。

#### `riwo::http::basic_server_exchange::path_parameter` <a name="runtime-server-exchange-basic-server-exchange-path-parameter"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-path-parameter -->

按名称查找路由参数。缺失时返回空 optional。

#### `riwo::http::basic_server_exchange::query_parameter` <a name="runtime-server-exchange-basic-server-exchange-query-parameter"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-query-parameter -->

按名称查找查询参数。缺失时返回空 optional。

#### `riwo::http::basic_server_exchange::find_session` <a name="runtime-server-exchange-basic-server-exchange-find-session"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-find-session -->

按传入 Cookie 查找有效应用会话，不创建新会话。

#### `riwo::http::basic_server_exchange::session` <a name="runtime-server-exchange-basic-server-exchange-session"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-session -->

刷新并返回现有会话。已关联管理器时也可创建会话，并安排在传出的响应中写入其 Cookie。应在发送最终响应前调用。

#### `riwo::http::basic_server_exchange::cancel` <a name="runtime-server-exchange-basic-server-exchange-cancel"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-cancel -->

请求取消所关联的协议流。

#### `riwo::http::basic_server_exchange::get_executor` <a name="runtime-server-exchange-basic-server-exchange-get-executor"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-get-executor -->

返回与对象关联的执行器。

#### `riwo::http::basic_server_exchange::selected_protocol` <a name="runtime-server-exchange-basic-server-exchange-selected-protocol"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-selected-protocol -->

返回此交换选用的 HTTP 版本。

#### `riwo::http::basic_server_exchange::capabilities` <a name="runtime-server-exchange-basic-server-exchange-capabilities"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-capabilities -->

返回当前协议流报告的操作能力。

#### `riwo::http::basic_server_exchange::remote_address` <a name="runtime-server-exchange-basic-server-exchange-remote-address"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-address -->

远端传输地址可用时返回其文本形式。

#### `riwo::http::basic_server_exchange::remote_port` <a name="runtime-server-exchange-basic-server-exchange-remote-port"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-port -->

返回远端端口。远端端点不可用时为零。

#### `riwo::http::basic_server_exchange::remote_endpoint` <a name="runtime-server-exchange-basic-server-exchange-remote-endpoint"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-remote-endpoint -->

返回远端端点。流无法提供该端点时返回错误结果。

#### `riwo::http::basic_server_exchange::local_endpoint` <a name="runtime-server-exchange-basic-server-exchange-local-endpoint"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-local-endpoint -->

返回本地端点。流无法提供该端点时返回错误结果。

#### `riwo::http::basic_server_exchange::resource_root` <a name="runtime-server-exchange-basic-server-exchange-resource-root"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-resource-root -->

返回借用的服务端资源根目录路径。

#### `riwo::http::basic_server_exchange::extension` <a name="runtime-server-exchange-basic-server-exchange-extension"></a>

<!-- signature:riwo.http.runtime.server-exchange.basic-server-exchange-extension -->

返回借用的协议扩展指针。空指针表示流不提供所请求的扩展。

## 错误与生命周期 <a name="errors"></a>

使用返回的通道或字节数前先检查完成错误。保持交换对象和借用的消息体缓冲区有效直至操作完成。根据连接复用需求读取或丢弃传入的消息体。

## 相关页面 <a name="related"></a>

- [HTTP 请求处理与响应](server-api.md)
- [HTTP 路由、中间件与文件响应](server-routing-api.md)
- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 服务端示例](server-example.md)
