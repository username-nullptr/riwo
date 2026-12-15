使用 WebSocket `server` 按路径分派连接。接受连接后，处理函数可以取得流、握手请求信息和协商结果。

## 头文件与 CMake {#header-and-cmake}

包含 `<riwo/websocket/server.h>`，并链接已安装的 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 声明 {#declarations}

### `riwo::websocket::basic_server` {#server}

`<riwo/websocket/server.h>`

{{signature:riwo.websocket.server}}

`basic_server` 类借助 HTTP 服务端接受 WebSocket 连接。`server` 是默认 TCP 特化。绑定端点并注册连接处理函数后，调用 `start()` 并运行 I/O 上下文。应用既可通过 `accept(token)` 等待连接，也可通过 `on_connection()` 按路径分派连接。

### `riwo::websocket::basic_server::on_connection` {#server-on-connection}

`<riwo/websocket/server.h>`

{{signature:riwo.websocket.server.on-connection}}

将 `path` 上的连接交给处理函数。处理函数接收 `accept_result_t`，返回结果类型为 `void` 的可等待对象。可通过 `options` 设置该路由的握手规则。`on_default()` 用于接收其他路径上的连接。函数返回服务端自身的引用。

### `riwo::websocket::upgrade_options` {#upgrade-options}

`<riwo/websocket/server.h>`

{{signature:riwo.websocket.upgrade-options}}

配置握手验证、子协议与扩展选择、响应头和流限制。`handshake_timeout` 默认为 30 秒。若要求特定子协议，将它加入 `supported_subprotocols`，并设置 `require_subprotocol` 为 `true`。选择器和验证器都有同步和异步形式。

### `riwo::websocket::basic_accept_result` {#accept-result}

`<riwo/websocket/server.h>`

{{signature:riwo.websocket.accept-result}}

包含 `stream`、`request` 和 `handshake`。可通过 `request.path` 和 `request.request_headers` 查看握手请求，通过 `handshake.subprotocol` 和 `handshake.extensions` 查看协商结果，通过 `stream` 读写应用消息。

## 握手请求与结果 {#handshake-data}

### `riwo::websocket::request_info` {#request-info}

{{signature:riwo.websocket.request-info}}

服务端拥有传给验证器和选择器的请求数据。`method`、`version`、`target` 和 `path` 描述握手请求。`request_headers`、`query_parameters` 和 `path_arguments` 保存解析后的头字段及参数。`remote_endpoint` 和 `local_endpoint` 提供套接字端点，`remote_address` 和 `remote_port` 则提供文本形式的远端地址和端口。

### `riwo::websocket::upgrade_rejection` {#upgrade-rejection}

{{signature:riwo.websocket.upgrade-rejection}}

请求验证器或来源验证器可返回此对象，以状态码、响应头和消息体拒绝握手。握手实现会生成协议专用响应头，因此会清除调用者传入的 WebSocket 握手头。若拒绝状态码无效，将改用 `500 Internal Server Error`。

### `upgrade_validation_result` {#upgrade-validation-result}

{{signature:riwo.websocket.upgrade-validation-result}}

空 optional 表示接受请求，非空值提供 HTTP 拒绝响应。同步回调接收的请求数据只在回调期间有效。异步来源验证器接收自有的 optional 字符串。

### `riwo::websocket::upgrade_result` {#upgrade-result}

{{signature:riwo.websocket.upgrade-result}}

记录最终选择的子协议和扩展。握手完成后，服务端会将此对象放入 `basic_accept_result::handshake`。

## 在 HTTP 交换上执行升级 {#upgrade-functions}

### `is_upgrade_request()` {#is-upgrade-request}

{{signature:riwo.websocket.is-upgrade-request}}

检查 HTTP 服务端交换是否包含 WebSocket 握手请求。HTTP/1 检查 `GET`、`Connection: Upgrade` 和 `Upgrade: websocket`。HTTP/2 检查 `CONNECT` 方法及值为 `websocket` 的扩展协议。

### 使用默认选项的 `upgrade()` {#upgrade-default}

{{signature:riwo.websocket.upgrade-default}}

使用默认 `upgrade_options` 在已有 HTTP 交换上执行 WebSocket 握手。异步操作完成前，交换对象必须保持有效。成功结果拥有已打开的流和握手请求信息。

### 使用选项的 `upgrade()` {#upgrade-options-overload}

{{signature:riwo.websocket.upgrade-with-options}}

此重载可配置验证器、子协议与扩展选择、响应头和流限制。异步形式接受非 detached 的完成令牌，使调用者可以处理握手结果。`handshake_timeout` 限制操作时长。

### `riwo::websocket::server` {#server-alias}

{{signature:riwo.websocket.server.alias}}

使用这个别名可直接引用 {{api:riwo.websocket.server}} 的默认特化。

### `riwo::websocket::accept_result` {#accept-result-alias}

{{signature:riwo.websocket.accept-result.alias}}

使用这个别名可直接引用 {{api:riwo.websocket.accept-result}} 的默认特化。

## 用法 {#behavior}

回显示例把 `riwo.echo.v1` 加入 `supported_subprotocols`，要求匹配，并把这些选项绑定到 `/echo` 路由。对端提议匹配的子协议且握手成功后，处理函数会收到已连接的流。如需复用已有 HTTP 处理函数，可通过 `is_upgrade_request(exchange)` 判断握手请求，再调用 `upgrade(exchange, options, token)` 执行握手。

{{snippet:websocket.server.subprotocol}}

## 错误 {#errors}

验证器返回 `upgrade_rejection` 时，服务端用其状态码、头字段和消息体发送拒绝响应。拒绝响应成功发出后，升级操作报告 `errc::handshake_rejected`。要求子协议却没有协商出匹配值时，报告 `errc::unsupported_subprotocol`。无效选择器、握手超时和不支持的扩展也会使操作失败。调用 `stop()` 会终止待完成的 `accept()`，并报告 `asio::error::operation_aborted`。

## 成员、重载与值 {#member-reference}

### `request_info` {#members-server-request-info}

#### `riwo::websocket::request_info::method` {#request-info-method}

{{signature:riwo.websocket.request-info.method}}

握手请求的 HTTP 方法。HTTP/1 的升级请求使用 GET，HTTP/2 的扩展连接请求使用 CONNECT。

#### `riwo::websocket::request_info::version` {#request-info-version}

{{signature:riwo.websocket.request-info.version}}

发起升级的 HTTP 交换所用的协议版本。

#### `riwo::websocket::request_info::target` {#request-info-target}

{{signature:riwo.websocket.request-info.target}}

保存原始请求目标，包含其中的查询字符串。

#### `riwo::websocket::request_info::path` {#request-info-path}

{{signature:riwo.websocket.request-info.path}}

保存解析后的请求路径。

#### `riwo::websocket::request_info::request_headers` {#request-info-request-headers}

{{signature:riwo.websocket.request-info.request-headers}}

保存解析后的请求头字段。

#### `riwo::websocket::request_info::query_parameters` {#request-info-query-parameters}

{{signature:riwo.websocket.request-info.query-parameters}}

保存从请求目标中解析出的查询参数。

#### `riwo::websocket::request_info::path_arguments` {#request-info-path-arguments}

{{signature:riwo.websocket.request-info.path-arguments}}

保存所匹配的路由捕获的路径参数。

#### `riwo::websocket::request_info::remote_endpoint` {#request-info-remote-endpoint}

{{signature:riwo.websocket.request-info.remote-endpoint}}

对端的 TCP 端点，由传输层提供。

#### `riwo::websocket::request_info::local_endpoint` {#request-info-local-endpoint}

{{signature:riwo.websocket.request-info.local-endpoint}}

本地 TCP 端点，由传输层提供。

#### `riwo::websocket::request_info::remote_address` {#request-info-remote-address}

{{signature:riwo.websocket.request-info.remote-address}}

传输层提供的远端地址的文本形式。

#### `riwo::websocket::request_info::remote_port` {#request-info-remote-port}

{{signature:riwo.websocket.request-info.remote-port}}

远端端口。`request_info` 尚未填充时，该字段默认为 0。

### `upgrade_rejection` {#members-server-upgrade-rejection}

#### `riwo::websocket::upgrade_rejection::status` {#upgrade-rejection-status}

{{signature:riwo.websocket.upgrade-rejection.status}}

拒绝握手时返回的 HTTP 状态，默认为 `forbidden`（403）。若指定的拒绝状态无效，服务端改用 500。

#### `riwo::websocket::upgrade_rejection::headers` {#upgrade-rejection-headers}

{{signature:riwo.websocket.upgrade-rejection.headers}}

拒绝响应的附加头字段。握手协议所需的字段由握手实现负责生成。

#### `riwo::websocket::upgrade_rejection::body` {#upgrade-rejection-body}

{{signature:riwo.websocket.upgrade-rejection.body}}

保存拒绝握手时发送的响应体。

### `upgrade_options` {#members-server-upgrade-options}

#### `riwo::websocket::upgrade_options::stream` {#upgrade-options-stream}

{{signature:riwo.websocket.upgrade-options.stream}}

为接受的流指定配置。缓冲区、Ping 或压缩设置无效时，服务端会拒绝升级。

#### `riwo::websocket::upgrade_options::handshake_timeout` {#upgrade-options-handshake-timeout}

{{signature:riwo.websocket.upgrade-options.handshake-timeout}}

握手允许使用的总时间，包括等待异步验证器和选择器的时间。

#### `riwo::websocket::upgrade_options::supported_subprotocols` {#upgrade-options-supported-subprotocols}

{{signature:riwo.websocket.upgrade-options.supported-subprotocols}}

默认选择器允许的子协议。默认按客户端提供的顺序选择双方都接受的第一个子协议。

#### `riwo::websocket::upgrade_options::supported_extensions` {#upgrade-options-supported-extensions}

{{signature:riwo.websocket.upgrade-options.supported-extensions}}

针对客户端所列扩展采用的协商策略。若协商结果不受支持，服务端会拒绝升级。

#### `riwo::websocket::upgrade_options::response_headers` {#upgrade-options-response-headers}

{{signature:riwo.websocket.upgrade-options.response-headers}}

握手成功时附加到响应中的头字段。握手实现会自行生成协议所需的字段。

#### `riwo::websocket::upgrade_options::require_subprotocol` {#upgrade-options-require-subprotocol}

{{signature:riwo.websocket.upgrade-options.require-subprotocol}}

设为 `true` 时，如果未选中子协议，即使其他检查通过也会拒绝握手。

#### `riwo::websocket::upgrade_options::request_validator_t` {#upgrade-options-request-validator-t}

{{signature:riwo.websocket.upgrade-options.request-validator-t}}

同步请求验证回调，通过常量引用接收 `request_info`。返回空验证结果以继续握手，或返回拒绝信息以立即响应。

#### `riwo::websocket::upgrade_options::origin_validator_t` {#upgrade-options-origin-validator-t}

{{signature:riwo.websocket.upgrade-options.origin-validator-t}}

同步来源验证回调，接收 `Origin` 头字段的可选视图。该视图仅在回调期间有效。

#### `riwo::websocket::upgrade_options::async_request_validator_t` {#upgrade-options-async-request-validator-t}

{{signature:riwo.websocket.upgrade-options.async-request-validator-t}}

可等待的请求验证回调。对请求引用的访问应限制在此次等待的任务内。

#### `riwo::websocket::upgrade_options::async_origin_validator_t` {#upgrade-options-async-origin-validator-t}

{{signature:riwo.websocket.upgrade-options.async-origin-validator-t}}

可等待的来源验证回调。它接收一个自持有的可选字符串，协程挂起后仍可使用其中的内容。

#### `riwo::websocket::upgrade_options::subprotocol_selector_t` {#upgrade-options-subprotocol-selector-t}

{{signature:riwo.websocket.upgrade-options.subprotocol-selector-t}}

从客户端提出的子协议中选择一个名称，或返回空的 `optional`。候选名称仅在回调期间借用。

#### `riwo::websocket::upgrade_options::extension_selector_t` {#upgrade-options-extension-selector-t}

{{signature:riwo.websocket.upgrade-options.extension-selector-t}}

根据客户端提供的扩展选择响应项。返回值须通过客户端提议和服务端扩展策略的校验。

#### `riwo::websocket::upgrade_options::async_subprotocol_selector_t` {#upgrade-options-async-subprotocol-selector-t}

{{signature:riwo.websocket.upgrade-options.async-subprotocol-selector-t}}

可等待的子协议选择回调。仅在本次回调完成前使用借用的请求和候选名称。

#### `riwo::websocket::upgrade_options::async_extension_selector_t` {#upgrade-options-async-extension-selector-t}

{{signature:riwo.websocket.upgrade-options.async-extension-selector-t}}

可等待的扩展选择回调。仅在本次回调完成前使用借用的请求和候选扩展。

#### `riwo::websocket::upgrade_options::request_validator` {#upgrade-options-request-validator}

{{signature:riwo.websocket.upgrade-options.request-validator}}

可选的同步请求验证器，在来源验证和协商选择之前执行。

#### `riwo::websocket::upgrade_options::origin_validator` {#upgrade-options-origin-validator}

{{signature:riwo.websocket.upgrade-options.origin-validator}}

可选的同步来源验证器。请求没有 `Origin` 头字段时，传入空的 `optional`。

#### `riwo::websocket::upgrade_options::async_request_validator` {#upgrade-options-async-request-validator}

{{signature:riwo.websocket.upgrade-options.async-request-validator}}

异步升级时可额外指定的请求验证器。同步验证成功后才会调用它。

#### `riwo::websocket::upgrade_options::async_origin_validator` {#upgrade-options-async-origin-validator}

{{signature:riwo.websocket.upgrade-options.async-origin-validator}}

异步升级时可额外指定的来源验证器。若存在 `Origin` 字段，它会收到字段值的副本。

#### `riwo::websocket::upgrade_options::subprotocol_selector` {#upgrade-options-subprotocol-selector}

{{signature:riwo.websocket.upgrade-options.subprotocol-selector}}

替换默认的子协议选择逻辑。不能与 `async_subprotocol_selector` 同时设置。

#### `riwo::websocket::upgrade_options::extension_selector` {#upgrade-options-extension-selector}

{{signature:riwo.websocket.upgrade-options.extension-selector}}

替换默认的扩展协商逻辑。不能与 `async_extension_selector` 同时设置。

#### `riwo::websocket::upgrade_options::async_subprotocol_selector` {#upgrade-options-async-subprotocol-selector}

{{signature:riwo.websocket.upgrade-options.async-subprotocol-selector}}

异步选择子协议，与 `subprotocol_selector` 二选一。同步升级不接受异步选择器。

#### `riwo::websocket::upgrade_options::async_extension_selector` {#upgrade-options-async-extension-selector}

{{signature:riwo.websocket.upgrade-options.async-extension-selector}}

异步选择扩展，与 `extension_selector` 二选一。同步升级不接受异步选择器。

### `upgrade_result` {#members-server-upgrade-result}

#### `riwo::websocket::upgrade_result::subprotocol` {#upgrade-result-subprotocol}

{{signature:riwo.websocket.upgrade-result.subprotocol}}

保存选中的子协议名称。未选择子协议时为空。

#### `riwo::websocket::upgrade_result::extensions` {#upgrade-result-extensions}

{{signature:riwo.websocket.upgrade-result.extensions}}

保存最终协商的扩展及其参数。

### `basic_accept_result` {#members-server-basic-accept-result}

#### `riwo::websocket::basic_accept_result::executor_type` {#accept-result-executor-type}

{{signature:riwo.websocket.accept-result.executor-type}}

服务端接受的流使用的执行器模板参数。

#### `riwo::websocket::basic_accept_result::executor_t` {#accept-result-executor-t}

{{signature:riwo.websocket.accept-result.executor-t}}

`executor_type` 的别名。

#### `riwo::websocket::basic_accept_result::stream_t` {#accept-result-stream-t}

{{signature:riwo.websocket.accept-result.stream-t}}

使用已接受连接的执行器类型的流特化。

#### `riwo::websocket::basic_accept_result::stream` {#accept-result-stream}

{{signature:riwo.websocket.accept-result.stream}}

升级成功时持有已接受的流。使用前应先检查操作完成时返回的错误码。

#### `riwo::websocket::basic_accept_result::request` {#accept-result-request}

{{signature:riwo.websocket.accept-result.request}}

保存握手请求元数据的副本。

#### `riwo::websocket::basic_accept_result::handshake` {#accept-result-handshake}

{{signature:riwo.websocket.accept-result.handshake}}

保存协商得到的子协议和扩展信息。

#### `riwo::websocket::basic_accept_result::basic_accept_result` {#accept-result-constructor-metadata}

{{signature:riwo.websocket.accept-result.constructor-metadata}}

将流、请求元数据和握手元数据移入结果对象。

#### `riwo::websocket::basic_accept_result::basic_accept_result` {#accept-result-constructor-stream}

{{signature:riwo.websocket.accept-result.constructor-stream}}

将流移入结果对象。请求和握手元数据保留默认值。

#### `riwo::websocket::basic_accept_result::basic_accept_result` {#accept-result-constructor-executor}

{{signature:riwo.websocket.accept-result.constructor-executor}}

使用兼容的执行器构造一个尚未打开的流，并将元数据设为默认值。

## 相关页面 {#related}

- {{page:websocket.example.server}}
- {{page:websocket.echo}}
- {{page:api.websocket.stream}}
- {{page:api.websocket.client}}
- {{page:api.http.server}}
