Completion-token concepts let generic APIs describe which token forms they accept. The traits provide the same checks as values and expose helpers for inspecting or unwrapping adapted tokens.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/operation/token_concepts.h>` for the concepts. Include `<riwo/core/operation/token_traits.h>` for the traits and variable templates. Both are part of the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

### Match a completion signature <a name="signature-matching"></a>

An asynchronous operation has a completion signature such as `void(riwo::error_code, std::size_t)`. `async_opt_token<Token, Args...>` asks whether Asio accepts `Token` for `void(Args...)`. Use the signature-specific form when an API knows the completion arguments.

```cpp
using token_t = riwo::use_awaitable_t;

static_assert(riwo::concepts::async_opt_token<
	token_t, riwo::error_code, std::size_t>);
static_assert(riwo::concepts::any_async_opt_token<token_t>);
```

The `any_async_opt_token` form is intended for constraints that accept a token without spelling out a completion signature. For function types, the trait derives the signature from the function's argument types and requires a `void` result. For other token types, it checks the zero-argument completion form.

`tf` means that a timeout wrapper is accepted. It lets an API accept either an ordinary asynchronous token or the same token wrapped by `redirect_time`. The `opt_token` families also accept Riwo's synchronous forms, which are `use_sync_t` and a supported error-code reference.

### Constraint failures <a name="errors"></a>

A false concept makes a constrained overload ineligible during overload resolution. The corresponding trait and its `_v` variable template expose the result as a compile-time boolean. For a callable token, check its parameters against the operation's entire completion signature. The underlying operation defines runtime errors, timeout results and cancellation behavior.

## Declarations <a name="declarations"></a>

### Concepts for concrete token types <a name="token-type-concepts"></a>

These concepts recognize common token and adapter types. The `_p` forms remove `const`, `volatile`, and reference qualifiers before checking the type.

#### `use_awaitable` <a name="concept-use-awaitable"></a>

<!-- signature:riwo.core.operation.concepts.use-awaitable -->

Matches an Asio awaitable completion token, including Riwo's error-adapting awaitable token.

#### `use_awaitable_p` <a name="concept-use-awaitable-p"></a>

<!-- signature:riwo.core.operation.concepts.use-awaitable-p -->

Matches `use_awaitable` after removing cv and reference qualifiers.

#### `use_future` <a name="concept-use-future"></a>

<!-- signature:riwo.core.operation.concepts.use-future -->

Matches an Asio future token, including Riwo's error-adapting future token.

#### `use_future_p` <a name="concept-use-future-p"></a>

<!-- signature:riwo.core.operation.concepts.use-future-p -->

Matches `use_future` after removing cv and reference qualifiers.

#### `detached` <a name="concept-detached"></a>

<!-- signature:riwo.core.operation.concepts.detached -->

Matches the detached completion token type.

#### `detached_p` <a name="concept-detached-p"></a>

<!-- signature:riwo.core.operation.concepts.detached-p -->

Matches `detached` after removing cv and reference qualifiers.

#### `redirect_error` <a name="concept-redirect-error"></a>

<!-- signature:riwo.core.operation.concepts.redirect-error -->

Matches an Asio `redirect_error` token adapter.

#### `redirect_error_p` <a name="concept-redirect-error-p"></a>

<!-- signature:riwo.core.operation.concepts.redirect-error-p -->

Matches `redirect_error` after removing cv and reference qualifiers.

#### `cancellation_slot_binder` <a name="concept-cancellation-slot-binder"></a>

<!-- signature:riwo.core.operation.concepts.cancellation-slot-binder -->

Matches a token wrapped with a cancellation slot.

#### `cancellation_slot_binder_p` <a name="concept-cancellation-slot-binder-p"></a>

<!-- signature:riwo.core.operation.concepts.cancellation-slot-binder-p -->

Matches `cancellation_slot_binder` after removing cv and reference qualifiers.

#### `redirect_time` <a name="concept-redirect-time"></a>

<!-- signature:riwo.core.operation.concepts.redirect-time -->

Matches a Riwo timeout adapter whose wrapped value is an asynchronous completion token.

#### `redirect_time_p` <a name="concept-redirect-time-p"></a>

<!-- signature:riwo.core.operation.concepts.redirect-time-p -->

Matches `redirect_time` after removing cv and reference qualifiers.

#### `as_tuple` <a name="concept-as-tuple"></a>

<!-- signature:riwo.core.operation.concepts.as-tuple -->

Matches Asio's tuple adapter and its partial adapter.

#### `as_tuple_p` <a name="concept-as-tuple-p"></a>

<!-- signature:riwo.core.operation.concepts.as-tuple-p -->

Matches `as_tuple` after removing cv and reference qualifiers.

### Concepts for operation parameters <a name="operation-token-concepts"></a>

Use these concepts in a function template's `requires` clause to describe which completion signatures and execution modes the function supports.

#### `async_opt_token<Token, Args...>` <a name="concept-async-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.async-opt-token -->

Checks whether `Token` satisfies Asio's completion-token requirements for `void(Args...)`.

#### `any_async_opt_token<Token>` <a name="concept-any-async-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-async-opt-token -->

Checks whether `Token` is accepted as an asynchronous completion token without an explicit `Args...` list. Function types are checked against their declared argument list.

#### `async_tf_opt_token<Token, Args...>` <a name="concept-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.async-tf-opt-token -->

Accepts an asynchronous token for `void(Args...)`, including a token wrapped by `redirect_time`.

#### `any_async_tf_opt_token<Token>` <a name="concept-any-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-async-tf-opt-token -->

Accepts an asynchronous token with or without a `redirect_time` wrapper, without spelling out the completion arguments.

#### `error_code_token<Token>` <a name="concept-error-code-token"></a>

<!-- signature:riwo.core.operation.concepts.error-code-token -->

Matches `riwo::error_code&` or `std::error_code&`. The reference is significant. A value, const reference, or unrelated error type does not satisfy this concept.

#### `sync_opt_token<Token>` <a name="concept-sync-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.sync-opt-token -->

Matches Riwo's `use_sync_t` token, including its tuple-adapted form, or an error-code reference accepted by `error_code_token`.

#### `opt_token<Token, Args...>` <a name="concept-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.opt-token -->

Accepts a synchronous token or an asynchronous token compatible with `void(Args...)`.

#### `tf_opt_token<Token, Args...>` <a name="concept-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.tf-opt-token -->

Accepts a synchronous token or an asynchronous token that may be wrapped by `redirect_time`.

#### `any_opt_token<Token>` <a name="concept-any-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-opt-token -->

Accepts a synchronous token or an asynchronous token checked without an explicit completion signature.

#### `any_tf_opt_token<Token>` <a name="concept-any-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.any-tf-opt-token -->

Accepts a synchronous token or an asynchronous token that may be wrapped by `redirect_time`.

#### `dis_sync_tf_opt_token<Token, Args...>` <a name="concept-dis-sync-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-sync-tf-opt-token -->

Accepts a timeout-capable token for `void(Args...)` while excluding the synchronous token forms.

#### `dis_func_opt_token<Token, Args...>` <a name="concept-dis-func-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-func-opt-token -->

Accepts a synchronous or asynchronous token for `void(Args...)`, excluding tokens whose unwrapped form is a function type.

#### `dis_func_tf_opt_token<Token, Args...>` <a name="concept-dis-func-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-func-tf-opt-token -->

Accepts a timeout-capable token for `void(Args...)`, excluding tokens whose unwrapped form is a function type.

#### `dis_detached_opt_token<Token, Args...>` <a name="concept-dis-detached-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-detached-opt-token -->

Accepts a synchronous or asynchronous token for `void(Args...)`, excluding the detached token after recognized adapters are unwrapped.

#### `dis_detached_tf_opt_token<Token, Args...>` <a name="concept-dis-detached-tf-opt-token"></a>

<!-- signature:riwo.core.operation.concepts.dis-detached-tf-opt-token -->

Accepts a timeout-capable token for `void(Args...)`, excluding the detached token after recognized adapters are unwrapped.

### Traits and unwrapping helpers <a name="traits"></a>

Each `is_*` trait is a type-level check. Its `_v` variable template exposes the result as a `constexpr bool`, which is convenient in a `static_assert` or a `requires` expression. Traits accept the types described by their corresponding concepts, with the distinctions below.

#### `is_use_future<T>` <a name="trait-is-use-future"></a>

<!-- signature:riwo.core.operation.traits.is-use-future -->

Recognizes Asio's future token and Riwo's error-adapting wrapper around it.

#### `is_use_future_v<T>` <a name="trait-is-use-future-v"></a>

<!-- signature:riwo.core.operation.traits.is-use-future-v -->

Returns `is_use_future<T>::value`.

#### `is_detached<T>` <a name="trait-is-detached"></a>

<!-- signature:riwo.core.operation.traits.is-detached -->

Recognizes `detached_t`.

#### `is_detached_v<T>` <a name="trait-is-detached-v"></a>

<!-- signature:riwo.core.operation.traits.is-detached-v -->

Returns `is_detached<T>::value`.

#### `is_deferred<T>` <a name="trait-is-deferred"></a>

<!-- signature:riwo.core.operation.traits.is-deferred -->

Recognizes `deferred_t`.

#### `is_deferred_v<T>` <a name="trait-is-deferred-v"></a>

<!-- signature:riwo.core.operation.traits.is-deferred-v -->

Returns `is_deferred<T>::value`.

#### `is_use_sync<T>` <a name="trait-is-use-sync"></a>

<!-- signature:riwo.core.operation.traits.is-use-sync -->

Recognizes `use_sync_t`. The trait also checks the wrapped token in `as_tuple_t<Token>` and `as_expected_t<Token>` when their adapters are included.

#### `is_use_sync_v<T>` <a name="trait-is-use-sync-v"></a>

<!-- signature:riwo.core.operation.traits.is-use-sync-v -->

Returns `is_use_sync<T>::value`.

#### `is_use_awaitable<T>` <a name="trait-is-use-awaitable"></a>

<!-- signature:riwo.core.operation.traits.is-use-awaitable -->

Recognizes Asio's awaitable token and Riwo's error-adapting wrapper.

#### `is_use_awaitable_v<T>` <a name="trait-is-use-awaitable-v"></a>

<!-- signature:riwo.core.operation.traits.is-use-awaitable-v -->

Returns `is_use_awaitable<T>::value`.

#### `is_redirect_error<T>` <a name="trait-is-redirect-error"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-error -->

Recognizes `redirect_error_t<Token>`.

#### `is_redirect_error_v<T>` <a name="trait-is-redirect-error-v"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-error-v -->

Returns `is_redirect_error<T>::value`.

#### `is_cancellation_slot_binder<T>` <a name="trait-is-cancellation-slot-binder"></a>

<!-- signature:riwo.core.operation.traits.is-cancellation-slot-binder -->

Recognizes `cancellation_slot_binder<Token, CancellationSlot>`.

#### `is_cancellation_slot_binder_v<T>` <a name="trait-is-cancellation-slot-binder-v"></a>

<!-- signature:riwo.core.operation.traits.is-cancellation-slot-binder-v -->

Returns `is_cancellation_slot_binder<T>::value`.

#### `is_async_opt_token<Token, Args...>` <a name="trait-is-async-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-async-opt-token -->

Checks Asio's `completion_token_for<Token, void(Args...)>` requirement.

#### `is_async_opt_token<Token, Args...>::value` <a name="trait-is-async-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-async-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_async_opt_token_v<Token, Args...>` <a name="trait-is-async-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-async-opt-token-v -->

Returns `is_async_opt_token<Token, Args...>::value`.

#### `is_any_async_opt_token<Token>` <a name="trait-is-any-async-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-opt-token -->

Checks an asynchronous token without a caller-supplied signature. For a function type it checks the function's declared arguments. Other token types are checked with an empty argument list.

#### `is_any_async_opt_token<Token>::value` <a name="trait-is-any-async-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_any_async_opt_token_v<Token>` <a name="trait-is-any-async-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-opt-token-v -->

Returns `is_any_async_opt_token<Token>::value`.

#### `is_redirect_time<T>` <a name="trait-is-redirect-time"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-time -->

Recognizes `redirect_time_t<Token>` when its wrapped token is an asynchronous token.

#### `is_redirect_time_v<T>` <a name="trait-is-redirect-time-v"></a>

<!-- signature:riwo.core.operation.traits.is-redirect-time-v -->

Returns `is_redirect_time<T>::value`.

#### `is_as_tuple<T>` <a name="trait-is-as-tuple"></a>

<!-- signature:riwo.core.operation.traits.is-as-tuple -->

Recognizes Asio's `as_tuple_t<Token>` and `partial_as_tuple`.

#### `is_as_tuple_v<T>` <a name="trait-is-as-tuple-v"></a>

<!-- signature:riwo.core.operation.traits.is-as-tuple-v -->

Returns `is_as_tuple<T>::value`.

#### `unbound_token(token)` <a name="unbound-token"></a>

<!-- signature:riwo.core.operation.traits.unbound-token -->

Returns the token without a recognized outer adapter. It recursively unwraps `redirect_time`, unwraps the token held by `redirect_error_t`, and gets the inner token from a cancellation-slot binder. Other token values are forwarded with their value category preserved.

#### `token_unbound<Token>` <a name="token-unbound"></a>

<!-- signature:riwo.core.operation.traits.token-unbound -->

Computes the decayed type returned by `unbound_token` for `Token`.

#### `token_unbound<Token>::type` <a name="token-unbound-type"></a>

<!-- signature:riwo.core.operation.traits.token-unbound-type -->

Names the unwrapped token type after removing cv and reference qualifiers.

#### `token_unbound_t<Token>` <a name="token-unbound-t"></a>

<!-- signature:riwo.core.operation.traits.token-unbound-t -->

Convenience alias for `token_unbound<Token>::type`.

#### `is_async_tf_opt_token<Token, Args...>` <a name="trait-is-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-async-tf-opt-token -->

Checks an asynchronous token for `void(Args...)`. If `Token` is a `redirect_time_t`, the check is applied to the wrapped token.

#### `is_async_tf_opt_token<Token, Args...>::value` <a name="trait-is-async-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-async-tf-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_async_tf_opt_token_v<Token, Args...>` <a name="trait-is-async-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-async-tf-opt-token-v -->

Returns `is_async_tf_opt_token<Token, Args...>::value`.

#### `is_any_async_tf_opt_token<Token>` <a name="trait-is-any-async-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-tf-opt-token -->

Checks an asynchronous token with an optional `redirect_time_t` wrapper and no explicit completion signature.

#### `is_any_async_tf_opt_token<Token>::value` <a name="trait-is-any-async-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-tf-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_any_async_tf_opt_token_v<Token>` <a name="trait-is-any-async-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-async-tf-opt-token-v -->

Returns `is_any_async_tf_opt_token<Token>::value`.

#### `is_error_code_token<Token>` <a name="trait-is-error-code-token"></a>

<!-- signature:riwo.core.operation.traits.is-error-code-token -->

Recognizes a non-const lvalue reference to `riwo::error_code` or `std::error_code`.

#### `is_error_code_token<Token>::value` <a name="trait-is-error-code-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-error-code-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_error_code_token_v<Token>` <a name="trait-is-error-code-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-error-code-token-v -->

Returns `is_error_code_token<Token>::value`.

#### `is_sync_opt_token<Token>` <a name="trait-is-sync-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-sync-opt-token -->

Recognizes an accepted error-code reference or `use_sync_t`, after removing cv and reference qualifiers from the latter.

#### `is_sync_opt_token<Token>::value` <a name="trait-is-sync-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-sync-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_sync_opt_token_v<Token>` <a name="trait-is-sync-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-sync-opt-token-v -->

Returns `is_sync_opt_token<Token>::value`.

#### `is_opt_token<Token, Args...>` <a name="trait-is-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-opt-token -->

Recognizes a synchronous token or an asynchronous token for `void(Args...)`.

#### `is_opt_token<Token, Args...>::value` <a name="trait-is-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_opt_token_v<Token, Args...>` <a name="trait-is-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-opt-token-v -->

Returns `is_opt_token<Token, Args...>::value`.

#### `is_any_opt_token<Token>` <a name="trait-is-any-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-opt-token -->

Recognizes a synchronous token or an asynchronous token checked without an explicit signature.

#### `is_any_opt_token_v<Token>` <a name="trait-is-any-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-opt-token-v -->

Returns `is_any_opt_token<Token>::value`.

#### `is_tf_opt_token<Token, Args...>` <a name="trait-is-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-tf-opt-token -->

Recognizes a synchronous token or an asynchronous token for `void(Args...)`, optionally wrapped by `redirect_time_t`.

#### `is_tf_opt_token<Token, Args...>::value` <a name="trait-is-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-tf-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_tf_opt_token_v<Token, Args...>` <a name="trait-is-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-tf-opt-token-v -->

Returns `is_tf_opt_token<Token, Args...>::value`.

#### `is_any_tf_opt_token<Token>` <a name="trait-is-any-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-any-tf-opt-token -->

Recognizes a synchronous token or an asynchronous token with an optional timeout wrapper.

#### `is_any_tf_opt_token_v<Token>` <a name="trait-is-any-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-any-tf-opt-token-v -->

Returns `is_any_tf_opt_token<Token>::value`.

#### `is_dis_sync_tf_opt_token<Token, Args...>` <a name="trait-is-dis-sync-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-sync-tf-opt-token -->

Checks for a timeout-capable token and excludes synchronous token forms.

#### `is_dis_sync_tf_opt_token<Token, Args...>::value` <a name="trait-is-dis-sync-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-sync-tf-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_dis_sync_tf_opt_token_v<Token, Args...>` <a name="trait-is-dis-sync-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-sync-tf-opt-token-v -->

Returns `is_dis_sync_tf_opt_token<Token, Args...>::value`.

#### `is_dis_func_opt_token<Token, Args...>` <a name="trait-is-dis-func-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-opt-token -->

Checks a valid synchronous or asynchronous token and excludes a function type after unwrapping the recognized adapters.

#### `is_dis_func_opt_token<Token, Args...>::value` <a name="trait-is-dis-func-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_dis_func_opt_token_v<Token, Args...>` <a name="trait-is-dis-func-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-opt-token-v -->

Returns `is_dis_func_opt_token<Token, Args...>::value`.

#### `is_dis_func_tf_opt_token<Token, Args...>` <a name="trait-is-dis-func-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-tf-opt-token -->

Checks a timeout-capable token and excludes a function type after unwrapping the recognized adapters.

#### `is_dis_func_tf_opt_token<Token, Args...>::value` <a name="trait-is-dis-func-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-tf-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_dis_func_tf_opt_token_v<Token, Args...>` <a name="trait-is-dis-func-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-func-tf-opt-token-v -->

Returns `is_dis_func_tf_opt_token<Token, Args...>::value`.

#### `is_dis_detached_opt_token<Token, Args...>` <a name="trait-is-dis-detached-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-opt-token -->

Checks a valid synchronous or asynchronous token and excludes `detached_t` after unwrapping the recognized adapters.

#### `is_dis_detached_opt_token<Token, Args...>::value` <a name="trait-is-dis-detached-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_dis_detached_opt_token_v<Token, Args...>` <a name="trait-is-dis-detached-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-opt-token-v -->

Returns `is_dis_detached_opt_token<Token, Args...>::value`.

#### `is_dis_detached_tf_opt_token<Token, Args...>` <a name="trait-is-dis-detached-tf-opt-token"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-tf-opt-token -->

Checks a timeout-capable token and excludes `detached_t` after unwrapping the recognized adapters.

#### `is_dis_detached_tf_opt_token<Token, Args...>::value` <a name="trait-is-dis-detached-tf-opt-token-value"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-tf-opt-token.value -->

The public compile-time result inspected by this trait and its `_v` variable template.

#### `is_dis_detached_tf_opt_token_v<Token, Args...>` <a name="trait-is-dis-detached-tf-opt-token-v"></a>

<!-- signature:riwo.core.operation.traits.is-dis-detached-tf-opt-token-v -->

Returns `is_dis_detached_tf_opt_token<Token, Args...>::value`.

## Related documentation <a name="related"></a>

- [Completion tokens and adapters](operation-tokens-api.md)
- [Timers and asynchronous work adapters](async-work-api.md)
- [Execution scheduling functions](execution-scheduling-api.md)
