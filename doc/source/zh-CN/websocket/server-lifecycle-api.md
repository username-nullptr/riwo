`basic_server` 使用 HTTP 服务端接收传输连接、执行 WebSocket 握手并分发连接流。监听前配置握手队列，然后注册路由处理器或直接调用 `accept()` 等待连接。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/server.h>` 并链接 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 声明 <a name="declarations"></a>

以下参考内容覆盖服务端配置、监听器设置、连接分发和关闭操作。

### 服务端配置 <a name="server-config"></a>

#### `riwo::websocket::server_config` <a name="server-config-type"></a>

`<riwo/websocket/server.h>`

<!-- signature:riwo.websocket.server-config -->

保存 HTTP 服务端设置、默认升级行为及握手队列限制。

#### `riwo::websocket::server_config::http` <a name="server-config-http"></a>

<!-- signature:riwo.websocket.server-config.http -->

为底层 HTTP 服务端提供监听与请求处理策略。

#### `riwo::websocket::server_config::default_upgrade` <a name="server-config-default-upgrade"></a>

<!-- signature:riwo.websocket.server-config.default-upgrade -->

路由或接受操作未指定覆盖项时，提供握手与流设置。

#### `riwo::websocket::server_config::max_pending_handshakes` <a name="server-config-max-pending-handshakes"></a>

<!-- signature:riwo.websocket.server-config.max-pending-handshakes -->

限制等待分发的握手数量，零表示不允许排队。

#### `riwo::websocket::server_config::pending_handshake_timeout` <a name="server-config-pending-handshake-timeout"></a>

<!-- signature:riwo.websocket.server-config.pending-handshake-timeout -->

`http` 配置底层 HTTP 服务端。`default_upgrade` 为没有路由级覆盖的请求提供握手和流设置。`max_pending_handshakes` 限制等待应用调用 `accept()` 或等待路由处理器的连接数，默认值为 64。`pending_handshake_timeout` 默认值为 30 秒，用于限制排队等待时间。队列已满、上限为 0 或超时时间非正数时，如果拒绝响应超时允许，服务端会返回 HTTP 503。

某条路由需要使用不同验证器、子协议或流限制时，使用 `upgrade_options` 路由级覆盖。单独调用 `accept()` 时也可以传入选项。服务端会在操作启动时读取配置快照。`config()` 返回副本，调用 `set_config()` 应用修改后的策略。

#### 开始接收连接 <a name="server-start"></a>

### `basic_server::bind()` <a name="bind"></a>

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::bind` <a name="server-bind"></a>

<!-- signature:riwo.websocket.server.bind -->

将底层监听器绑定到给定端点。失败时抛出 `riwo::system_error`。

#### `riwo::websocket::basic_server::bind` <a name="server-bind-error"></a>

<!-- signature:riwo.websocket.server.bind.error -->

调用 `start()` 前绑定 endpoint。抛出异常的重载在初始化失败时报告 `riwo::system_error`。带 `error_code&` 的重载通过该参数报告错误，并且为 `noexcept`。

### `basic_server::start()` <a name="start"></a>

`<riwo/websocket/server.h>`

<!-- signature:riwo.websocket.server.start -->

以给定或默认的监听积压数开始接受连接。启动失败时抛出异常。

#### `riwo::websocket::basic_server::start` <a name="server-start-error"></a>

<!-- signature:riwo.websocket.server.start.error -->

以指定积压数启动监听器，并通过 `error` 报告启动失败。

#### `riwo::websocket::basic_server::start` <a name="server-start-error-only"></a>

<!-- signature:riwo.websocket.server.start.error-only -->

以默认积压数启动监听器，并通过 `error` 报告失败。

#### `riwo::websocket::basic_server::start` <a name="server-start-service-executor"></a>

<!-- signature:riwo.websocket.server.start.service-executor -->

启动监听，并在给定的兼容服务执行器上分发连接处理工作。

#### `riwo::websocket::basic_server::start` <a name="server-start-service-executor-error"></a>

<!-- signature:riwo.websocket.server.start.service-executor-error -->

以显式给定的服务执行器和积压数启动。此重载通过 `error` 报告失败。

#### `riwo::websocket::basic_server::start` <a name="server-start-service-executor-error-only"></a>

<!-- signature:riwo.websocket.server.start.service-executor-error-only -->

绑定后开始监听。可选参数 `max` 设置监听队列上限，默认值为 `asio::socket_base::max_listen_connections`。重载也可以同时指定服务执行器。路由处理器运行在服务执行器上。`accept()` 完成处理器运行在其关联执行器上；没有关联执行器时，使用服务执行器。对应的 `error_code&` 重载会报告初始化错误且不抛异常。

### `basic_server::serve()` <a name="serve"></a>

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::serve` <a name="server-serve"></a>

<!-- signature:riwo.websocket.server.serve -->

把已协商的传输移交给服务端进行 HTTP 和升级处理。

#### `riwo::websocket::basic_server::serve` <a name="server-serve-error"></a>

<!-- signature:riwo.websocket.server.serve.error -->

通过 HTTP 服务端处理已经协商完成的传输连接。应用自行接收并配置底层连接时可以使用此成员。传输对象会被移动到服务端。带 `error_code&` 的重载不抛异常，通过参数报告错误。

## 分发连接 <a name="dispatch"></a>

### `basic_server::accept()` <a name="accept"></a>

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::accept` <a name="server-accept-default"></a>

<!-- signature:riwo.websocket.server.accept-default -->

使用当前默认升级选项等待传入的升级请求。

#### `riwo::websocket::basic_server::accept` <a name="server-accept-with-options"></a>

<!-- signature:riwo.websocket.server.accept-with-options -->

使用 `server_config::default_upgrade` 等待下一个已接受的 WebSocket 连接。接收 `upgrade_options` 的重载为本次接收指定设置。两个重载都返回 `basic_accept_result`，其中拥有已连接的流、请求快照和握手结果。异步接受可使用 `riwo::use_awaitable` 或完成处理器。默认 token 会阻塞，并在失败时抛出 `riwo::system_error`。已接受的流使用服务执行器。

`pending_accept_count()` 返回等待中的直接 accept 操作数量。操作等待期间需保持服务端和其执行器存活。调用 `stop()` 或 `cancel()` 后，等待中的 accept 会以 `asio::error::operation_aborted` 完成。

### `basic_server::on_connection()` <a name="on-connection"></a>

`<riwo/websocket/server.h>`

[`riwo::websocket::basic_server::on_connection`](server-api.md#server-on-connection)
#### `riwo::websocket::basic_server::on_default` <a name="server-on-default"></a>

<!-- signature:riwo.websocket.server.on-default -->

为未匹配的路由注册兜底连接协程及可选升级策略。

#### `riwo::websocket::basic_server::on_server_error` <a name="server-on-server-error"></a>

<!-- signature:riwo.websocket.server.on-server-error -->

安装处理底层监听器错误的回调。

#### `riwo::websocket::basic_server::on_service_error` <a name="server-on-service-error"></a>

<!-- signature:riwo.websocket.server.on-service-error -->

将路径绑定到可调用对象。该对象接收 `accept_result_t` 并返回值为 void 的 awaitable。处理器取得连接结果的所有权，可以将流移动到协程中。未匹配路径由 `on_default()` 处理。传入 `upgrade_options` 可覆盖该路由的默认握手设置。服务端会保留处理器对象，直到替换或解除绑定。

`on_server_error()` 和 `on_service_error()` 会在底层 HTTP 服务端上配置错误回调，适合处理 WebSocket 流处理器之外发生的错误。`unbound_connection(path)`、`unbound_server_error()` 和 `unbound_service_error()` 可解除相应处理器。

### `basic_accept_result` <a name="accept-result"></a>

[`riwo::websocket::basic_accept_result`](server-api.md#accept-result)

`request` 和 `handshake` 拥有各自的值。`request` 包含打开请求的方法、目标、请求头、解析后的查询参数和路径参数，以及本地和远端 endpoint。`handshake` 记录协商出的子协议和扩展。`stream` 是活动连接，使用期间必须保持存活。

## 停止和检查服务端 <a name="shutdown"></a>

### `basic_server::stop()` 和 `cancel()` <a name="stop"></a>

`<riwo/websocket/server.h>`

#### `riwo::websocket::basic_server::stop` <a name="server-stop"></a>

<!-- signature:riwo.websocket.server.stop -->

停止底层 HTTP 服务端，并中止等待中的 WebSocket 接受操作。

#### `riwo::websocket::basic_server::cancel` <a name="server-cancel"></a>

<!-- signature:riwo.websocket.server.cancel -->

停止接收新工作，并取消等待中的 accept 与排队握手。无法分配给等待中的 accept 或路由处理器的握手会被拒绝或关闭。这两个成员返回服务端引用，适用于关闭流程。

`pending_handshake_count()` 返回当前在握手队列中等待的请求数。`http_server()` 通过引用暴露底层 HTTP 服务端，用于 HTTP 层定制。`get_executor()` 返回 I/O 执行器，`get_service_executor()` 返回服务处理器使用的执行器。

#### `basic_server::config()` <a name="server-get-config"></a>

<!-- signature:riwo.websocket.server.config -->

返回当前服务端配置的独立副本。修改后传给 `set_config()` 以应用变更。

#### `riwo::websocket::basic_server::set_config` <a name="server-set-config"></a>

<!-- signature:riwo.websocket.server.set-config -->

更新底层 HTTP 配置及后续操作使用的 WebSocket 策略。

#### `riwo::websocket::basic_server::unbound_connection` <a name="server-unbound-connection"></a>

<!-- signature:riwo.websocket.server.unbound-connection -->

移除指定路径的处理器。空路径用于移除兜底处理器。

#### `riwo::websocket::basic_server::unbound_server_error` <a name="server-unbound-server-error"></a>

<!-- signature:riwo.websocket.server.unbound-server-error -->

清除监听器错误回调。

#### `riwo::websocket::basic_server::unbound_service_error` <a name="server-unbound-service-error"></a>

<!-- signature:riwo.websocket.server.unbound-service-error -->

清除连接服务异常回调。

#### `riwo::websocket::basic_server::pending_accept_count` <a name="server-pending-accept-count"></a>

<!-- signature:riwo.websocket.server.pending-accept-count -->

返回应用层等待握手的接受操作数量快照。

#### `riwo::websocket::basic_server::pending_handshake_count` <a name="server-pending-handshake-count"></a>

<!-- signature:riwo.websocket.server.pending-handshake-count -->

返回等待匹配接受操作的传入握手数量快照。

#### `riwo::websocket::basic_server::http_server` <a name="server-http-server-mutable"></a>

<!-- signature:riwo.websocket.server.http-server.mutable -->

返回底层 HTTP 服务端的可变借用引用。

#### `riwo::websocket::basic_server::http_server` <a name="server-http-server-const"></a>

<!-- signature:riwo.websocket.server.http-server.const -->

返回底层 HTTP 服务端的只读借用引用。

#### `riwo::websocket::basic_server::get_executor` <a name="server-get-executor"></a>

<!-- signature:riwo.websocket.server.get-executor -->

返回 HTTP 监听器关联的执行器。

#### `riwo::websocket::basic_server::get_service_executor` <a name="server-get-service-executor"></a>

<!-- signature:riwo.websocket.server.get-service-executor -->

返回处理已接受连接所用的执行器。

## 示例 <a name="example"></a>

监听前注册路由。处理器返回 awaitable，并在 echo 循环的生命周期内持有已接受的流。

<!-- snippet:websocket.server.echo-handler -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

完整的执行器、监听器和关闭流程见服务端示例。

## 行为 <a name="behavior"></a>

监听前配置握手队列，然后绑定并启动 HTTP 监听器。连接会分发给直接等待的 `accept()` 操作或匹配的路由处理器。路由处理器运行在服务执行器上。accept 完成处理器在有可用关联执行器时使用该执行器，否则使用服务执行器。关闭时停止服务端，以取消等待中的 accept 和排队握手。

## 错误 <a name="errors"></a>

抛异常的 `bind()`、`start()` 和 `serve()` 重载通过 `riwo::system_error` 报告初始化失败；接收 `error_code&` 的重载报告错误且不抛异常。accept 操作通过完成 token 报告失败。取消等待中的 accept 后，操作会以 `asio::error::operation_aborted` 完成。握手队列已满或被禁用，以及队列等待超时，都会在拒绝响应超时允许时返回 HTTP 503。

## 成员、重载与值 <a name="member-reference"></a>

### `basic_server` <a name="members-server-lifecycle-basic-server"></a>

#### `riwo::websocket::basic_server::executor_type` <a name="server-executor-type"></a>

<!-- signature:riwo.websocket.server.executor-type -->

底层监听器使用的执行器模板实参。

#### `riwo::websocket::basic_server::executor_t` <a name="server-executor-t"></a>

<!-- signature:riwo.websocket.server.executor-t -->

`executor_type` 的别名。

#### `riwo::websocket::basic_server::service_executor_t` <a name="server-service-executor-t"></a>

<!-- signature:riwo.websocket.server.service-executor-t -->

处理已接受连接的执行器模板实参。

#### `riwo::websocket::basic_server::stream_t` <a name="server-stream-t"></a>

<!-- signature:riwo.websocket.server.stream-t -->

`basic_stream` 以服务执行器类型实例化后的别名。

#### `riwo::websocket::basic_server::config_t` <a name="server-config-t"></a>

<!-- signature:riwo.websocket.server.config-t -->

`server_config` 的别名。

#### `riwo::websocket::basic_server::upgrade_options_t` <a name="server-upgrade-options-t"></a>

<!-- signature:riwo.websocket.server.upgrade-options-t -->

`upgrade_options` 的别名。

#### `riwo::websocket::basic_server::upgrade_result_t` <a name="server-upgrade-result-t"></a>

<!-- signature:riwo.websocket.server.upgrade-result-t -->

`upgrade_result` 的别名。

#### `riwo::websocket::basic_server::request_info_t` <a name="server-request-info-t"></a>

<!-- signature:riwo.websocket.server.request-info-t -->

`request_info` 的别名。

#### `riwo::websocket::basic_server::accept_result_t` <a name="server-accept-result-t"></a>

<!-- signature:riwo.websocket.server.accept-result-t -->

使用服务执行器类型实例化的接收结果类型。

#### `riwo::websocket::basic_server::http_server_t` <a name="server-http-server-t"></a>

<!-- signature:riwo.websocket.server.http-server-t -->

以监听执行器和服务执行器类型实例化的底层 HTTP 服务端类型。

#### `riwo::websocket::basic_server::http_config_t` <a name="server-http-config-t"></a>

<!-- signature:riwo.websocket.server.http-config-t -->

底层 HTTP 服务端的配置类型。

#### `riwo::websocket::basic_server::context_t` <a name="server-context-t"></a>

<!-- signature:riwo.websocket.server.context-t -->

底层 HTTP 服务端使用的连接上下文类型。

#### `riwo::websocket::basic_server::negotiated_transport_t` <a name="server-negotiated-transport-t"></a>

<!-- signature:riwo.websocket.server.negotiated-transport-t -->

底层 HTTP 服务端使用的已协商传输类型。

#### `riwo::websocket::basic_server::acceptor_wrap_t` <a name="server-acceptor-wrap-t"></a>

<!-- signature:riwo.websocket.server.acceptor-wrap-t -->

监听器构造函数接收的连接接收器包装类型。

#### `riwo::websocket::basic_server::endpoint_wrapper_t` <a name="server-endpoint-wrapper-t"></a>

<!-- signature:riwo.websocket.server.endpoint-wrapper-t -->

HTTP 服务端的绑定接口使用的端点包装类型。

#### `riwo::websocket::basic_server::server_error_handler_t` <a name="server-server-error-handler-t"></a>

<!-- signature:riwo.websocket.server.server-error-handler-t -->

处理 HTTP 监听器错误的处理函数类型。

#### `riwo::websocket::basic_server::service_error_handler_t` <a name="server-service-error-handler-t"></a>

<!-- signature:riwo.websocket.server.service-error-handler-t -->

处理已接受连接和服务错误的处理函数类型。

#### `riwo::websocket::basic_server::accept_token_v` <a name="server-accept-token-v"></a>

<!-- signature:riwo.websocket.server.accept-token-v -->

检查令牌是否适用于由 `error_code` 和 `accept_result_t` 构成的完成签名，也接受受支持的超时包装。分离式完成令牌不在此范围内。

#### `riwo::websocket::basic_server::connection_handler_v` <a name="server-connection-handler-v"></a>

<!-- signature:riwo.websocket.server.connection-handler-v -->

检查连接处理函数能否接收移动传入的 `accept_result_t`，并返回结果类型为 `void` 的 awaitable。

#### `riwo::websocket::basic_server::~basic_server` <a name="server-destroy-basic-server"></a>

<!-- signature:riwo.websocket.server.destroy-basic-server -->

停止监听器后销毁服务端。服务端仍可能分发任务时，需保持处理函数借用的状态有效。

#### `riwo::websocket::basic_server::basic_server` <a name="server-constructor-default"></a>

<!-- signature:riwo.websocket.server.constructor-default -->

使用 Riwo 默认监听执行器和兼容的服务执行器构造服务端。在接收连接之前先绑定或启动。

#### `riwo::websocket::basic_server::basic_server` <a name="server-constructor-acceptor"></a>

<!-- signature:riwo.websocket.server.constructor-acceptor -->

将连接接收器移动到底层 HTTP 监听器。服务执行器由兼容的监听执行器派生。

#### `riwo::websocket::basic_server::basic_server` <a name="server-constructor-service-executor"></a>

<!-- signature:riwo.websocket.server.constructor-service-executor -->

将连接接收器移动到底层 HTTP 监听器，并使用显式传入的兼容服务执行器处理连接。

### 自由函数与常量 <a name="members-server-lifecycle-websocket"></a>

#### `riwo::websocket::basic_tcp_server` <a name="server-basic-tcp-alias"></a>

<!-- signature:riwo.websocket.server.basic-tcp-alias -->

`basic_server` 的别名，监听操作和服务操作共用一种执行器类型。

#### `riwo::websocket::tcp_server` <a name="server-tcp-alias"></a>

<!-- signature:riwo.websocket.server.tcp-alias -->

`basic_tcp_server` 使用默认执行器的特化。

## 相关页面 <a name="related"></a>

- [`riwo::websocket::basic_server`](server-api.md#server)
- [WebSocket 客户端配置与诊断](client-config-api.md)
- [WebSocket stream 消息、帧与关闭](stream-api.md)
- [WebSocket echo 服务端示例](server-example.md)
- [HTTP 请求处理与响应](../http/server-api.md)
