Adapt callback based asynchronous operations to Riwo's completion token model, or arrange for an object to be deleted on the executor that owns its use. This page covers the public helpers in `<riwo/core/execution.h>` that support those tasks.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/execution.h>` and link Core.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations <a name="declarations"></a>

### Repeating timer work <a name="start-timer"></a>

#### `start_timer(exec, duration, work, immediately)` <a name="start-timer-executor"></a>

<!-- signature:riwo.core.start-timer.executor -->

Invokes `work` repeatedly at the requested interval on the given executor. When `immediately` is true, the first invocation occurs before the first interval wait. A callable may accept the timer cancellation function to stop future repetitions.

#### `start_timer(duration, work, immediately)` <a name="start-timer-default"></a>

<!-- signature:riwo.core.start-timer.default -->

Uses the default context. Retain and call the returned cancellation function when the repeating operation should stop.

### Adapt callback based work <a name="async-work"></a>

#### `basic_async_work<Exec, Args...>` <a name="basic-async-work"></a>

<!-- signature:riwo.core.basic-async-work -->

Adapts a wake-up callback that receives an Asio completion handler into a token-based operation. `Exec` describes the executor type and `Args...` are the completion arguments. The class cannot be copied or moved.

#### `basic_async_work::handler_t` <a name="async-work-handler-type"></a>

<!-- signature:riwo.core.basic-async-work.handler-type -->

The completion handler type used by this adapter. It is an Asio implementation type, so most applications should let `handle()` infer it rather than name it directly.

#### `basic_async_work::basic_async_work()` <a name="async-work-constructor"></a>

<!-- signature:riwo.core.basic-async-work.constructor -->

Constructs the stateless adapter. There is no per-instance operation state to initialize.

#### `basic_async_work::is_wake_up_v<T>` <a name="async-work-wake-up-trait"></a>

<!-- signature:riwo.core.basic-async-work.is-wake-up -->

Compile-time predicate for whether the wake-up callable accepts the completion handler in one of the supported forms.

#### `basic_async_work::is_token_v<T>` <a name="async-work-token-trait"></a>

<!-- signature:riwo.core.basic-async-work.is-token -->

Compile-time predicate for whether a completion token accepts the operation's result argument types.

#### `basic_async_work::handle(exec, wake_up, token)` <a name="async-work-handle-executor"></a>

<!-- signature:riwo.core.basic-async-work.handle-executor -->

Starts the adapter on an explicit executor. The wake-up receives the completion handler as an rvalue, and may also accept an `asio::any_io_executor`. Use the completion handler exactly once when the underlying operation finishes.

#### `basic_async_work::handle(wake_up, token)` <a name="async-work-handle"></a>

<!-- signature:riwo.core.basic-async-work.handle -->

Starts the adapter using the completion handler's associated executor. The default token is `use_awaitable`, so this overload can be awaited from a coroutine.

#### `async_work<Args...>` <a name="async-work-alias"></a>

<!-- signature:riwo.core.async-work -->

Convenience alias using `asio::any_io_executor` for the adapter's executor type.

### Defer object destruction <a name="delete-later"></a>

#### `delete_later(exec, obj)` <a name="delete-later-executor"></a>

<!-- signature:riwo.core.delete-later.executor -->

Queues `delete obj` on the supplied executor. Transfer responsibility for deletion to this call and ensure the executor will continue running long enough to process it.

#### `delete_later(exec_context, obj)` <a name="delete-later-context"></a>

<!-- signature:riwo.core.delete-later.context -->

Queues deletion on the supplied execution context. The object must remain valid until the queued handler executes.

#### `delete_later(obj)` <a name="delete-later-default"></a>

<!-- signature:riwo.core.delete-later -->

Queues deletion on the default context. The object is not deleted synchronously by this call.

### Timer and callback template constraints <a name="async-work-constraints"></a>

#### `timer_work<Work>` <a name="timer-work"></a>

<!-- signature:riwo.core.timer-work -->

Accepts dispatchable work or a callable that accepts `work_canceller_t`. The latter form gives the worker a way to stop the timer from inside a tick.


#### `async_wake_up<Func, Handler>` <a name="async-wake-up"></a>

<!-- signature:riwo.core.async-wake-up -->

Requires an rvalue-reference handler and a function callable with the moved handler alone or with the moved handler and an `asio::any_io_executor`.

## Behavior <a name="behavior"></a>

An adapter is typically used where a library starts an operation by accepting a callback and later invokes that callback with completion values. The callback should retain and complete the supplied handler only when the operation has reached its documented completion point. If an operation can fail, pass the error as one of `Args...` so tokens that support error handling can observe it.

## Errors and lifetime <a name="errors"></a>

These helpers do not add cancellation to an adapted operation. Cancellation must be implemented by the wake-up operation and delivered through its completion handler. `delete_later()` stores a raw pointer in queued work, so the pointed object must not be deleted elsewhere and the selected executor or context must outlive the handler.

## Related documentation <a name="related"></a>

- [Execution scheduling functions](execution-scheduling-api.md)
- [How Core execution schedules work](execution-model.md)
- [Schedule and stop Core work](schedule-work.md)
