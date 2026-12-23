Use `riwo::as_expected(token)` with a supported operation to receive its error and result as an expected value. The inner token still selects the delivery mechanism, such as an awaitable or a future.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/operation/as_expected.h>`. Link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

The asynchronous adapter requires its completion signatures to begin with `riwo::error_code` after removing cv and reference qualifiers. With no remaining arguments the result is `riwo::expected<void, riwo::error_code>`. With one it holds the decayed argument type. With more than one it holds a tuple of the decayed argument types. The inner token determines when and where the result is delivered. On operations that support Riwo's synchronous expected token, pass `as_expected(riwo::use_sync)` to receive the expected directly.

For example, while the filesystem watcher's executor is running:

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

This fragment assumes an open watcher and application-provided handlers. See the [filesystem watcher tests](../../../../test/functional/system/basic.cpp) for complete calls.

## Errors and lifetime <a name="errors"></a>

A nonzero completion error becomes an unexpected value containing the error code. Cancellation and timeout are reported this way when the operation supplies them as an error code. Check the expected before accessing its value. The adapter rejects an inner `as_tuple` token because both adapters change the same completion signature.

## Declarations <a name="declarations"></a>

### `not_as_tuple_p` <a name="not-as-tuple-p"></a>

<!-- signature:riwo.core.operation.as-expected.not-as-tuple-p -->

Excludes Asio's tuple token after removing cv and reference qualifiers. This constraint is used when constructing the adapter.

### `as_expected_t` <a name="as-expected-type"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected-type -->

Completion token that stores an inner token of type `Token` and adapts every supported completion signature before forwarding it.

### `token_t` <a name="token-t"></a>

<!-- signature:riwo.core.operation.as-expected.token-t -->

Names the stored token type.

### `token_type` <a name="token-type"></a>

<!-- signature:riwo.core.operation.as-expected.token-type -->

Equivalent to `token_t`.

### `default_constructor_tag` <a name="default-constructor-tag"></a>

<!-- signature:riwo.core.operation.as-expected.default-constructor-tag -->

Selects the constructor that accepts a token by value and defaults that token to `token_t()`.

### `as_expected_t(completion_token)` <a name="as-expected-forwarding-constructor"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected-forwarding-constructor -->

Initializes the stored token from a forwarded argument. The argument must satisfy `not_as_tuple_p` and be usable to initialize `token_t`.

### `as_expected_t(tag, completion_token)` <a name="as-expected-default-constructor"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected-default-constructor -->

Moves the supplied token into the wrapper. With no arguments, value-initializes the inner token.

### `executor_with_default` <a name="executor-with-default"></a>

<!-- signature:riwo.core.operation.as-expected.executor-with-default -->

Derives from `InnerExecutor` and supplies this specialization of `as_expected_t` as its default completion token.

### `default_completion_token_type` <a name="default-completion-token-type"></a>

<!-- signature:riwo.core.operation.as-expected.default-completion-token-type -->

Default token selected by Asio for this executor wrapper.

### `default_completion_token_t` <a name="default-completion-token-t"></a>

<!-- signature:riwo.core.operation.as-expected.default-completion-token-t -->

Equivalent to `default_completion_token_type`.

### `executor_with_default` <a name="executor-with-default-constructor"></a>

<!-- signature:riwo.core.operation.as-expected.executor-with-default-constructor -->

Copies an executor convertible to `InnerExecutor` into the base executor. The converting constructor is disabled for the wrapper's own type.

### `as_default_on_t` <a name="as-default-on-t"></a>

<!-- signature:riwo.core.operation.as-expected.as-default-on-t -->

Rebinds the object's executor type to `executor_with_default`. The decayed object type must provide `executor_type` and `rebind_executor`.

### `as_default_on` <a name="as-default-on"></a>

<!-- signature:riwo.core.operation.as-expected.as-default-on -->

Constructs the rebound I/O object from the forwarded object. Passing an rvalue allows the underlying object to transfer its state.

### `token` <a name="token"></a>

<!-- signature:riwo.core.operation.as-expected.token -->

Stores the inner completion token by value when constructed through `as_expected(token)`.

### `partial_as_expected` <a name="partial-as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.partial-as-expected -->

Callable adapter object type. Used directly as a completion token, it wraps the initiating executor's default token.

### `operator()` <a name="partial-as-expected-call"></a>

<!-- signature:riwo.core.operation.as-expected.partial-as-expected-call -->

Forwards the argument into an `as_expected_t` that stores the decayed token type.

### `as_expected` <a name="as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.as-expected -->

Call as `as_expected(token)` for an explicit inner token. Pass `as_expected` itself to use the executor's default token on a compatible operation.

### `is_as_expected` <a name="is-as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.is-as-expected -->

A false trait for other types and a true trait for `as_expected_t<T>`.

### `is_as_expected_v` <a name="is-as-expected-v"></a>

<!-- signature:riwo.core.operation.as-expected.is-as-expected-v -->

Exposes `is_as_expected<T>::value`.

### `as_expected` <a name="concept-as-expected"></a>

<!-- signature:riwo.core.operation.as-expected.concept-as-expected -->

Recognizes an unqualified `as_expected_t<T>` specialization.

### `as_expected_p` <a name="concept-as-expected-p"></a>

<!-- signature:riwo.core.operation.as-expected.concept-as-expected-p -->

Recognizes `as_expected_t<T>` after removing cv and reference qualifiers.

## See also <a name="related"></a>

- [Completion tokens and adapters](operation-tokens-api.md)
- [Completion token concepts and traits](operation-token-concepts-api.md)
- [Result and optional value types](result-types-api.md)
- [System filesystem watcher example](../system/filesystem-watcher-example.md)
