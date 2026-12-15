完成令牌概念可用于泛型 API，声明其接受哪些令牌形式。traits 提供相同的编译期检查结果，并提供用于检查或解开适配令牌的辅助类型与函数。

## 头文件与 CMake <a name="header-and-cmake"></a>

概念定义在 `<riwo/core/operation/token_concepts.h>` 中。traits 与变量模板定义在 `<riwo/core/operation/token_traits.h>` 中。两个头文件都属于 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

### 匹配完成签名 <a name="signature-matching"></a>

异步操作具有完成签名，例如 `void(riwo::error_code, std::size_t)`。`async_opt_token<Token, Args...>` 检查 Asio 是否接受 `Token` 作为 `void(Args...)` 的完成令牌。已知完成参数时，使用带签名的形式表达约束。

```cpp
using token_t = riwo::use_awaitable_t;

static_assert(riwo::concepts::async_opt_token<
	token_t, riwo::error_code, std::size_t>);
static_assert(riwo::concepts::any_async_opt_token<token_t>);
```

`any_async_opt_token` 适用于无需显式列出完成签名的约束。对于函数类型，trait 会根据函数参数推导签名，并要求返回类型为 `void`。其他令牌类型则按无参数完成形式检查。

`tf` 表示接受超时包装。它允许 API 接受普通异步令牌，也允许接受通过 `redirect_time` 包装的同一令牌。`opt_token` 系列还接受 Riwo 的同步形式，即 `use_sync_t` 和受支持的错误码引用。

### 约束不满足时 <a name="errors"></a>

概念求值为 `false` 时，受它约束的重载不会参与重载决议。对应的 trait 和 `_v` 变量模板可提供编译期布尔结果。排查可调用令牌时，请将其参数与操作的完整完成签名逐一核对。运行时错误、超时结果和取消行为由具体操作定义。

## 声明 <a name="declarations"></a>

### 识别具体令牌类型的概念 <a name="token-type-concepts"></a>

这些概念识别常见的完成令牌和适配器类型。`_p` 形式在检查前移除 `const`、`volatile` 和引用限定符。

#### `use_awaitable` <a name="concept-use-awaitable"></a>

<!-- signature:riwo.core.operation.concepts.use-awaitable -->

识别 Asio awaitable 完成令牌，也包括 Riwo 用于适配错误的 awaitable 令牌。

#### `use_awaitable_p` <a name="concept-use-awaitable-p"></a>

<!-- signature:riwo.core.operation.concepts.use-awaitable-p -->

移除 cv 限定符和引用后，按 `use_awaitable` 检查。

#### `use_future` <a name="concept-use-future"></a>

<!-- signature:riwo.core.operation.concepts.use-future -->

识别 Asio future 令牌，也包括 Riwo 用于适配错误的 future 令牌。

#### `use_future_p` <a name="concept-use-future-p"></a>

<!-- signature:riwo.core.operation.concepts.use-future-p -->

移除 cv 限定符和引用后，按 `use_future` 检查。

#### `detached` <a name="concept-detached"></a>

<!-- signature:riwo.core.operation.concepts.detached -->

识别 detached 完成令牌类型。

#### `detached_p` <a name="concept-detached-p"></a>

<!-- signature:riwo.core.operation.concepts.detached-p -->

移除 cv 限定符和引用后，按 `detached` 检查。

#### `redirect_error` <a name="concept-redirect-error"></a>

<!-- signature:riwo.core.operation.concepts.redirect-error -->

识别 Asio `redirect_error` 令牌适配器。

#### `redirect_error_p` <a name="concept-redirect-error-p"></a>

<!-- signature:riwo.core.operation.concepts.redirect-error-p -->

移除 cv 限定符和引用后，按 `redirect_error` 检查。

#### `cancellation_slot_binder` <a name="concept-cancellation-slot-binder"></a>

<!-- signature:riwo.core.operation.concepts.cancellation-slot-binder -->

识别绑定取消槽的完成令牌。

#### `cancellation_slot_binder_p` <a name="concept-cancellation-slot-binder-p"></a>

<!-- signature:riwo.core.operation.concepts.cancellation-slot-binder-p -->

移除 cv 限定符和引用后，按 `cancellation_slot_binder` 检查。

#### `redirect_time` <a name="concept-redirect-time"></a>

<!-- signature:riwo.core.operation.concepts.redirect-time -->

识别以异步完成令牌为内部值的 Riwo 超时适配器。

#### `redirect_time_p` <a name="concept-redirect-time-p"></a>

<!-- signature:riwo.core.operation.concepts.redirect-time-p -->

移除 cv 限定符和引用后，按 `redirect_time` 检查。

#### `as_tuple` <a name="concept-as-tuple"></a>

<!-- signature:riwo.core.operation.concepts.as-tuple -->

识别 Asio 的元组适配器和部分适配器。

#### `as_tuple_p` <a name="concept-as-tuple-p"></a>

<!-- signature:riwo.core.operation.concepts.as-tuple-p -->

移除 cv 限定符和引用后，按 `as_tuple` 检查。

### 操作参数概念 <a name="operation-token-concepts"></a>

在函数模板的 `requires` 子句中使用这些概念，声明函数支持的完成签名和执行模式。

#### `async_opt_token<Token, Args...>` <a name="concept-async-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.async-opt-token -->

检查 `Token` 是否满足 Asio 对 `void(Args...)` 完成令牌的要求。

#### `any_async_opt_token<Token>` <a name="concept-any-async-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-async-opt-token -->

检查 `Token` 是否可作为异步完成令牌，无需显式指定 `Args...`。函数类型会按自身声明的参数进行检查。

#### `async_tf_opt_token<Token, Args...>` <a name="concept-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.async-tf-opt-token -->

接受满足 `void(Args...)` 的异步令牌，也接受通过 `redirect_time` 包装的令牌。

#### `any_async_tf_opt_token<Token>` <a name="concept-any-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-async-tf-opt-token -->

接受普通异步令牌或带 `redirect_time` 包装的异步令牌，无需显式列出完成参数。

#### `error_code_token<Token>` <a name="concept-error-code-token"></a>

<!-- signature:riwo.core.operation.concepts.error-code-token -->

只匹配 `riwo::error_code&` 或 `std::error_code&`。引用限定符不可省略。值类型、const 引用和其他错误码类型均不满足该概念。

#### `sync_opt_token<Token>` <a name="concept-sync-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.sync-opt-token -->

匹配 Riwo 的 `use_sync_t` 令牌（包括元组适配形式），或 `error_code_token` 接受的错误码引用。

#### `opt_token<Token, Args...>` <a name="concept-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.opt-token -->

接受同步令牌，或与 `void(Args...)` 兼容的异步令牌。

#### `tf_opt_token<Token, Args...>` <a name="concept-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.tf-opt-token -->

接受同步令牌，或可由 `redirect_time` 包装的异步令牌。

#### `any_opt_token<Token>` <a name="concept-any-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-opt-token -->

接受同步令牌，或无需显式完成签名即可检查的异步令牌。

#### `any_tf_opt_token<Token>` <a name="concept-any-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-tf-opt-token -->

接受同步令牌，或可由 `redirect_time` 包装的异步令牌。

#### `dis_sync_tf_opt_token<Token, Args...>` <a name="concept-dis-sync-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-sync-tf-opt-token -->

接受满足 `void(Args...)` 的超时令牌，同时排除同步令牌形式。

#### `dis_func_opt_token<Token, Args...>` <a name="concept-dis-func-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-func-opt-token -->

接受满足 `void(Args...)` 的同步或异步令牌，同时排除解开已识别适配器后为函数类型的令牌。

#### `dis_func_tf_opt_token<Token, Args...>` <a name="concept-dis-func-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-func-tf-opt-token -->

接受满足 `void(Args...)` 的超时令牌，同时排除解开已识别适配器后为函数类型的令牌。

#### `dis_detached_opt_token<Token, Args...>` <a name="concept-dis-detached-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-detached-opt-token -->

接受满足 `void(Args...)` 的同步或异步令牌，同时排除解开已识别适配器后的 detached 令牌。

#### `dis_detached_tf_opt_token<Token, Args...>` <a name="concept-dis-detached-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-detached-tf-opt-token -->

接受满足 `void(Args...)` 的超时令牌，同时排除解开已识别适配器后的 detached 令牌。

### Traits 与解包辅助 API <a name="traits"></a>

每个 `is_*` trait 都执行类型级检查。对应的 `_v` 变量模板将结果作为 `constexpr bool` 暴露，可用于 `static_assert` 或 `requires` 表达式。`_p` 概念会自行规范化 cv 与引用限定符。traits 通常按原样检查传入类型，因此涉及 cv 或引用限定符时，应检查各项列出的特化规则。

#### `is_use_future<T>` <a name="trait-is-use-future"></a>

<!-- signature:riwo.core.operation.traits.is-use-future -->

识别 Asio future 令牌，也识别 Riwo 对其进行错误适配后的令牌。

#### `is_use_future_v<T>` <a name="trait-is-use-future-v"></a>

<!-- signature:riwo.core.operation.traits.is-use-future-v -->

返回 `is_use_future<T>::value`。

#### `is_detached<T>` <a name="trait-is-detached"></a>

<!-- signature:riwo.core.operation.traits.is-detached -->

识别 `detached_t`。

#### `is_detached_v<T>` <a name="trait-is-detached-v"></a>

<!-- signature:riwo.core.operation.traits.is-detached-v -->

返回 `is_detached<T>::value`。

#### `is_deferred<T>` <a name="trait-is-deferred"></a>

<!-- signature:riwo.core.operation.traits.is-deferred -->

识别 `deferred_t`。

#### `is_deferred_v<T>` <a name="trait-is-deferred-v"></a>

<!-- signature:riwo.core.operation.traits.is-deferred-v -->

返回 `is_deferred<T>::value`。

#### `is_use_sync<T>` <a name="trait-is-use-sync"></a>

<!-- signature:riwo.core.operation.traits.is-use-sync -->

识别 `use_sync_t`。包含相应适配器后，trait 也会检查 `as_tuple_t<Token>` 和 `as_expected_t<Token>` 中包装的令牌。

#### `is_use_sync_v<T>` <a name="trait-is-use-sync-v"></a>

<!-- signature:riwo.core.operation.traits.is-use-sync-v -->

返回 `is_use_sync<T>::value`。

#### `is_use_awaitable<T>` <a name="trait-is-use-awaitable"></a>

<!-- signature:riwo.core.operation.traits.is-use-awaitable -->

识别 Asio awaitable 令牌和 Riwo 的错误适配包装。

#### `is_use_awaitable_v<T>` <a name="trait-is-use-awaitable-v"></a>

<!-- signature:riwo.core.operation.traits.is-use-awaitable-v -->

返回 `is_use_awaitable<T>::value`。

#### `is_redirect_error<T>` <a name="trait-is-redirect-error"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-error -->

识别 `redirect_error_t<Token>`。

#### `is_redirect_error_v<T>` <a name="trait-is-redirect-error-v"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-error-v -->

返回 `is_redirect_error<T>::value`。

#### `is_cancellation_slot_binder<T>` <a name="trait-is-cancellation-slot-binder"></a>

<!-- signature:riwo.core.operation.traits.is-cancellation-slot-binder -->

识别 `cancellation_slot_binder<Token, CancellationSlot>`。

#### `is_cancellation_slot_binder_v<T>` <a name="trait-is-cancellation-slot-binder-v"></a>

<!-- signature:riwo.core.operation.traits.is-cancellation-slot-binder-v -->

返回 `is_cancellation_slot_binder<T>::value`。

#### `is_async_opt_token<Token, Args...>` <a name="trait-is-async-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-async-opt-token -->

检查 Asio 的 `completion_token_for<Token, void(Args...)>` 要求。

#### `is_async_opt_token<Token, Args...>::value` <a name="trait-is-async-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-async-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_async_opt_token_v<Token, Args...>` <a name="trait-is-async-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-async-opt-token-v -->

返回 `is_async_opt_token<Token, Args...>::value`。

#### `is_any_async_opt_token<Token>` <a name="trait-is-any-async-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-opt-token -->

无需外部指定签名即可检查异步令牌。函数类型会按其声明的参数检查。其他令牌类型按无参数形式检查。

#### `is_any_async_opt_token<Token>::value` <a name="trait-is-any-async-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_any_async_opt_token_v<Token>` <a name="trait-is-any-async-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-opt-token-v -->

返回 `is_any_async_opt_token<Token>::value`。

#### `is_redirect_time<T>` <a name="trait-is-redirect-time"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-time -->

当 `redirect_time_t<Token>` 包装的 `Token` 是异步令牌时，识别该类型。

#### `is_redirect_time_v<T>` <a name="trait-is-redirect-time-v"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-time-v -->

返回 `is_redirect_time<T>::value`。

#### `is_as_tuple<T>` <a name="trait-is-as-tuple"></a>

<!-- signature:riwo.core.operation.traits.is-as-tuple -->

识别 Asio 的 `as_tuple_t<Token>` 和 `partial_as_tuple`。

#### `is_as_tuple_v<T>` <a name="trait-is-as-tuple-v"></a>

<!-- signature:riwo.core.operation.traits.is-as-tuple-v -->

返回 `is_as_tuple<T>::value`。

#### `unbound_token(token)` <a name="unbound-token"></a>

<!-- signature:riwo.core.operation.traits.unbound-token -->

返回去除已识别外层适配器后的令牌。函数递归解开 `redirect_time`，取出 `redirect_error_t` 保存的令牌，并从取消槽 binder 中取出内部令牌。其他令牌会按原值类别转发。

#### `token_unbound<Token>` <a name="token-unbound"></a>

<!-- signature:riwo.core.operation.traits.token-unbound -->

计算 `unbound_token` 对 `Token` 返回的 decayed 类型。

#### `token_unbound<Token>::type` <a name="token-unbound-type"></a>

<!-- signature:riwo.core.operation.traits.token-unbound-type -->

表示移除 cv 限定符和引用后的未包装令牌类型。

#### `token_unbound_t<Token>` <a name="token-unbound-t"></a>

<!-- signature:riwo.core.operation.traits.token-unbound-t -->

`token_unbound<Token>::type` 的便捷别名。

#### `is_async_tf_opt_token<Token, Args...>` <a name="trait-is-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-async-tf-opt-token -->

检查满足 `void(Args...)` 的异步令牌。如果 `Token` 是 `redirect_time_t`，则检查其内部令牌。

#### `is_async_tf_opt_token<Token, Args...>::value` <a name="trait-is-async-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-async-tf-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_async_tf_opt_token_v<Token, Args...>` <a name="trait-is-async-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-async-tf-opt-token-v -->

返回 `is_async_tf_opt_token<Token, Args...>::value`。

#### `is_any_async_tf_opt_token<Token>` <a name="trait-is-any-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-tf-opt-token -->

检查可选带 `redirect_time_t` 包装的异步令牌，无需显式指定完成签名。

#### `is_any_async_tf_opt_token<Token>::value` <a name="trait-is-any-async-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-tf-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_any_async_tf_opt_token_v<Token>` <a name="trait-is-any-async-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-tf-opt-token-v -->

返回 `is_any_async_tf_opt_token<Token>::value`。

#### `is_error_code_token<Token>` <a name="trait-is-error-code-token"></a>

<!-- signature:riwo.core.operation.traits.is-error-code-token -->

识别 `riwo::error_code` 或 `std::error_code` 的非 const 左值引用。

#### `is_error_code_token<Token>::value` <a name="trait-is-error-code-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-error-code-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_error_code_token_v<Token>` <a name="trait-is-error-code-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-error-code-token-v -->

返回 `is_error_code_token<Token>::value`。

#### `is_sync_opt_token<Token>` <a name="trait-is-sync-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-sync-opt-token -->

识别受支持的错误码引用，或移除 cv 与引用限定符后的 `use_sync_t`。

#### `is_sync_opt_token<Token>::value` <a name="trait-is-sync-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-sync-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_sync_opt_token_v<Token>` <a name="trait-is-sync-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-sync-opt-token-v -->

返回 `is_sync_opt_token<Token>::value`。

#### `is_opt_token<Token, Args...>` <a name="trait-is-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-opt-token -->

识别同步令牌或满足 `void(Args...)` 的异步令牌。

#### `is_opt_token<Token, Args...>::value` <a name="trait-is-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_opt_token_v<Token, Args...>` <a name="trait-is-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-opt-token-v -->

返回 `is_opt_token<Token, Args...>::value`。

#### `is_any_opt_token<Token>` <a name="trait-is-any-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-opt-token -->

识别同步令牌或无需显式指定完成签名的异步令牌。

#### `is_any_opt_token_v<Token>` <a name="trait-is-any-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-opt-token-v -->

返回 `is_any_opt_token<Token>::value`。

#### `is_tf_opt_token<Token, Args...>` <a name="trait-is-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-tf-opt-token -->

识别同步令牌，或满足 `void(Args...)` 且可选带有 `redirect_time_t` 包装的异步令牌。

#### `is_tf_opt_token<Token, Args...>::value` <a name="trait-is-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-tf-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_tf_opt_token_v<Token, Args...>` <a name="trait-is-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-tf-opt-token-v -->

返回 `is_tf_opt_token<Token, Args...>::value`。

#### `is_any_tf_opt_token<Token>` <a name="trait-is-any-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-tf-opt-token -->

识别同步令牌或可选带有超时包装的异步令牌。

#### `is_any_tf_opt_token_v<Token>` <a name="trait-is-any-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-tf-opt-token-v -->

返回 `is_any_tf_opt_token<Token>::value`。

#### `is_dis_sync_tf_opt_token<Token, Args...>` <a name="trait-is-dis-sync-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-sync-tf-opt-token -->

检查超时令牌，并排除同步令牌形式。

#### `is_dis_sync_tf_opt_token<Token, Args...>::value` <a name="trait-is-dis-sync-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-sync-tf-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_dis_sync_tf_opt_token_v<Token, Args...>` <a name="trait-is-dis-sync-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-sync-tf-opt-token-v -->

返回 `is_dis_sync_tf_opt_token<Token, Args...>::value`。

#### `is_dis_func_opt_token<Token, Args...>` <a name="trait-is-dis-func-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-opt-token -->

检查有效的同步或异步令牌，并排除解开已识别适配器后为函数类型的令牌。

#### `is_dis_func_opt_token<Token, Args...>::value` <a name="trait-is-dis-func-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_dis_func_opt_token_v<Token, Args...>` <a name="trait-is-dis-func-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-opt-token-v -->

返回 `is_dis_func_opt_token<Token, Args...>::value`。

#### `is_dis_func_tf_opt_token<Token, Args...>` <a name="trait-is-dis-func-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-tf-opt-token -->

检查超时令牌，并排除解开已识别适配器后为函数类型的令牌。

#### `is_dis_func_tf_opt_token<Token, Args...>::value` <a name="trait-is-dis-func-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-tf-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_dis_func_tf_opt_token_v<Token, Args...>` <a name="trait-is-dis-func-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-tf-opt-token-v -->

返回 `is_dis_func_tf_opt_token<Token, Args...>::value`。

#### `is_dis_detached_opt_token<Token, Args...>` <a name="trait-is-dis-detached-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-opt-token -->

检查有效的同步或异步令牌，并在解开已识别适配器后排除 `detached_t`。

#### `is_dis_detached_opt_token<Token, Args...>::value` <a name="trait-is-dis-detached-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_dis_detached_opt_token_v<Token, Args...>` <a name="trait-is-dis-detached-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-opt-token-v -->

返回 `is_dis_detached_opt_token<Token, Args...>::value`。

#### `is_dis_detached_tf_opt_token<Token, Args...>` <a name="trait-is-dis-detached-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-tf-opt-token -->

检查超时令牌，并在解开已识别适配器后排除 `detached_t`。

#### `is_dis_detached_tf_opt_token<Token, Args...>::value` <a name="trait-is-dis-detached-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-tf-opt-token.value -->

该 trait 的公开编译期结果，`_v` 变量模板会读取此成员。

#### `is_dis_detached_tf_opt_token_v<Token, Args...>` <a name="trait-is-dis-detached-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-tf-opt-token-v -->

返回 `is_dis_detached_tf_opt_token<Token, Args...>::value`。

## 相关文档 <a name="related"></a>

- [完成令牌与适配器](operation-tokens-api.md)
- [计时器与异步工作适配器](async-work-api.md)
- [执行调度函数](execution-scheduling-api.md)
