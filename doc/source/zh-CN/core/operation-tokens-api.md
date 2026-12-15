完成令牌决定异步操作如何返回结果。Riwo 提供 awaitable、future、同步、分离执行、延迟启动、元组、错误、取消和超时适配形式。示例将这些值作为异步操作的最后一个参数。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/operation/tokens.h>`, `<riwo/core/operation/redirect_time.h>`, `<riwo/core/operation/token_tools.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 <a name="declarations"></a>

直接使用令牌对象。以下是常见形式。

```cpp
auto response = co_await stream.read<>(riwo::use_awaitable);
auto pending = watcher->wait(riwo::redirect_time(riwo::use_future, 2s));
auto receipt = publisher.publish(bytes, riwo::use_sync);
```

使用管道运算符前需引入 `riwo::operators::operator|`。表达式不够清晰时，也可使用等价的命名函数和适配器。

### 选择结果形式 <a name="result-tokens"></a>

#### `use_basic_awaitable_t<Exec>` <a name="use-basic-awaitable"></a>

<!-- signature:riwo.core.operation.use-basic-awaitable -->

包装 Asio 的 awaitable 令牌，使完成回调中的 `error_code` 以异常形式传递。操作需要指定执行器类型时选择 `Exec`。

#### `use_awaitable_t` <a name="use-awaitable"></a>

<!-- signature:riwo.core.operation.use-awaitable -->

使用默认执行器的 awaitable 令牌类型。将 `use_awaitable` 令牌传给异步操作，并通过 `co_await` 获取结果。

#### `use_awaitable` <a name="use-awaitable-value"></a>

<!-- signature:riwo.core.operation.use-awaitable-value -->

可直接使用的 awaitable 完成令牌。Riwo 会适配底层 Asio 令牌，让采用常见 `error_code` 完成签名的操作在失败时抛出异常。

#### `use_basic_future_t<Allocator>` <a name="use-basic-future"></a>

<!-- signature:riwo.core.operation.use-basic-future -->

包装 Asio 的 future 令牌并携带指定分配器。操作报告的 `error_code` 会转换为 future 中保存的异常。

#### `use_future_t` <a name="use-future"></a>

<!-- signature:riwo.core.operation.use-future -->

使用默认分配器的 future 令牌类型。需要让操作返回 `std::future` 时使用。

#### `use_future` <a name="use-future-value"></a>

<!-- signature:riwo.core.operation.use-future-value -->

可直接使用的 future 完成令牌。返回的 future 保存操作结果，系统错误则以异常形式保存。

### 同步执行或延迟启动 <a name="execution-tokens"></a>

#### `detached_t` <a name="detached-type"></a>

<!-- signature:riwo.core.operation.detached-type -->

请求分离完成时使用的类型。操作启动后不会向调用方返回结果。

#### `detached` <a name="detached"></a>

<!-- signature:riwo.core.operation.detached -->

启动异步操作并丢弃完成结果。操作结束前，必须保证操作使用的状态仍然有效。

#### `deferred_t` <a name="deferred-type"></a>

<!-- signature:riwo.core.operation.deferred-type -->

请求延迟启动时使用的类型。操作可以依照 Asio 延迟令牌规则继续组合或稍后启动。

#### `deferred` <a name="deferred"></a>

<!-- signature:riwo.core.operation.deferred -->

请求异步操作延迟启动。操作需要由后续组合步骤启动时使用。

#### `use_sync_t` <a name="use-sync-type"></a>

<!-- signature:riwo.core.operation.use-sync-type -->

Riwo 的同步完成令牌类型。支持同步令牌的 Riwo 操作会直接返回结果。

#### `use_sync` <a name="use-sync"></a>

<!-- signature:riwo.core.operation.use-sync -->

在支持同步完成令牌的 Riwo 操作中选择直接返回结果的形式。消息总线同步发布和运行时辅助函数等 API 支持此令牌。

### 适配完成参数 <a name="completion-adapters"></a>

#### `as_tuple_t<CompletionToken>` <a name="as-tuple-type"></a>

<!-- signature:riwo.core.operation.as-tuple-type -->

适配后的令牌类型，会将操作的完成参数收集到元组中，并保留包装令牌的结果策略。

#### `partial_as_tuple` <a name="partial-as-tuple"></a>

<!-- signature:riwo.core.operation.partial-as-tuple -->

部分适配器类型，用于在后续组合步骤中对完成令牌应用 `as_tuple`。

#### `as_tuple` <a name="as-tuple"></a>

<!-- signature:riwo.core.operation.as-tuple -->

适配包装的令牌，使完成参数（包括 `error_code`）以元组形式一起返回。与 `use_awaitable` 配合时，协程可以检查错误值，而不是因该错误抛出异常。

#### `redirect_error_t<Token>` <a name="redirect-error-type"></a>

<!-- signature:riwo.core.operation.redirect-error-type -->

Asio `redirect_error` 返回的适配令牌类型。它通过引用写入错误码，并从完成参数中移除该错误码。

#### `cancellation_slot_binder<Token, CancellationSlot>` <a name="cancellation-slot-binder"></a>

<!-- signature:riwo.core.operation.cancellation-slot-binder -->

适配后的令牌类型，会把取消槽关联到包装的完成令牌。操作可以通过该槽接收取消信号。

### 添加超时 <a name="timeout-adapter"></a>

#### `redirect_time_t<Token>` <a name="redirect-time-type"></a>

<!-- signature:riwo.core.operation.redirect-time-type -->

为完成令牌包装超时。类型提供 `token_t`、被包装的令牌，以及以 `milliseconds` 保存的超时。

#### `token_t` <a name="redirect-time-token-type"></a>

<!-- signature:riwo.core.operation.redirect-time-token-type -->

表示被包装的完成令牌类型。

#### `通过时长构造` <a name="redirect-time-duration-constructor"></a>

<!-- signature:riwo.core.operation.redirect-time-duration-constructor -->

保存完成令牌，并将相对时长转换为毫秒。

#### `通过时间点构造` <a name="redirect-time-time-point-constructor"></a>

<!-- signature:riwo.core.operation.redirect-time-time-point-constructor -->

保存完成令牌，并计算相对于 `system_clock::now()` 的非负超时。

#### `token` <a name="redirect-time-token-member"></a>

<!-- signature:riwo.core.operation.redirect-time-token-member -->

被包装的完成令牌。令牌借用的对象须保持有效，直到底层操作结束。

#### `time` <a name="redirect-time-time-member"></a>

<!-- signature:riwo.core.operation.redirect-time-time-member -->

以整毫秒保存的超时值。支持此适配器的操作会在发起时读取该值。

#### `redirect_time(token, duration)` <a name="redirect-time-duration"></a>

<!-- signature:riwo.core.operation.redirect-time-duration -->

为令牌包装相对超时。时长会转换为毫秒，低于一毫秒的余数会被截断。

#### `redirect_time(token, time_point)` <a name="redirect-time-time-point"></a>

<!-- signature:riwo.core.operation.redirect-time-time-point -->

为令牌包装绝对截止时间。截止时间会与 `system_clock::now()` 比较并转换为毫秒，已过期的截止时间会变成零超时。

### 组合令牌适配器 <a name="token-operators"></a>

#### `token \| error` <a name="token-operator-error"></a>

<!-- signature:riwo.core.operation.token-operator-error -->

将操作错误写入 `error_code`。令牌已包含超时时，组合操作会保留该超时。

#### `token \| cancellation_slot` <a name="token-operator-cancellation-slot"></a>

<!-- signature:riwo.core.operation.token-operator-cancellation-slot -->

将取消槽关联到令牌。令牌已包含超时时，绑定取消槽后仍会保留该超时。

#### `token \| duration` <a name="token-operator-duration"></a>

<!-- signature:riwo.core.operation.token-operator-duration -->

为令牌添加相对超时。使用管道形式前需引入 `riwo::operators::operator|`。

#### `token \| time_point` <a name="token-operator-time-point"></a>

<!-- signature:riwo.core.operation.token-operator-time-point -->

为令牌添加绝对截止时间。截止时间遵循 `redirect_time(token, time_point)` 的转换规则。

#### `token \| as_tuple` <a name="token-operator-as-tuple"></a>

<!-- signature:riwo.core.operation.token-operator-as-tuple -->

将元组适配器应用到令牌。它等价于调用 `as_tuple(token)`。

#### `token \| as_expected` <a name="token-operator-as-expected"></a>

<!-- signature:riwo.core.operation.token-operator-as-expected -->

将 expected 适配器应用到令牌。结果类型和支持的令牌见 [riwo::as_expected_t](as-expected.md)。

### 查询已适配的令牌 <a name="token-helpers"></a>

#### `get_associated_redirect_time(token, default_duration)` <a name="get-associated-redirect-time-default"></a>

<!-- signature:riwo.core.operation.get-associated-redirect-time-default -->

令牌带有 redirect-time 超时时返回该超时；否则转换并返回 `def_time`。

#### `get_associated_redirect_time(token)` <a name="get-associated-redirect-time"></a>

<!-- signature:riwo.core.operation.get-associated-redirect-time -->

令牌带有 redirect-time 超时时返回该超时；没有超时时返回零毫秒。

#### `unbound_redirect_time(token)` <a name="unbound-redirect-time"></a>

<!-- signature:riwo.core.operation.unbound-redirect-time -->

令牌带有 redirect-time 适配器时返回其中包装的令牌；否则保留原令牌的值类别并返回。

## 行为 <a name="behavior"></a>

在调用点选择完成令牌，以确定操作的结果形式。`use_awaitable` 用于 `co_await`，`use_future` 返回 future，`use_sync` 在操作支持时直接返回结果，`detached` 则丢弃完成结果。操作必须支持所选令牌，并且异步工作完成前执行上下文必须保持有效。

Riwo 的 awaitable 和 future 令牌会适配以 `error_code` 开头的完成签名。awaitable 操作通过抛出 `std::system_error` 报告错误，future 操作会将异常存入 future。如果调用方需要直接检查错误值，可使用 `as_tuple` 或 `redirect_error`。`as_expected` 会将受支持操作适配为返回 `expected` 值。

`redirect_time` 会将相对超时保存为毫秒，持续时间的小于毫秒部分会被截断。绝对截止时间相对于 `system_clock::now()` 计算，已过期的截止时间会变为零毫秒。该适配器只影响读取 Riwo 超时令牌的操作。

## 错误、取消与生命周期 <a name="errors"></a>

操作如何报告错误取决于其完成签名和所选令牌。awaitable 和 future 适配器会将开头的 `error_code` 转换为异常；`as_tuple`、`redirect_error` 和 `as_expected` 则通过返回值或输出引用暴露错误。操作或处理函数抛出的异常仍遵循该操作的执行器和完成令牌规则。

`redirect_error` 会按引用保存传入的 `error_code`，因此该对象必须比操作存活更久。操作的整个生命周期内，取消槽都必须可用。`detached` 不提供结果通道，因此需要安排单独的错误处理，并确保捕获的状态在完成前保持有效。

## 相关文档 <a name="related"></a>

- [结果与可选值类型](result-types-api.md)
- [riwo::as_expected_t](as-expected.md)
- [error_code_adapter 错误码适配器](error-code-adapter.md)
- [执行调度函数](execution-scheduling-api.md)
- [完成令牌概念与 traits](operation-token-concepts-api.md)
- [Core execution 如何调度任务](execution-model.md)
