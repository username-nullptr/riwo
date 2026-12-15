A completion token selects how an asynchronous operation returns its result. Riwo supplies awaitable, future, synchronous, detached, deferred, tuple, error, cancellation, and timeout forms. The examples use these values as the final argument to an asynchronous operation.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/operation/tokens.h>`, `<riwo/core/operation/redirect_time.h>`, `<riwo/core/operation/token_tools.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations <a name="declarations"></a>

Use the token objects directly. The common forms are shown below.

```cpp
auto response = co_await stream.read<>(riwo::use_awaitable);
auto pending = watcher->wait(riwo::redirect_time(riwo::use_future, 2s));
auto receipt = publisher.publish(bytes, riwo::use_sync);
```

For the pipe operators, import `riwo::operators::operator|`. The equivalent named functions and adapters remain available when a pipe expression is less clear.

### Select a result form <a name="result-tokens"></a>

#### `use_basic_awaitable_t<Exec>` <a name="use-basic-awaitable"></a>

<!-- signature:riwo.core.operation.use-basic-awaitable -->

Wraps Asio's awaitable token so a completion `error_code` is delivered as an exception. Select `Exec` when an operation needs a specific executor type.

#### `use_awaitable_t` <a name="use-awaitable"></a>

<!-- signature:riwo.core.operation.use-awaitable -->

The default-executor awaitable token type. Pass the `use_awaitable` token to an asynchronous operation and `co_await` its result.

#### `use_awaitable` <a name="use-awaitable-value"></a>

<!-- signature:riwo.core.operation.use-awaitable-value -->

The ready-to-use awaitable completion token. Riwo adapts the underlying Asio token so operations using the usual `error_code` completion signature throw on failure.

#### `use_basic_future_t<Allocator>` <a name="use-basic-future"></a>

<!-- signature:riwo.core.operation.use-basic-future -->

Wraps Asio's future token and carries the selected allocator. A reported `error_code` becomes an exception stored by the future.

#### `use_future_t` <a name="use-future"></a>

<!-- signature:riwo.core.operation.use-future -->

The default-allocator future token type. Use it when an operation should produce a `std::future`.

#### `use_future` <a name="use-future-value"></a>

<!-- signature:riwo.core.operation.use-future-value -->

The ready-to-use future completion token. Its future stores the result or an exception for a reported system error.

### Run synchronously or defer execution <a name="execution-tokens"></a>

#### `detached_t` <a name="detached-type"></a>

<!-- signature:riwo.core.operation.detached-type -->

The type used to request detached completion. The operation is started without returning its result to the caller.

#### `detached` <a name="detached"></a>

<!-- signature:riwo.core.operation.detached -->

Starts an asynchronous operation while discarding its completion result. Keep any state used by the operation alive until it finishes.

#### `deferred_t` <a name="deferred-type"></a>

<!-- signature:riwo.core.operation.deferred-type -->

The type used to request deferred initiation. The operation can be composed or started later according to Asio's deferred-token rules.

#### `deferred` <a name="deferred"></a>

<!-- signature:riwo.core.operation.deferred -->

Requests deferred initiation from an asynchronous operation. Use it when the operation should be started by a later composition step.

#### `use_sync_t` <a name="use-sync-type"></a>

<!-- signature:riwo.core.operation.use-sync-type -->

The Riwo synchronous completion-token type. Riwo operations that support synchronous tokens return their result directly.

#### `use_sync` <a name="use-sync"></a>

<!-- signature:riwo.core.operation.use-sync -->

Selects direct synchronous results where a Riwo operation supports synchronous completion tokens. It is used by APIs such as synchronous message-bus publish and runtime helpers.

### Adapt completion arguments <a name="completion-adapters"></a>

#### `as_tuple_t<CompletionToken>` <a name="as-tuple-type"></a>

<!-- signature:riwo.core.operation.as-tuple-type -->

The adapted token type that collects an operation's completion arguments into a tuple and retains the wrapped token's result policy.

#### `partial_as_tuple` <a name="partial-as-tuple"></a>

<!-- signature:riwo.core.operation.partial-as-tuple -->

The partial adapter type used to apply `as_tuple` to a token in a later composition step.

#### `as_tuple` <a name="as-tuple"></a>

<!-- signature:riwo.core.operation.as-tuple -->

Adapts the wrapped token so completion arguments, including an `error_code`, are delivered together as a tuple. With `use_awaitable`, this lets a coroutine inspect the error value instead of throwing for it.

#### `redirect_error_t<Token>` <a name="redirect-error-type"></a>

<!-- signature:riwo.core.operation.redirect-error-type -->

The adapted token type produced by Asio's `redirect_error`. It stores an error by reference and removes that error from the completion arguments.

#### `cancellation_slot_binder<Token, CancellationSlot>` <a name="cancellation-slot-binder"></a>

<!-- signature:riwo.core.operation.cancellation-slot-binder -->

The adapted token type that associates a cancellation slot with a wrapped completion token. Operations can use the slot to receive cancellation signals.

### Add a timeout <a name="timeout-adapter"></a>

#### `redirect_time_t<Token>` <a name="redirect-time-type"></a>

<!-- signature:riwo.core.operation.redirect-time-type -->

Wraps a completion token with a timeout. The wrapper exposes `token_t`, the stored token, and a timeout stored as `milliseconds`.

#### `token_t` <a name="redirect-time-token-type"></a>

<!-- signature:riwo.core.operation.redirect-time-token-type -->

Names the wrapped completion-token type.

#### `Construct from a duration` <a name="redirect-time-duration-constructor"></a>

<!-- signature:riwo.core.operation.redirect-time-duration-constructor -->

Stores the completion token and converts the relative duration to milliseconds.

#### `Construct from a time point` <a name="redirect-time-time-point-constructor"></a>

<!-- signature:riwo.core.operation.redirect-time-time-point-constructor -->

Stores the completion token and computes a non-negative timeout relative to `system_clock::now()`.

#### `token` <a name="redirect-time-token-member"></a>

<!-- signature:riwo.core.operation.redirect-time-token-member -->

The wrapped completion token. Keep any objects borrowed by this token alive until the operation finishes.

#### `time` <a name="redirect-time-time-member"></a>

<!-- signature:riwo.core.operation.redirect-time-time-member -->

The stored timeout in whole milliseconds. Operations that support this adapter read the value when initiating work.

#### `redirect_time(token, duration)` <a name="redirect-time-duration"></a>

<!-- signature:riwo.core.operation.redirect-time-duration -->

Wraps a token with a relative timeout. The duration is converted to milliseconds and sub-millisecond remainders are truncated.

#### `redirect_time(token, time_point)` <a name="redirect-time-time-point"></a>

<!-- signature:riwo.core.operation.redirect-time-time-point -->

Wraps a token with an absolute deadline. The deadline is compared with `system_clock::now()`, converted to milliseconds, and past deadlines become a zero timeout.

### Compose token adapters <a name="token-operators"></a>

#### `token \| error` <a name="token-operator-error"></a>

<!-- signature:riwo.core.operation.token-operator-error -->

Redirects the operation's error into `error_code`. When the token already carries a timeout, the timeout is preserved.

#### `token \| cancellation_slot` <a name="token-operator-cancellation-slot"></a>

<!-- signature:riwo.core.operation.token-operator-cancellation-slot -->

Associates a cancellation slot with the token. A token that already carries a timeout keeps that timeout after binding.

#### `token \| duration` <a name="token-operator-duration"></a>

<!-- signature:riwo.core.operation.token-operator-duration -->

Adds a relative timeout to the token. Import `riwo::operators::operator|` before using the pipe form.

#### `token \| time_point` <a name="token-operator-time-point"></a>

<!-- signature:riwo.core.operation.token-operator-time-point -->

Adds an absolute deadline to the token. The deadline follows the conversion rules of `redirect_time(token, time_point)`.

#### `token \| as_tuple` <a name="token-operator-as-tuple"></a>

<!-- signature:riwo.core.operation.token-operator-as-tuple -->

Applies the supplied tuple adapter to the token. This is the pipe equivalent of calling `as_tuple(token)`.

#### `token \| as_expected` <a name="token-operator-as-expected"></a>

<!-- signature:riwo.core.operation.token-operator-as-expected -->

Applies the supplied expected adapter to the token. See [riwo::as_expected_t](as-expected.md) for its result model and supported tokens.

### Inspect adapted tokens <a name="token-helpers"></a>

#### `get_associated_redirect_time(token, default_duration)` <a name="get-associated-redirect-time-default"></a>

<!-- signature:riwo.core.operation.get-associated-redirect-time-default -->

Returns the timeout carried by a redirect-time token, or converts and returns `def_time` when the token has no timeout.

#### `get_associated_redirect_time(token)` <a name="get-associated-redirect-time"></a>

<!-- signature:riwo.core.operation.get-associated-redirect-time -->

Returns the timeout carried by a redirect-time token, or zero milliseconds when no timeout is present.

#### `unbound_redirect_time(token)` <a name="unbound-redirect-time"></a>

<!-- signature:riwo.core.operation.unbound-redirect-time -->

Returns the wrapped token when `token` carries a redirect-time adapter. Otherwise, returns the original token with its value category preserved.

## Behavior <a name="behavior"></a>

Choose the completion token at the call site to select the operation's result form. `use_awaitable` is intended for `co_await`, `use_future` returns a future, `use_sync` returns supported results directly, and `detached` discards the completion result. The operation must support the selected token and the execution context must remain alive until asynchronous work completes.

Riwo's awaitable and future tokens adapt completion signatures that begin with `error_code`. Awaitable operations report that error by throwing `std::system_error`; future operations store the exception in the future. Use `as_tuple` or `redirect_error` when the caller needs to inspect an error value directly. `as_expected` adapts supported operations to return `expected` values.

`redirect_time` stores a relative timeout as milliseconds. Durations are truncated to whole milliseconds. An absolute deadline is measured against `system_clock::now()`, and a deadline already in the past becomes zero milliseconds. The adapter only affects operations that read the Riwo timeout token.

## Errors, cancellation, and lifetime <a name="errors"></a>

An operation reports errors according to its completion signature and the selected token. Awaitable and future adapters convert a leading `error_code` into an exception, while `as_tuple`, `redirect_error`, and `as_expected` expose errors through values or an output reference. Exceptions thrown by an operation or its handler continue to follow that operation's executor and completion-token rules.

The `redirect_error` adapter stores the supplied `error_code` by reference, so that object must outlive the operation. A cancellation slot must remain usable for the operation's lifetime. `detached` provides no result channel, so arrange separate error handling and keep captured state alive until completion.

## Related documentation <a name="related"></a>

- [Result and optional value types](result-types-api.md)
- [riwo::as_expected_t](as-expected.md)
- [error_code_adapter](error-code-adapter.md)
- [Execution scheduling functions](execution-scheduling-api.md)
- [Completion token concepts and traits](operation-token-concepts-api.md)
- [How Core execution schedules work](execution-model.md)
