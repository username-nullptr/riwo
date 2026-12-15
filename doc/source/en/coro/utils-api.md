Coroutine utilities provide asynchronous delays, waits for standard futures and threads, and explicit executor switching.

- [Suspend for a duration](utils-api.md#sleep-for)
- [Wait for a future or thread](utils-api.md#wait-future)
- [Switch executors](utils-api.md#goto-exec)
- [Use coroutine duration literals](utils-api.md#literal-ms-integer)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/coro/utils.h>` and link the Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations <a name="declarations"></a>

### Delays <a name="delays"></a>

### `sleep_for` <a name="sleep-for"></a>

<!-- signature:riwo.coro.sleep-for -->

Delays for `rtime` using the supplied executor. The completion token selects the return form, with `use_awaitable` as the default.

#### `sleep_for(rtime, token)` <a name="sleep-for-current"></a>

<!-- signature:riwo.coro.sleep-for-current -->

The explicit-executor overload schedules the timer through `exec`. The other overload uses the current coroutine executor. The default completion token is `use_awaitable`. Supplying a synchronous completion token or another supported asynchronous token changes the return form according to that token.

### `sleep_until` <a name="sleep-until"></a>

<!-- signature:riwo.coro.sleep-until -->

Delays until the absolute time point `atime`, scheduling the timer through the supplied executor.

#### `sleep_until(atime, token)` <a name="sleep-until-current"></a>

<!-- signature:riwo.coro.sleep-until-current -->

Waits until the specified time point. The explicit-executor overload uses `exec`; the no-executor overload uses the current coroutine executor. Time points are translated to the timer's steady-clock deadline when the operation starts.

## Waiting for results and threads <a name="wait"></a>

### `wait(std::future)` <a name="wait-future"></a>

<!-- signature:riwo.coro.wait-future -->

Suspends the coroutine until the future is ready, then returns the value from `future.get()`. For `std::future<void>`, the awaitable completes with no value. Since `get()` consumes the future's shared state, the future is usable only once. Keep the future alive until the await completes. Exceptions from the future result are delivered through the await operation.

### `wait(thread_pool)` <a name="wait-pool"></a>

<!-- signature:riwo.coro.wait-pool -->

Suspends until the thread pool's blocking `wait()` operation completes. This operation does not call `stop()` for you. If the pool still has work that keeps its threads running, the await remains pending. Keep the pool alive until the await completes.

### `wait(thread)` and `wait(jthread)` <a name="wait-thread"></a>

<!-- signature:riwo.coro.wait-thread -->

Joins the borrowed `std::thread` on the local worker executor while the coroutine is suspended. Keep the thread object alive and joinable until completion.

#### `wait(thread)` <a name="wait-jthread"></a>

<!-- signature:riwo.coro.wait-jthread -->

These overloads await the thread's completion by calling `join()`. They do not request stop on a `jthread`. The thread must be joinable and must remain alive until the await completes. Joining a non-joinable thread or joining the current thread reports `std::system_error` through the awaitable.

## Executor switching <a name="executor-switching"></a>

### `goto_exec` <a name="goto-exec"></a>

<!-- signature:riwo.coro.goto-exec -->

Posts the suspended coroutine to `exec` and returns the executor on which it was suspended before the switch. With no argument, the target is the default Riwo executor. Use the returned executor if later work must resume on the previous context.

### `goto_thread` <a name="goto-thread"></a>

<!-- signature:riwo.coro.goto-thread -->

Starts a detached worker thread for the continuation and returns the previous executor. The created thread is not exposed for joining or cancellation. Keep any referenced data alive for the continuation and avoid using this operation when the task must be bound to a managed thread lifetime.

## Error-token helper <a name="check-error"></a>

<!-- signature:riwo.coro.check-error -->

`check_error` adapts an error code to supported asynchronous completion tokens. With `use_awaitable`, it throws the corresponding system error when `error` is set and returns `true` on success. With `redirect_error`, it stores the error in the token and returns `false`. Cancellation-slot and redirect-time wrappers are unwrapped recursively. The token is a mutable lvalue because the helper may update it.

## Duration literals <a name="duration-literals"></a>

Import `riwo::coro::literals` to use the suffixes in a coroutine expression. Each literal returns an `awaitable<error_code>` that completes after the requested delay.

### Integer literals <a name="integer-literals"></a>

#### Integer literal `_y` <a name="literal-y-integer"></a>

<!-- signature:riwo.coro.literal-y-integer -->

Await `1_y` to delay for 1 year. The integer amount is checked at compile time against `std::chrono::years`.

#### Integer literal `_mon` <a name="literal-mon-integer"></a>

<!-- signature:riwo.coro.literal-mon-integer -->

Await `1_mon` to delay for 1 month. The integer amount is checked at compile time against `std::chrono::months`.

#### Integer literal `_d` <a name="literal-d-integer"></a>

<!-- signature:riwo.coro.literal-d-integer -->

Await `1_d` to delay for 1 day. The integer amount is checked at compile time against `std::chrono::days`.

#### Integer literal `_h` <a name="literal-h-integer"></a>

<!-- signature:riwo.coro.literal-h-integer -->

Await `2_h` to delay for 2 hours. The integer amount is checked at compile time against `std::chrono::hours`.

#### Integer literal `_min` <a name="literal-min-integer"></a>

<!-- signature:riwo.coro.literal-min-integer -->

Await `2_min` to delay for 2 minutes. The integer amount is checked at compile time against `std::chrono::minutes`.

#### Integer literal `_s` <a name="literal-s-integer"></a>

<!-- signature:riwo.coro.literal-s-integer -->

Await `2_s` to delay for 2 seconds. The integer amount is checked at compile time against `std::chrono::seconds`.

#### Integer literal `_ms` <a name="literal-ms-integer"></a>

<!-- signature:riwo.coro.literal-ms-integer -->

Await `250_ms` to delay for 250 milliseconds. The integer amount is checked at compile time against `std::chrono::milliseconds`.

#### Integer literal `_us` <a name="literal-us-integer"></a>

<!-- signature:riwo.coro.literal-us-integer -->

Await `250_us` to delay for 250 microseconds. The integer amount is checked at compile time against `std::chrono::microseconds`.

#### Integer literal `_ns` <a name="literal-ns-integer"></a>

<!-- signature:riwo.coro.literal-ns-integer -->

Await `250_ns` to delay for 250 nanoseconds. The integer amount is checked at compile time against `std::chrono::nanoseconds`.

The integer form is parsed at compile time. It accepts C++ digit separators and the integer literal bases supported by the compiler. Invalid digits or values outside the duration representation fail compilation.

### Floating-point literals <a name="floating-literals"></a>

#### Floating-point literal `_y` <a name="literal-y-floating"></a>

<!-- signature:riwo.coro.literal-y-floating -->

Await `0.5_y` for a fractional delay in years. The input uses a `long double` count of the `std::chrono::years` period.

#### Floating-point literal `_mon` <a name="literal-mon-floating"></a>

<!-- signature:riwo.coro.literal-mon-floating -->

Await `1.5_mon` for a fractional delay in months. The input uses a `long double` count of the `std::chrono::months` period.

#### Floating-point literal `_d` <a name="literal-d-floating"></a>

<!-- signature:riwo.coro.literal-d-floating -->

Await `0.5_d` for a fractional delay in days. The input uses a `long double` count of the `std::chrono::days` period.

#### Floating-point literal `_h` <a name="literal-h-floating"></a>

<!-- signature:riwo.coro.literal-h-floating -->

Await `1.5_h` for a fractional delay in hours. The input uses a `long double` count of the `std::chrono::hours` period.

#### Floating-point literal `_min` <a name="literal-min-floating"></a>

<!-- signature:riwo.coro.literal-min-floating -->

Await `0.5_min` for a fractional delay in minutes. The input uses a `long double` count of the `std::chrono::minutes` period.

#### Floating-point literal `_s` <a name="literal-s-floating"></a>

<!-- signature:riwo.coro.literal-s-floating -->

Await `0.5_s` for a fractional delay in seconds. The input uses a `long double` count of the `std::chrono::seconds` period.

#### Floating-point literal `_ms` <a name="literal-ms-floating"></a>

<!-- signature:riwo.coro.literal-ms-floating -->

Await `1.5_ms` for a fractional delay in milliseconds. The input uses a `long double` count of the `std::chrono::milliseconds` period.

#### Floating-point literal `_us` <a name="literal-us-floating"></a>

<!-- signature:riwo.coro.literal-us-floating -->

Await `1.5_us` for a fractional delay in microseconds. The input uses a `long double` count of the `std::chrono::microseconds` period.

#### Floating-point literal `_ns` <a name="literal-ns-floating"></a>

<!-- signature:riwo.coro.literal-ns-floating -->

The floating `_ns` form takes a `long double` nanosecond count, for example `1.5_ns`.

The floating-point form expresses a fractional amount in the selected duration unit. The suffixes correspond to `std::chrono::years`, `months`, `days`, `hours`, `minutes`, `seconds`, `milliseconds`, `microseconds`, and `nanoseconds`.

## Behavior <a name="behavior"></a>

The [Coroutine basics example](basics-example.md) combines a delay, a future and a thread switch in one coroutine.

Including `<riwo/coro/utils.h>` also brings `asio::experimental::awaitable_operators` into unqualified lookup. Those operators come from the configured Asio provider.

## Errors, cancellation, and lifetime <a name="errors"></a>

Awaiting an operation with `use_awaitable` follows its completion-token error behavior. `check_error` is the helper for writing the same behavior explicitly. The delay and switching functions do not expose a separate cancellation parameter. A cancellation-capable completion token can be supplied where accepted by the operation.

Keep futures, threads, executors, and objects referenced by pending coroutine work alive until their awaitables complete. A detached thread from `goto_thread()` has no join handle, so the continuation must not rely on cleanup that requires joining that thread.

## Related documentation <a name="related"></a>

- [Start and coordinate a coroutine](start-and-coordinate.md)
- [Coroutine basics example](basics-example.md)
- [mutex and unique_lock](mutex-api.md)
- [Coroutine Module](../modules/coroutine-index.md)
