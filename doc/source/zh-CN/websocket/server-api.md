使用 WebSocket `server` 按路径分派连接。接受连接后，处理函数可以取得流、握手请求信息和协商结果。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/server.h>`，并链接已安装的 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 声明 <a name="declarations"></a>

### `riwo::websocket::basic_server` <a name="server"></a>

`<riwo/websocket/server.h>`

<!-- signature:riwo.websocket.server -->

`basic_server` 类借助 HTTP 服务端接受 WebSocket 连接。`server` 是默认 TCP 特化。绑定端点并注册连接处理函数后，调用 `start()` 并运行 I/O 上下文。应用既可通过 `accept(token)` 等待连接，也可通过 `on_connection()` 按路径分派连接。

### `riwo::websocket::basic_server::on_connection` <a name="server-on-connection"></a>

`<riwo/websocket/server.h>`

<!-- signature:riwo.websocket.server.on-connection -->

将 `path` 上的连接交给处理函数。处理函数接收 `accept_result_t`，返回结果类型为 `void` 的可等待对象。可通过 `options` 设置该路由的握手规则。`on_default()` 用于接收其他路径上的连接。函数返回服务端自身的引用。

### `riwo::websocket::upgrade_options` <a name="upgrade-options"></a>

`<riwo/websocket/server.h>`

<!-- signature:riwo.websocket.upgrade-options -->

配置握手验证、子协议与扩展选择、响应头和流限制。`handshake_timeout` 默认为 30 秒。若要求特定子协议，将它加入 `supported_subprotocols`，并设置 `require_subprotocol` 为 `true`。选择器和验证器都有同步和异步形式。

### `riwo::websocket::basic_accept_result` <a name="accept-result"></a>

`<riwo/websocket/server.h>`

<!-- signature:riwo.websocket.accept-result -->

包含 `stream`、`request` 和 `handshake`。可通过 `request.path` 和 `request.request_headers` 查看握手请求，通过 `handshake.subprotocol` 和 `handshake.extensions` 查看协商结果，通过 `stream` 读写应用消息。

## 握手请求与结果 <a name="handshake-data"></a>

### `riwo::websocket::request_info` <a name="request-info"></a>

<!-- signature:riwo.websocket.request-info -->

服务端拥有传给验证器和选择器的请求数据。`method`、`version`、`target` 和 `path` 描述握手请求。`request_headers`、`query_parameters` 和 `path_arguments` 保存解析后的头字段及参数。`remote_endpoint` 和 `local_endpoint` 提供套接字端点，`remote_address` 和 `remote_port` 则提供文本形式的远端地址和端口。

### `riwo::websocket::upgrade_rejection` <a name="upgrade-rejection"></a>

<!-- signature:riwo.websocket.upgrade-rejection -->

请求验证器或来源验证器可返回此对象，以状态码、响应头和消息体拒绝握手。握手实现会生成协议专用响应头，因此会清除调用者传入的 WebSocket 握手头。若拒绝状态码无效，将改用 `500 Internal Server Error`。

### `upgrade_validation_result` <a name="upgrade-validation-result"></a>

<!-- signature:riwo.websocket.upgrade-validation-result -->

空 optional 表示接受请求，非空值提供 HTTP 拒绝响应。同步回调接收的请求数据只在回调期间有效。异步来源验证器接收自有的 optional 字符串。

### `riwo::websocket::upgrade_result` <a name="upgrade-result"></a>

<!-- signature:riwo.websocket.upgrade-result -->

记录最终选择的子协议和扩展。握手完成后，服务端会将此对象放入 `basic_accept_result::handshake`。

## 在 HTTP 交换上执行升级 <a name="upgrade-functions"></a>

### `is_upgrade_request()` <a name="is-upgrade-request"></a>

<!-- signature:riwo.websocket.is-upgrade-request -->

检查 HTTP 服务端交换是否包含 WebSocket 握手请求。HTTP/1 检查 `GET`、`Connection: Upgrade` 和 `Upgrade: websocket`。HTTP/2 检查 `CONNECT` 方法及值为 `websocket` 的扩展协议。

### 使用默认选项的 `upgrade()` <a name="upgrade-default"></a>

<!-- signature:riwo.websocket.upgrade-default -->

使用默认 `upgrade_options` 在已有 HTTP 交换上执行 WebSocket 握手。异步操作完成前，交换对象必须保持有效。成功结果拥有已打开的流和握手请求信息。

### 使用选项的 `upgrade()` <a name="upgrade-options-overload"></a>

<!-- signature:riwo.websocket.upgrade-with-options -->

此重载可配置验证器、子协议与扩展选择、响应头和流限制。异步形式接受非 detached 的完成令牌，使调用者可以处理握手结果。`handshake_timeout` 限制操作时长。

### `riwo::websocket::server` <a name="server-alias"></a>

<!-- signature:riwo.websocket.server.alias -->

使用这个别名可直接引用 [`riwo::websocket::basic_server`](server-api.md#server) 的默认特化。

### `riwo::websocket::accept_result` <a name="accept-result-alias"></a>

<!-- signature:riwo.websocket.accept-result.alias -->

使用这个别名可直接引用 [`riwo::websocket::basic_accept_result`](server-api.md#accept-result) 的默认特化。

## 用法 <a name="behavior"></a>

回显示例把 `riwo.echo.v1` 加入 `supported_subprotocols`，要求匹配，并把这些选项绑定到 `/echo` 路由。对端提议匹配的子协议且握手成功后，处理函数会收到已连接的流。如需复用已有 HTTP 处理函数，可通过 `is_upgrade_request(exchange)` 判断握手请求，再调用 `upgrade(exchange, options, token)` 执行握手。

<!-- snippet:websocket.server.subprotocol -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

## 错误 <a name="errors"></a>

验证器返回 `upgrade_rejection` 时，服务端用其状态码、头字段和消息体发送拒绝响应。拒绝响应成功发出后，升级操作报告 `errc::handshake_rejected`。要求子协议却没有协商出匹配值时，报告 `errc::unsupported_subprotocol`。无效选择器、握手超时和不支持的扩展也会使操作失败。调用 `stop()` 会终止待完成的 `accept()`，并报告 `asio::error::operation_aborted`。

## 成员、重载与值 <a name="member-reference"></a>

### `request_info` <a name="members-server-request-info"></a>

#### `riwo::websocket::request_info::method` <a name="request-info-method"></a>

<!-- signature:riwo.websocket.request-info.method -->

握手请求的 HTTP 方法。HTTP/1 的升级请求使用 GET，HTTP/2 的扩展连接请求使用 CONNECT。

#### `riwo::websocket::request_info::version` <a name="request-info-version"></a>

<!-- signature:riwo.websocket.request-info.version -->

发起升级的 HTTP 交换所用的协议版本。

#### `riwo::websocket::request_info::target` <a name="request-info-target"></a>

<!-- signature:riwo.websocket.request-info.target -->

保存原始请求目标，包含其中的查询字符串。

#### `riwo::websocket::request_info::path` <a name="request-info-path"></a>

<!-- signature:riwo.websocket.request-info.path -->

保存解析后的请求路径。

#### `riwo::websocket::request_info::request_headers` <a name="request-info-request-headers"></a>

<!-- signature:riwo.websocket.request-info.request-headers -->

保存解析后的请求头字段。

#### `riwo::websocket::request_info::query_parameters` <a name="request-info-query-parameters"></a>

<!-- signature:riwo.websocket.request-info.query-parameters -->

保存从请求目标中解析出的查询参数。

#### `riwo::websocket::request_info::path_arguments` <a name="request-info-path-arguments"></a>

<!-- signature:riwo.websocket.request-info.path-arguments -->

保存所匹配的路由捕获的路径参数。

#### `riwo::websocket::request_info::remote_endpoint` <a name="request-info-remote-endpoint"></a>

<!-- signature:riwo.websocket.request-info.remote-endpoint -->

对端的 TCP 端点，由传输层提供。

#### `riwo::websocket::request_info::local_endpoint` <a name="request-info-local-endpoint"></a>

<!-- signature:riwo.websocket.request-info.local-endpoint -->

本地 TCP 端点，由传输层提供。

#### `riwo::websocket::request_info::remote_address` <a name="request-info-remote-address"></a>

<!-- signature:riwo.websocket.request-info.remote-address -->

传输层提供的远端地址的文本形式。

#### `riwo::websocket::request_info::remote_port` <a name="request-info-remote-port"></a>

<!-- signature:riwo.websocket.request-info.remote-port -->

远端端口。`request_info` 尚未填充时，该字段默认为 0。

### `upgrade_rejection` <a name="members-server-upgrade-rejection"></a>

#### `riwo::websocket::upgrade_rejection::status` <a name="upgrade-rejection-status"></a>

<!-- signature:riwo.websocket.upgrade-rejection.status -->

拒绝握手时返回的 HTTP 状态，默认为 `forbidden`（403）。若指定的拒绝状态无效，服务端改用 500。

#### `riwo::websocket::upgrade_rejection::headers` <a name="upgrade-rejection-headers"></a>

<!-- signature:riwo.websocket.upgrade-rejection.headers -->

拒绝响应的附加头字段。握手协议所需的字段由握手实现负责生成。

#### `riwo::websocket::upgrade_rejection::body` <a name="upgrade-rejection-body"></a>

<!-- signature:riwo.websocket.upgrade-rejection.body -->

保存拒绝握手时发送的响应体。

### `upgrade_options` <a name="members-server-upgrade-options"></a>

#### `riwo::websocket::upgrade_options::stream` <a name="upgrade-options-stream"></a>

<!-- signature:riwo.websocket.upgrade-options.stream -->

为接受的流指定配置。缓冲区、Ping 或压缩设置无效时，服务端会拒绝升级。

#### `riwo::websocket::upgrade_options::handshake_timeout` <a name="upgrade-options-handshake-timeout"></a>

<!-- signature:riwo.websocket.upgrade-options.handshake-timeout -->

握手允许使用的总时间，包括等待异步验证器和选择器的时间。

#### `riwo::websocket::upgrade_options::supported_subprotocols` <a name="upgrade-options-supported-subprotocols"></a>

<!-- signature:riwo.websocket.upgrade-options.supported-subprotocols -->

默认选择器允许的子协议。默认按客户端提供的顺序选择双方都接受的第一个子协议。

#### `riwo::websocket::upgrade_options::supported_extensions` <a name="upgrade-options-supported-extensions"></a>

<!-- signature:riwo.websocket.upgrade-options.supported-extensions -->

针对客户端所列扩展采用的协商策略。若协商结果不受支持，服务端会拒绝升级。

#### `riwo::websocket::upgrade_options::response_headers` <a name="upgrade-options-response-headers"></a>

<!-- signature:riwo.websocket.upgrade-options.response-headers -->

握手成功时附加到响应中的头字段。握手实现会自行生成协议所需的字段。

#### `riwo::websocket::upgrade_options::require_subprotocol` <a name="upgrade-options-require-subprotocol"></a>

<!-- signature:riwo.websocket.upgrade-options.require-subprotocol -->

设为 `true` 时，如果未选中子协议，即使其他检查通过也会拒绝握手。

#### `riwo::websocket::upgrade_options::request_validator_t` <a name="upgrade-options-request-validator-t"></a>

<!-- signature:riwo.websocket.upgrade-options.request-validator-t -->

同步请求验证回调，通过常量引用接收 `request_info`。返回空验证结果以继续握手，或返回拒绝信息以立即响应。

#### `riwo::websocket::upgrade_options::origin_validator_t` <a name="upgrade-options-origin-validator-t"></a>

<!-- signature:riwo.websocket.upgrade-options.origin-validator-t -->

同步来源验证回调，接收 `Origin` 头字段的可选视图。该视图仅在回调期间有效。

#### `riwo::websocket::upgrade_options::async_request_validator_t` <a name="upgrade-options-async-request-validator-t"></a>

<!-- signature:riwo.websocket.upgrade-options.async-request-validator-t -->

可等待的请求验证回调。对请求引用的访问应限制在此次等待的任务内。

#### `riwo::websocket::upgrade_options::async_origin_validator_t` <a name="upgrade-options-async-origin-validator-t"></a>

<!-- signature:riwo.websocket.upgrade-options.async-origin-validator-t -->

可等待的来源验证回调。它接收一个自持有的可选字符串，协程挂起后仍可使用其中的内容。

#### `riwo::websocket::upgrade_options::subprotocol_selector_t` <a name="upgrade-options-subprotocol-selector-t"></a>

<!-- signature:riwo.websocket.upgrade-options.subprotocol-selector-t -->

从客户端提出的子协议中选择一个名称，或返回空的 `optional`。候选名称仅在回调期间借用。

#### `riwo::websocket::upgrade_options::extension_selector_t` <a name="upgrade-options-extension-selector-t"></a>

<!-- signature:riwo.websocket.upgrade-options.extension-selector-t -->

根据客户端提供的扩展选择响应项。返回值须通过客户端提议和服务端扩展策略的校验。

#### `riwo::websocket::upgrade_options::async_subprotocol_selector_t` <a name="upgrade-options-async-subprotocol-selector-t"></a>

<!-- signature:riwo.websocket.upgrade-options.async-subprotocol-selector-t -->

可等待的子协议选择回调。仅在本次回调完成前使用借用的请求和候选名称。

#### `riwo::websocket::upgrade_options::async_extension_selector_t` <a name="upgrade-options-async-extension-selector-t"></a>

<!-- signature:riwo.websocket.upgrade-options.async-extension-selector-t -->

可等待的扩展选择回调。仅在本次回调完成前使用借用的请求和候选扩展。

#### `riwo::websocket::upgrade_options::request_validator` <a name="upgrade-options-request-validator"></a>

<!-- signature:riwo.websocket.upgrade-options.request-validator -->

可选的同步请求验证器，在来源验证和协商选择之前执行。

#### `riwo::websocket::upgrade_options::origin_validator` <a name="upgrade-options-origin-validator"></a>

<!-- signature:riwo.websocket.upgrade-options.origin-validator -->

可选的同步来源验证器。请求没有 `Origin` 头字段时，传入空的 `optional`。

#### `riwo::websocket::upgrade_options::async_request_validator` <a name="upgrade-options-async-request-validator"></a>

<!-- signature:riwo.websocket.upgrade-options.async-request-validator -->

异步升级时可额外指定的请求验证器。同步验证成功后才会调用它。

#### `riwo::websocket::upgrade_options::async_origin_validator` <a name="upgrade-options-async-origin-validator"></a>

<!-- signature:riwo.websocket.upgrade-options.async-origin-validator -->

异步升级时可额外指定的来源验证器。若存在 `Origin` 字段，它会收到字段值的副本。

#### `riwo::websocket::upgrade_options::subprotocol_selector` <a name="upgrade-options-subprotocol-selector"></a>

<!-- signature:riwo.websocket.upgrade-options.subprotocol-selector -->

替换默认的子协议选择逻辑。不能与 `async_subprotocol_selector` 同时设置。

#### `riwo::websocket::upgrade_options::extension_selector` <a name="upgrade-options-extension-selector"></a>

<!-- signature:riwo.websocket.upgrade-options.extension-selector -->

替换默认的扩展协商逻辑。不能与 `async_extension_selector` 同时设置。

#### `riwo::websocket::upgrade_options::async_subprotocol_selector` <a name="upgrade-options-async-subprotocol-selector"></a>

<!-- signature:riwo.websocket.upgrade-options.async-subprotocol-selector -->

异步选择子协议，与 `subprotocol_selector` 二选一。同步升级不接受异步选择器。

#### `riwo::websocket::upgrade_options::async_extension_selector` <a name="upgrade-options-async-extension-selector"></a>

<!-- signature:riwo.websocket.upgrade-options.async-extension-selector -->

异步选择扩展，与 `extension_selector` 二选一。同步升级不接受异步选择器。

### `upgrade_result` <a name="members-server-upgrade-result"></a>

#### `riwo::websocket::upgrade_result::subprotocol` <a name="upgrade-result-subprotocol"></a>

<!-- signature:riwo.websocket.upgrade-result.subprotocol -->

保存选中的子协议名称。未选择子协议时为空。

#### `riwo::websocket::upgrade_result::extensions` <a name="upgrade-result-extensions"></a>

<!-- signature:riwo.websocket.upgrade-result.extensions -->

保存最终协商的扩展及其参数。

### `basic_accept_result` <a name="members-server-basic-accept-result"></a>

#### `riwo::websocket::basic_accept_result::executor_type` <a name="accept-result-executor-type"></a>

<!-- signature:riwo.websocket.accept-result.executor-type -->

服务端接受的流使用的执行器模板参数。

#### `riwo::websocket::basic_accept_result::executor_t` <a name="accept-result-executor-t"></a>

<!-- signature:riwo.websocket.accept-result.executor-t -->

`executor_type` 的别名。

#### `riwo::websocket::basic_accept_result::stream_t` <a name="accept-result-stream-t"></a>

<!-- signature:riwo.websocket.accept-result.stream-t -->

使用已接受连接的执行器类型的流特化。

#### `riwo::websocket::basic_accept_result::stream` <a name="accept-result-stream"></a>

<!-- signature:riwo.websocket.accept-result.stream -->

升级成功时持有已接受的流。使用前应先检查操作完成时返回的错误码。

#### `riwo::websocket::basic_accept_result::request` <a name="accept-result-request"></a>

<!-- signature:riwo.websocket.accept-result.request -->

保存握手请求元数据的副本。

#### `riwo::websocket::basic_accept_result::handshake` <a name="accept-result-handshake"></a>

<!-- signature:riwo.websocket.accept-result.handshake -->

保存协商得到的子协议和扩展信息。

#### `riwo::websocket::basic_accept_result::basic_accept_result` <a name="accept-result-constructor-metadata"></a>

<!-- signature:riwo.websocket.accept-result.constructor-metadata -->

将流、请求元数据和握手元数据移入结果对象。

#### `riwo::websocket::basic_accept_result::basic_accept_result` <a name="accept-result-constructor-stream"></a>

<!-- signature:riwo.websocket.accept-result.constructor-stream -->

将流移入结果对象。请求和握手元数据保留默认值。

#### `riwo::websocket::basic_accept_result::basic_accept_result` <a name="accept-result-constructor-executor"></a>

<!-- signature:riwo.websocket.accept-result.constructor-executor -->

使用兼容的执行器构造一个尚未打开的流，并将元数据设为默认值。

## 相关页面 <a name="related"></a>

- [WebSocket echo 服务端示例](server-example.md)
- [构建 WebSocket echo 客户端](echo.md)
- [WebSocket stream 消息、帧与关闭](stream-api.md)
- [WebSocket 客户端握手与消息](client-api.md)
- [HTTP 请求处理与响应](../http/server-api.md)
