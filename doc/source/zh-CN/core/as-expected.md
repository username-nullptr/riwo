在支持的操作上使用 `riwo::as_expected(token)`，可将错误和结果一并放入 expected 值。内层令牌仍决定通过 awaitable、future 或其他方式交付结果。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/operation/as_expected.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

异步适配器要求每条完成签名的首个参数在移除 cv 和引用限定符后为 `riwo::error_code`。没有后续参数时，结果为 `riwo::expected<void, riwo::error_code>`；后续只有一个参数时，结果保存该参数退化后的类型；有多个参数时，结果保存由这些退化类型构成的元组。结果的交付时间和执行位置由内层令牌决定。对于支持 Riwo 同步 expected 令牌的操作，可传入 `as_expected(riwo::use_sync)` 直接取得 expected。

例如，在文件系统监视器的执行器运行期间可这样等待事件。

```cpp
auto result = co_await watcher.wait(riwo::as_expected(riwo::use_awaitable));
if( result )
{
	handle_changes(*result);
}
else
{
	handle_error(result.error());
}
```

此片段假设监视器已注册路径，两个处理函数由应用提供。完整调用见[文件系统监视器测试](../../../../test/functional/system/basic.cpp)。

## 错误与生命周期 <a name="errors"></a>

非零完成错误会成为 unexpected 值，保存原错误码。操作通过错误码报告超时或取消时，也走同一路径。访问结果前先检查 expected 是否成功。内层令牌不能使用 `as_tuple`，因为两个适配器都会改写同一个完成签名。

## 声明 <a name="declarations"></a>

### `not_as_tuple_p` <a name="not-as-tuple-p"></a>

<!-- signature:riwo.core.operation.as-expected.not-as-tuple-p -->

移除 cv 和引用限定符后排除 Asio 的元组令牌。构造适配器时使用此约束。

### `as_expected_t` <a name="as-expected-type"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected-type -->

保存类型为 `Token` 的内层完成令牌，并在转交前转换所有受支持的完成签名。

### `token_t` <a name="token-t"></a>

<!-- signature:riwo.core.operation.as-expected.token-t -->

表示所保存令牌的类型。

### `token_type` <a name="token-type"></a>

<!-- signature:riwo.core.operation.as-expected.token-type -->

与 `token_t` 等价。

### `default_constructor_tag` <a name="default-constructor-tag"></a>

<!-- signature:riwo.core.operation.as-expected.default-constructor-tag -->

用于选择按值接收令牌的构造函数。省略令牌时使用 `token_t()`。

### `as_expected_t(completion_token)` <a name="as-expected-forwarding-constructor"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected-forwarding-constructor -->

转发参数以初始化内层令牌。参数须满足 `not_as_tuple_p`，且能用于初始化 `token_t`。

### `as_expected_t(tag, completion_token)` <a name="as-expected-default-constructor"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected-default-constructor -->

将传入令牌移入包装对象。无参调用时，对内层令牌进行值初始化。

### `executor_with_default` <a name="executor-with-default"></a>

<!-- signature:riwo.core.operation.as-expected.executor-with-default -->

继承 `InnerExecutor`，并将此 `as_expected_t` 特化设为默认完成令牌。

### `default_completion_token_type` <a name="default-completion-token-type"></a>

<!-- signature:riwo.core.operation.as-expected.default-completion-token-type -->

Asio 为此执行器包装类型选择的默认令牌。

### `default_completion_token_t` <a name="default-completion-token-t"></a>

<!-- signature:riwo.core.operation.as-expected.default-completion-token-t -->

与 `default_completion_token_type` 等价。

### `executor_with_default` <a name="executor-with-default-constructor"></a>

<!-- signature:riwo.core.operation.as-expected.executor-with-default-constructor -->

将可转换为 `InnerExecutor` 的执行器复制到基类。此转换构造函数对包装类型本身不可用。

### `as_default_on_t` <a name="as-default-on-t"></a>

<!-- signature:riwo.core.operation.as-expected.as-default-on-t -->

通过 `executor_with_default` 重新绑定对象的执行器类型。退化后的对象类型须提供 `executor_type` 和 `rebind_executor`。

### `as_default_on` <a name="as-default-on"></a>

<!-- signature:riwo.core.operation.as-expected.as-default-on -->

从转发的对象构造执行器已重新绑定的 I/O 对象。传入右值可让底层对象转移其状态。

### `token` <a name="token"></a>

<!-- signature:riwo.core.operation.as-expected.token -->

通过 `as_expected(token)` 构造时，此成员按值保存内层完成令牌。

### `partial_as_expected` <a name="partial-as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.partial-as-expected -->

可调用的适配器对象类型。直接用作完成令牌时，它会包装发起执行器的默认令牌。

### `operator()` <a name="partial-as-expected-call"></a>

<!-- signature:riwo.core.operation.as-expected.partial-as-expected-call -->

转发参数来构造 `as_expected_t`，其中保存退化后的令牌类型。

### `as_expected` <a name="as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected -->

调用 `as_expected(token)` 可显式传入内层令牌。在支持的操作中直接传入 `as_expected`，会使用执行器的默认令牌。

### `is_as_expected` <a name="is-as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.is-as-expected -->

对 `as_expected_t<T>` 求值为真，对其他类型求值为假。

### `is_as_expected_v` <a name="is-as-expected-v"></a>

<!-- signature:riwo.core.operation.as-expected.is-as-expected-v -->

提供 `is_as_expected<T>::value` 的值。

### `as_expected` <a name="concept-as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.concept-as-expected -->

识别未带 cv 和引用限定符的 `as_expected_t<T>` 特化。

### `as_expected_p` <a name="concept-as-expected-p"></a>

<!-- signature:riwo.core.operation.as-expected.concept-as-expected-p -->

移除 cv 和引用限定符后识别 `as_expected_t<T>`。

## 参见 <a name="related"></a>

- [完成令牌与适配器](operation-tokens-api.md)
- [完成令牌概念与 traits](operation-token-concepts-api.md)
- [结果与可选值类型](result-types-api.md)
- [System 文件系统监视器示例](../system/filesystem-watcher-example.md)
