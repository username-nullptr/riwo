## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/server/server.h>`
- `<riwo/http/server/acceptor_wrap.h>`
- `<riwo/http/server/config.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

先调用 `bind()` 绑定监听端点，再用 `start()` 启动接受循环。监听器与请求处理器需要不同执行器时，使用显式指定服务执行器的重载。通过 `serve()` 可将已经协商的传输交给配置好的 HTTP 服务端。监听错误回调接收错误码，服务错误回调接收受影响的交换对象及异常。

## 公开声明 <a name="declarations"></a>

### `basic_acceptor_wrap` <a name="members-basic-acceptor-wrap"></a>

#### `riwo::http::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap -->

类型擦除的接受器，可返回 TCP 套接字或已协商的传输。

#### `riwo::http::basic_acceptor_wrap::executor_type` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-executor-type"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_acceptor_wrap::executor_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-executor-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_acceptor_wrap::protocol_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-protocol-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-protocol-t -->

表示用于配置套接字与接受器的 TCP 协议类型。

#### `riwo::http::basic_acceptor_wrap::socket_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-socket-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-socket-t -->

表示绑定所声明执行器的 TCP 套接字类型。

#### `riwo::http::basic_acceptor_wrap::transport_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-transport-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-transport-t -->

此接口中 `basic_negotiated_transport<executor_t>` 的别名。

#### `riwo::http::basic_acceptor_wrap::acceptor_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor-t -->

此接口中 `asio::basic_socket_acceptor<protocol_t, executor_t>` 的别名。

#### `riwo::http::basic_acceptor_wrap::accepted_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-accepted-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accepted-t -->

接受器报告的 variant。成功时可得到 TCP 套接字或已协商的传输。

#### `riwo::http::basic_acceptor_wrap::accept_handler_t` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-accept-handler-t"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accept-handler-t -->

接收错误码和被接受的传输 variant的完成回调。

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-2"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-2 -->

兼容时使用默认 Riwo 执行器初始化对象。

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-3"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-3 -->

将已有的 Asio TCP 接受器移入封装。

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-4"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-4 -->

将兼容接受器实现移入封装。其接受回调必须提供声明中的结果 variant。

#### `riwo::http::basic_acceptor_wrap::~basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-destroy-basic-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-destroy-basic-acceptor-wrap -->

按 basic_acceptor_wrap 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_acceptor_wrap::basic_acceptor_wrap` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-5"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-5 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_acceptor_wrap::operator =` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_acceptor_wrap::accept` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-accept"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-accept -->

开始异步接受连接，将结果 variant 与错误传给回调。

#### `riwo::http::basic_acceptor_wrap::cancel` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-cancel"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-cancel -->

通过所封装的接受器实现取消连接接受。

#### `riwo::http::basic_acceptor_wrap::acceptor` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor -->

返回借用的 TCP 接受器引用。可变重载可用于设置监听器。

#### `riwo::http::basic_acceptor_wrap::acceptor` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-acceptor-2"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-acceptor-2 -->

返回借用的 TCP 接受器引用。可变重载可用于设置监听器。

#### `riwo::http::basic_acceptor_wrap::get_executor` <a name="runtime-server-acceptor-wrap-basic-acceptor-wrap-get-executor"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.basic-acceptor-wrap-get-executor -->

返回与对象关联的执行器。

### 公开类型与自由函数 <a name="members-types-and-free-functions"></a>

#### `riwo::http::acceptor_wrap` <a name="runtime-server-acceptor-wrap-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-acceptor-wrap.acceptor-wrap -->

使用默认执行器特化的 `basic_acceptor_wrap`。

#### `riwo::http::basic_tcp_server` <a name="runtime-server-server-basic-tcp-server"></a>

<!-- signature:riwo.http.runtime.server-server.basic-tcp-server -->

此接口中 `basic_server<Exec, ServiceExec>` 的别名。

#### `riwo::http::tcp_server` <a name="runtime-server-server-tcp-server"></a>

<!-- signature:riwo.http.runtime.server-server.tcp-server -->

使用默认执行器特化的 `basic_tcp_server`。

### `v1_config` <a name="members-v1-config"></a>

#### `riwo::http::v1_config` <a name="runtime-server-config-v1-config"></a>

<!-- signature:riwo.http.runtime.server-config.v1-config -->

HTTP/1 请求分发设置。

#### `riwo::http::v1_config::max_pipeline_depth` <a name="runtime-server-config-v1-config-max-pipeline-depth"></a>

<!-- signature:riwo.http.runtime.server-config.v1-config-max-pipeline-depth -->

当前 HTTP/1 服务端要求取值为 1。其他深度会被视为不支持。

### `default_response_config` <a name="members-default-response-config"></a>

#### `riwo::http::default_response_config` <a name="runtime-server-config-default-response-config"></a>

<!-- signature:riwo.http.runtime.server-config.default-response-config -->

控制自动生成的兜底响应及其 HTML 正文。

#### `riwo::http::default_response_config::enabled` <a name="runtime-server-config-default-response-config-enabled"></a>

<!-- signature:riwo.http.runtime.server-config.default-response-config-enabled -->

启用默认错误或兜底响应内容。

#### `riwo::http::default_response_config::html` <a name="runtime-server-config-default-response-config-html"></a>

<!-- signature:riwo.http.runtime.server-config.default-response-config-html -->

默认响应已启用时选择生成 HTML 形式。

### `server_compression_config` <a name="members-server-compression-config"></a>

#### `riwo::http::server_compression_config` <a name="runtime-server-config-server-compression-config"></a>

<!-- signature:riwo.http.runtime.server-config.server-compression-config -->

控制服务端响应是否满足自动 gzip 压缩的条件。

#### `riwo::http::server_compression_config::enabled` <a name="runtime-server-config-server-compression-config-enabled"></a>

<!-- signature:riwo.http.runtime.server-config.server-compression-config-enabled -->

当前构建支持并成功协商时，允许对符合条件的响应自动 gzip。

#### `riwo::http::server_compression_config::minimum_size` <a name="runtime-server-config-server-compression-config-minimum-size"></a>

<!-- signature:riwo.http.runtime.server-config.server-compression-config-minimum-size -->

自动压缩适用的最小消息体大小。

### `server_config` <a name="members-server-config"></a>

#### `riwo::http::server_config::protocols` <a name="runtime-server-config-server-config-protocols"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-protocols -->

控制监听器接受的 HTTP 版本。

#### `riwo::http::server_config::timeout` <a name="runtime-server-config-server-config-timeout"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-timeout -->

服务端连接与操作使用的超时策略。

#### `riwo::http::server_config::request_limits` <a name="runtime-server-config-server-config-request-limits"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-request-limits -->

解析请求及传入消息体时应用的限制。

#### `riwo::http::server_config::sessions` <a name="runtime-server-config-server-config-sessions"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-sessions -->

应用会话及其 Cookie 策略。

#### `riwo::http::server_config::default_responses` <a name="runtime-server-config-server-config-default-responses"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-default-responses -->

控制兜底响应的生成和格式。

#### `riwo::http::server_config::compression` <a name="runtime-server-config-server-config-compression"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-compression -->

控制响应是否满足自动 gzip 的条件。

#### `riwo::http::server_config::resource_root` <a name="runtime-server-config-server-config-resource-root"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-resource-root -->

通过服务端交换提供的应用资源根目录。

#### `riwo::http::server_config::v1` <a name="runtime-server-config-server-config-v1"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-v1 -->

HTTP/1 专用的分发设置。

#### `riwo::http::server_config::v2` <a name="runtime-server-config-server-config-v2"></a>

<!-- signature:riwo.http.runtime.server-config.server-config-v2 -->

HTTP/2 专用设置，仅在启用 HTTP/2 的构建中存在。

### 概念约束 <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::request_handler` <a name="runtime-server-server-concepts-request-handler"></a>

<!-- signature:riwo.http.runtime.server-server.concepts-request-handler -->

接受接收服务端交换引用并返回 void 结果 awaitable 的可调用对象。

### `basic_server` <a name="members-basic-server"></a>

#### `riwo::http::basic_server::executor_type` <a name="runtime-server-server-basic-server-executor-type"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_server::executor_t` <a name="runtime-server-server-basic-server-executor-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_server::service_executor_t` <a name="runtime-server-server-basic-server-service-executor-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-service-executor-t -->

表示用于分发连接与请求工作的执行器类型。

#### `riwo::http::basic_server::config_t` <a name="runtime-server-server-basic-server-config-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-config-t -->

此接口中 `server_config` 的别名。

#### `riwo::http::basic_server::protocol_t` <a name="runtime-server-server-basic-server-protocol-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-protocol-t -->

表示用于配置套接字与接受器的 TCP 协议类型。

#### `riwo::http::basic_server::socket_t` <a name="runtime-server-server-basic-server-socket-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-socket-t -->

表示绑定所声明执行器的 TCP 套接字类型。

#### `riwo::http::basic_server::negotiated_transport_t` <a name="runtime-server-server-basic-server-negotiated-transport-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-negotiated-transport-t -->

此接口中 `basic_negotiated_transport<executor_t>` 的别名。

#### `riwo::http::basic_server::acceptor_wrap_t` <a name="runtime-server-server-basic-server-acceptor-wrap-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap-t -->

此接口中 `basic_acceptor_wrap<executor_t>` 的别名。

#### `riwo::http::basic_server::acceptor_t` <a name="runtime-server-server-basic-server-acceptor-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-t -->

此接口中 `acceptor_wrap_t::acceptor_t` 的别名。

#### `riwo::http::basic_server::endpoint_wrapper_t` <a name="runtime-server-server-basic-server-endpoint-wrapper-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-endpoint-wrapper-t -->

此接口中 `basic_endpoint_wrapper<protocol_t>` 的别名。

#### `riwo::http::basic_server::context_t` <a name="runtime-server-server-basic-server-context-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-context-t -->

表示绑定到服务执行器的服务端交换对象。

#### `riwo::http::basic_server::request_handler_t` <a name="runtime-server-server-basic-server-request-handler-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-request-handler-t -->

保存接收服务端交换引用的协程处理器。

#### `riwo::http::basic_server::middleware_t` <a name="runtime-server-server-basic-server-middleware-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-middleware-t -->

此接口中 `basic_middleware<service_executor_t>` 的别名。

#### `riwo::http::basic_server::middleware_ptr` <a name="runtime-server-server-basic-server-middleware-ptr"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-middleware-ptr -->

`middleware_t::ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_server::controller_t` <a name="runtime-server-server-basic-server-controller-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-controller-t -->

此接口中 `basic_controller<service_executor_t>` 的别名。

#### `riwo::http::basic_server::controller_ptr` <a name="runtime-server-server-basic-server-controller-ptr"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-controller-ptr -->

`controller_t::ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_server::server_error_handler_t` <a name="runtime-server-server-basic-server-server-error-handler-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-server-error-handler-t -->

保存接收监听器错误码的回调。

#### `riwo::http::basic_server::service_error_handler_t` <a name="runtime-server-server-basic-server-service-error-handler-t"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-service-error-handler-t -->

保存接收交换对象与服务异常的回调。

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server -->

用给定配置初始化此对象。

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-2 -->

用给定配置初始化此对象。

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-3"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-3 -->

将提供的接受器封装移入新监听器。

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-4"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-4 -->

将提供的接受器封装移入新监听器。

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-5"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-5 -->

用给定的共享上下文与 HTTP 服务端配置构造启用 TLS 的监听器。需要构建时启用 OpenSSL 支持。

#### `riwo::http::basic_server::basic_server` <a name="runtime-server-server-basic-server-6"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-6 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_server::operator =` <a name="runtime-server-server-basic-server-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_server::on_request` <a name="runtime-server-server-basic-server-on-request"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-request -->

为运行时指定的方法与路径注册协程和路由专用中间件。

#### `riwo::http::basic_server::on_request` <a name="runtime-server-server-basic-server-on-request-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-request-2 -->

将给定控制器绑定到此路径的编译期方法列表。空控制器会被拒绝。

#### `riwo::http::basic_server::on_server_error` <a name="runtime-server-server-basic-server-on-server-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-server-error -->

注册处理监听器错误的回调。

#### `riwo::http::basic_server::on_service_error` <a name="runtime-server-server-basic-server-on-service-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-service-error -->

注册处理服务异常的回调。交换上下文引用仅在回调期间借用。

#### `riwo::http::basic_server::use` <a name="runtime-server-server-basic-server-use"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-use -->

将中间件加入服务端全局中间件链。空指针会被拒绝。

#### `riwo::http::basic_server::set_config` <a name="runtime-server-server-basic-server-set-config"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-set-config -->

替换后续服务工作使用的服务端策略。

#### `riwo::http::basic_server::on_default` <a name="runtime-server-server-basic-server-on-default"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-on-default -->

安装处理未匹配已注册路由请求的协程处理器。

#### `riwo::http::basic_server::unbound_request` <a name="runtime-server-server-basic-server-unbound-request"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-unbound-request -->

移除指定路径的路由绑定。

#### `riwo::http::basic_server::unbound_server_error` <a name="runtime-server-server-basic-server-unbound-server-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-unbound-server-error -->

清除监听器错误处理器。

#### `riwo::http::basic_server::unbound_service_error` <a name="runtime-server-server-basic-server-unbound-service-error"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-unbound-service-error -->

清除服务异常处理器。

#### `riwo::http::basic_server::bind` <a name="runtime-server-server-basic-server-bind"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-bind -->

将监听器绑定到给定端点。应在启动接受循环前绑定。失败时抛出 riwo::system_error。

#### `riwo::http::basic_server::bind` <a name="runtime-server-server-basic-server-bind-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-bind-2 -->

将监听器绑定到给定端点。应在启动接受循环前绑定。失败时写入 error。

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start -->

以指定或默认的监听积压数开始接受连接。传入服务执行器的重载指定连接处理运行的位置。失败时抛出 riwo::system_error。

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-2 -->

以指定或默认的监听积压数开始接受连接。传入服务执行器的重载指定连接处理运行的位置。失败时写入 error。

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-3"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-3 -->

以指定或默认的监听积压数开始接受连接。传入服务执行器的重载指定连接处理运行的位置。失败时写入 error。

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-4"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-4 -->

以指定或默认的监听积压数开始接受连接。传入服务执行器的重载指定连接处理运行的位置。失败时抛出 riwo::system_error。

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-5"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-5 -->

以指定或默认的监听积压数开始接受连接。传入服务执行器的重载指定连接处理运行的位置。失败时写入 error。

#### `riwo::http::basic_server::start` <a name="runtime-server-server-basic-server-start-6"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-start-6 -->

以指定或默认的监听积压数开始接受连接。传入服务执行器的重载指定连接处理运行的位置。失败时写入 error。

#### `riwo::http::basic_server::serve` <a name="runtime-server-server-basic-server-serve"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-serve -->

将已协商的传输移交给服务端处理，无需通过监听器接受该连接。失败时抛出 riwo::system_error。

#### `riwo::http::basic_server::serve` <a name="runtime-server-server-basic-server-serve-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-serve-2 -->

将已协商的传输移交给服务端处理，无需通过监听器接受该连接。失败时写入 error。

#### `riwo::http::basic_server::cancel` <a name="runtime-server-server-basic-server-cancel"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-cancel -->

走与 stop() 相同的关闭流程以停止服务端。

#### `riwo::http::basic_server::stop` <a name="runtime-server-server-basic-server-stop"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-stop -->

停止接受循环，并通过实现的关闭流程结束受管理的服务工作。

#### `riwo::http::basic_server::config` <a name="runtime-server-server-basic-server-config"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-config -->

返回服务端配置副本。

#### `riwo::http::basic_server::acceptor` <a name="runtime-server-server-basic-server-acceptor"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor -->

返回借用的底层 TCP 接受器引用。

#### `riwo::http::basic_server::acceptor` <a name="runtime-server-server-basic-server-acceptor-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-2 -->

返回借用的底层 TCP 接受器引用。

#### `riwo::http::basic_server::acceptor_wrap` <a name="runtime-server-server-basic-server-acceptor-wrap"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap -->

返回借用的监听器接受器封装引用。

#### `riwo::http::basic_server::acceptor_wrap` <a name="runtime-server-server-basic-server-acceptor-wrap-2"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-acceptor-wrap-2 -->

返回借用的监听器接受器封装引用。

#### `riwo::http::basic_server::get_executor` <a name="runtime-server-server-basic-server-get-executor"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-get-executor -->

返回与对象关联的执行器。

#### `riwo::http::basic_server::get_service_executor` <a name="runtime-server-server-basic-server-get-service-executor"></a>

<!-- signature:riwo.http.runtime.server-server.basic-server-get-service-executor -->

返回服务操作使用的执行器。

## 错误与生命周期 <a name="errors"></a>

`bind()`、`start()` 和 `serve()` 的抛出式重载将失败转换为系统异常，`error_code` 重载显式返回错误。`acceptor()` 和 `acceptor_wrap()`借用服务端状态，更改或移动服务端可能使引用失效。

## 相关页面 <a name="related"></a>

- [HTTP 请求处理与响应](server-api.md)
- [HTTP 路由、中间件与文件响应](server-routing-api.md)
- [HTTP 传输层、会话与交换对象](transport-session-api.md)
- [HTTP 自定义接收器示例](server-acceptor-example.md)
