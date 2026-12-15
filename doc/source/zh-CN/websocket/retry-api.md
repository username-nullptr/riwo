## 概述 {#overview}

`retry_open()` 在选定的连接失败后重新执行 WebSocket 握手。客户端需要按明确的延迟和重试策略自动重连时可以使用它。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/websocket/retry.h>` 并链接 `Riwo::websocket`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 行为 {#behavior}

## 声明 {#declarations}

以下条目说明重试策略、回调、结果类型和连接重试重载。

## 重试配置 {#configuration}

### `riwo::websocket::retry_open_options` {#retry-options}

{{signature:riwo.websocket.retry-options}}

配置退避参数和事件观察。默认从 500 ms 开始，延迟乘数为 2，上限为 30 秒，并加入最高 20% 的 jitter。`max_attempts == 0` 表示无限重试。需要明确停止条件时应设置有限次数。`decide` 回调覆盖默认决策，`observe` 接收 opening 和 waiting 事件。

### `riwo::websocket::retry_open_context` {#retry-context}

{{signature:riwo.websocket.retry-context}}

描述当前握手尝试或最近一次失败。`attempt` 是已完成的尝试编号，`error` 保存失败，`endpoint` 记录尝试连接的 URL。服务器返回 HTTP 响应时，`http_status` 可用于区分状态码失败。

### `retry_open_decision` {#retry-decision}

{{signature:riwo.websocket.retry-decision}}

返回 `stop()`，表示以当前失败结束；返回 `retry_after(delay)`，表示按指定延迟再试。传给 `retry_after()` 的负延迟会被截为零。

### `suggest_retry_open_delay()` {#suggest-delay}

{{signature:riwo.websocket.suggest-retry-delay}}

依据 `initial_delay`、`multiplier`、`max_delay` 和 `jitter` 计算有上限的指数退避时间。失败次数为零时返回零延迟。无效的 multiplier 和 jitter 分别按 1 和 0 处理。

### `default_retry_open_decision()` {#default-decision}

{{signature:riwo.websocket.default-retry-decision}}

默认对临时网络错误以及 HTTP `408`、`429` 和 `5xx` 重试。遇到取消、WebSocket 协议或握手错误、其他 HTTP 状态码及未知错误类别时停止。因此 TLS 校验错误默认会停止。使用 `decide` 自定义策略。

### 重试事件和回调 {#retry-callbacks}

两个回调都在客户端执行器上运行。保持捕获对象有效直至操作完成，并避免阻塞执行器。

#### `retry_open_event` {#retry-callbacks-retry-event}

{{signature:riwo.websocket.retry-event}}

`opening` 在开始打开连接前发出。`waiting` 在一次尝试失败并决定重试后发出。

#### `retry_open_decider` {#retry-callbacks-retry-decider}

{{signature:riwo.websocket.retry-decider}}

接收失败尝试的上下文与建议等待时间。返回 `stop()` 停止，或返回 `retry_after(delay)` 继续。抛出异常会停止重试。

#### `retry_open_observer` {#retry-callbacks-retry-observer}

{{signature:riwo.websocket.retry-observer}}

接收事件与借用的上下文，重试决定由策略确定。此回调抛出的异常会被实现忽略。

## 带重试的连接 {#retry-open}

### `retry_open()` 与请求对象和选项 {#retry-open-request}

{{signature:riwo.websocket.retry-open.request-options}}

传入 client、`connect_request`、可选重试配置和异步完成令牌。操作返回 `basic_retry_open_result`，成功时包含已打开的 stream，同时记录尝试次数、握手诊断和最后一次失败。每次尝试会重复使用该请求。需要在重试间更新响应头、凭据或 URL 时，使用请求工厂重载。

### `retry_open()` 与请求对象和默认选项 {#retry-open-request-default}

{{signature:riwo.websocket.retry-open.request-default}}

此重载使用默认构造的 `retry_open_options`，其他重试行为相同。

### `retry_open()` 与请求工厂和选项 {#retry-open-factory}

{{signature:riwo.websocket.retry-open.factory-options}}

工厂接收上一次的 `retry_open_context`，可以直接返回请求，也可以返回 awaitable 请求。这样可以刷新凭据或选择其他端点。工厂运行在 client 执行器上。操作接受异步完成令牌，并支持通过关联 cancellation slot 取消。

### `retry_open()` 与请求工厂和默认选项 {#retry-open-factory-default}

{{signature:riwo.websocket.retry-open.factory-default}}

此重载使用默认重试选项，其他请求工厂行为相同。

### `basic_retry_open_result` {#retry-result}

{{signature:riwo.websocket.retry-result}}

持有结果 stream，并记录 `attempts`、最近一次打开诊断和 `last_failure`。先检查完成错误。失败时结果仍会包含诊断信息，以说明尝试的 URL 和收到的响应。

## 取消 {#cancellation}

`retry_open()` 使用异步完成令牌，并在握手或两次尝试的等待期间检查取消状态。操作完成前应保持 client 有效。通过 `max_attempts` 或自定义决策回调限制重连操作。

## 错误 {#errors}

策略停止重试或达到次数上限时，操作以最后一次连接或握手错误完成。取消通过异步完成令牌报告。

## 成员、重载与值 {#member-reference}

### `retry_open_event` {#members-retry-retry-open-event}

#### `riwo::websocket::retry_open_event::opening` {#retry-event-opening}

{{signature:riwo.websocket.retry-event.opening}}

在计数并开始一次握手尝试之前发送。

#### `riwo::websocket::retry_open_event::waiting` {#retry-event-waiting}

{{signature:riwo.websocket.retry-event.waiting}}

open 失败且策略决定再次尝试时发送，此时重试计时器尚未启动。

### `retry_open_context` {#members-retry-retry-open-context}

#### `riwo::websocket::retry_open_context::attempt` {#retry-context-attempt}

{{signature:riwo.websocket.retry-context.attempt}}

从 1 开始的握手尝试编号。首次调用请求工厂时，上下文中的该值默认为 0。

#### `riwo::websocket::retry_open_context::error` {#retry-context-error}

{{signature:riwo.websocket.retry-context.error}}

失败对应的错误码。opening 事件的错误码初始为空。

#### `riwo::websocket::retry_open_context::endpoint` {#retry-context-endpoint}

{{signature:riwo.websocket.retry-context.endpoint}}

保存正在打开的端点，或失败后握手诊断记录的端点。

#### `riwo::websocket::retry_open_context::http_status` {#retry-context-http-status}

{{signature:riwo.websocket.retry-context.http-status}}

若失败的尝试已收到响应头，则保存 HTTP 状态。

### `retry_open_decision` {#members-retry-retry-open-decision}

#### `riwo::websocket::retry_open_decision::retry` {#retry-decision-retry}

{{signature:riwo.websocket.retry-decision.retry}}

为 true 且重试次数与取消状态允许时，安排下一次尝试。

#### `riwo::websocket::retry_open_decision::delay` {#retry-decision-delay}

{{signature:riwo.websocket.retry-decision.delay}}

下次尝试前的等待时间。重试循环将负数视为零。

#### `riwo::websocket::retry_open_decision::stop` {#retry-decision-stop}

{{signature:riwo.websocket.retry-decision.stop}}

创建立即停止重试的决定。

#### `riwo::websocket::retry_open_decision::retry_after` {#retry-decision-retry-after}

{{signature:riwo.websocket.retry-decision.retry-after}}

创建继续重试的决定，并将负等待时间截为零。

### `retry_open_options` {#members-retry-retry-open-options}

#### `riwo::websocket::retry_open_options::initial_delay` {#retry-options-initial-delay}

{{signature:riwo.websocket.retry-options.initial-delay}}

首次失败后加入抖动前的建议等待时间，默认 500 毫秒。负值按零处理。

#### `riwo::websocket::retry_open_options::max_delay` {#retry-options-max-delay}

{{signature:riwo.websocket.retry-options.max-delay}}

抖动后的建议等待时间上限。若小于非负的初始等待时间，则用初始等待时间作为上限。

#### `riwo::websocket::retry_open_options::multiplier` {#retry-options-multiplier}

{{signature:riwo.websocket.retry-options.multiplier}}

建议等待时间的增长因子，默认为 2。小于 1 或非有限值按 1 处理。

#### `riwo::websocket::retry_open_options::jitter` {#retry-options-jitter}

{{signature:riwo.websocket.retry-options.jitter}}

建议等待时间的相对抖动幅度，默认 0.2。超出 [0, 1] 的值按零处理。

#### `riwo::websocket::retry_open_options::max_attempts` {#retry-options-max-attempts}

{{signature:riwo.websocket.retry-options.max-attempts}}

最多打开次数，包含首次尝试。零表示由重试策略和取消状态决定。

#### `riwo::websocket::retry_open_options::decide` {#retry-options-decide}

{{signature:riwo.websocket.retry-options.decide}}

可选的自定义策略函数，接收失败上下文与建议等待时间。留空则使用默认决策。

#### `riwo::websocket::retry_open_options::observe` {#retry-options-observe}

{{signature:riwo.websocket.retry-options.observe}}

可选的 opening 与 waiting 事件回调。事件上下文借用至回调返回。

### `basic_retry_open_result` {#members-retry-basic-retry-open-result}

#### `riwo::websocket::basic_retry_open_result::executor_type` {#retry-result-executor-type}

{{signature:riwo.websocket.retry-result.executor-type}}

表示执行器模板参数。

#### `riwo::websocket::basic_retry_open_result::executor_t` {#retry-result-executor-t}

{{signature:riwo.websocket.retry-result.executor-t}}

executor_type 的别名。

#### `riwo::websocket::basic_retry_open_result::stream_t` {#retry-result-stream-t}

{{signature:riwo.websocket.retry-result.stream-t}}

使用 `executor_t` 特化 basic_stream。

#### `riwo::websocket::basic_retry_open_result::diagnostics_t` {#retry-result-diagnostics-t}

{{signature:riwo.websocket.retry-result.diagnostics-t}}

使用 `executor_t` 特化 basic_open_diagnostics。

#### `riwo::websocket::basic_retry_open_result::basic_retry_open_result` {#retry-result-basic-retry-open-result}

{{signature:riwo.websocket.retry-result.basic-retry-open-result}}

使用 exec 构造尚未打开的结果流。尝试计数从零开始。

#### `riwo::websocket::basic_retry_open_result::get_executor` {#retry-result-get-executor}

{{signature:riwo.websocket.retry-result.get-executor}}

返回结果流的执行器。

#### `riwo::websocket::basic_retry_open_result::stream` {#retry-result-stream}

{{signature:riwo.websocket.retry-result.stream}}

成功时拥有已打开的流。使用前应检查完成错误码。

#### `riwo::websocket::basic_retry_open_result::attempts` {#retry-result-attempts}

{{signature:riwo.websocket.retry-result.attempts}}

统计已启动的握手，包括最终成功的尝试。请求工厂失败时，该值可能仍为零。

#### `riwo::websocket::basic_retry_open_result::diagnostics` {#retry-result-diagnostics}

{{signature:riwo.websocket.retry-result.diagnostics}}

保存最近一次完成的打开尝试的诊断信息。

#### `riwo::websocket::basic_retry_open_result::last_failure` {#retry-result-last-failure}

{{signature:riwo.websocket.retry-result.last-failure}}

保存最近一次失败尝试或相关终止错误。若之前可能失败，即使最终成功也可检查此字段。

### 自由函数与常量 {#members-retry-websocket}

#### `riwo::websocket::retry_open_result` {#retry-result-alias}

{{signature:riwo.websocket.retry-result.alias}}

basic_retry_open_result 的默认执行器特化。

### 概念约束 {#members-retry-concepts}

#### `riwo::websocket::concepts::retry_open_request_factory` {#retry-open-request-factory}

{{signature:riwo.websocket.retry-open.request-factory}}

请求工厂接收上一轮失败上下文的 const 引用，直接或经 awaitable 返回 connect_request。首次调用传入默认构造的上下文。

#### `riwo::websocket::concepts::retry_open_token` {#retry-open-token}

{{signature:riwo.websocket.retry-open.token}}

将 retry_open() 限定为接收 `error_code` 和重试结果的异步完成令牌。detached 令牌及其包装形式均不可用。

## 相关页面 {#related}

- {{page:api.websocket.client}}
- {{page:api.websocket.stream}}
- {{page:websocket.example.echo}}
