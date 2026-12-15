Schedule callbacks and coroutines on Riwo's default event loop or on an explicit executor. Choose `dispatch()` when compatible work may run immediately, `post()` when it must be queued, and the timed overloads when work has a deadline.

- [Enter or inspect the default event loop]({{api:riwo.core.io-context}})
- [Schedule immediate work]({{api:riwo.core.dispatch.default}})
- [Schedule delayed work]({{api:riwo.core.post.after-default}})
- [Sleep in a coroutine]({{api:riwo.core.sleep-for.default}})

## Header and CMake {#header-and-cmake}

Include `<riwo/core/execution.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations {#declarations}

These functions are in namespace `riwo`. The default overloads use `io_context()`; overloads accepting an executor submit work to that executor.

### Default context and executor {#context}

#### `io_context_t` {#io-context-type}

{{signature:riwo.core.io-context-type}}

The type of the process-wide default Asio context. Use the reference returned by `io_context()` when integrating with APIs that require the context itself.

#### `io_executor_t` {#io-executor-type}

{{signature:riwo.core.io-executor-type}}

The default context's executor type. An executor can be copied and passed to APIs that schedule work without exposing the context object.

#### `io_context()` {#io-context}

{{signature:riwo.core.io-context}}

Returns a reference to the default context. The context is shared process state, so callers should not destroy it or independently run it while `riwo::exec()` owns its lifecycle.

#### `get_executor()` {#get-executor}

{{signature:riwo.core.get-executor}}

Returns the default context's executor by value. Pass it explicitly when an operation should use the default event loop but the API accepts an executor.

### Enter and inspect event loops {#event-loops}

#### `exec(io_context_t&)` {#exec-context}

{{signature:riwo.core.exec-context}}

Runs the supplied context on the calling thread until its work is exhausted or the context is stopped. This overload does not change the lifecycle state queried by `is_run()`, which reports only the default loop.

#### `exec_detach(io_context_t&)` {#exec-detach}

{{signature:riwo.core.exec-detach}}

Starts `exec(ioc)` on a detached thread. The context must outlive that thread and all its handlers. Use an owned thread and join it yourself when the application needs an explicit shutdown and lifetime boundary.

#### `is_run()` {#is-run}

{{signature:riwo.core.is-run}}

Reports whether the default `exec()` loop is active. It does not report whether an independently supplied `io_context_t` is running.

### Dispatch and queue work {#dispatch-post}

#### `dispatch(exec, work, token)` {#dispatch-executor}

{{signature:riwo.core.dispatch.executor}}

Schedules a callable or awaitable on `exec`. The work may run immediately if the current execution context is compatible with that executor. Otherwise it is queued. The completion token controls whether the result is detached, returned through a future, or delivered asynchronously.

#### `dispatch(work, token)` {#dispatch-default}

{{signature:riwo.core.dispatch.default}}

Uses the default context. Use this overload for application work that belongs to the default event loop. Code that must always yield to a later queue turn should use `post()` instead.

#### `post(exec, work, token)` {#post-executor}

{{signature:riwo.core.post.executor}}

Queues work on `exec`, including when called from a handler already running on that executor. This creates a scheduling point before the submitted work begins.

#### `post(work, token)` {#post-default}

{{signature:riwo.core.post.default}}

Queues work on the default context. Its token and return behavior match `dispatch()`.

### Schedule work for later {#timed-post}

#### `post(exec, duration, work)` {#post-after-executor}

{{signature:riwo.core.post.after-executor}}

Schedules work on `exec` after a relative duration and returns a cancellation function. Non-positive durations are treated as an immediate expiry by the timer conversion.

#### `post(duration, work)` {#post-after-default}

{{signature:riwo.core.post.after-default}}

Uses the default executor. Keep the returned `work_canceller_t` if the operation may need cancellation before its timer expires.

#### `post(exec, time_point, work)` {#post-at-executor}

{{signature:riwo.core.post.at-executor}}

Schedules work on `exec` at the supplied clock time point and returns a cancellation function.

#### `post(time_point, work)` {#post-at-default}

{{signature:riwo.core.post.at-default}}

Schedules against the default executor at an absolute time. Use a clock with a time point suitable for the operation's deadline.

#### `work_canceller_t` {#work-canceller-type}

{{signature:riwo.core.work-canceller-type}}

A callable cancellation handle returned by timed `post()` and `start_timer()`. Calling it requests cancellation of the timer. If expiry has already dispatched the work, cancellation cannot undo that work.

### Wait for a duration or deadline {#sleep}

#### `sleep_for(exec, duration, token)` {#sleep-for-executor}

{{signature:riwo.core.sleep-for.executor}}

Waits for a relative duration using the supplied executor. The default token is `use_awaitable`, making this overload suitable for `co_await`.

#### `sleep_for(duration, token)` {#sleep-for-default}

{{signature:riwo.core.sleep-for.default}}

Without a token, blocks the calling thread. Pass `use_awaitable` from a coroutine to suspend it instead, or pass another supported completion token for asynchronous completion.

#### `sleep_until(exec, time_point, token)` {#sleep-until-executor}

{{signature:riwo.core.sleep-until.executor}}

Suspends until the specified time point using the supplied executor. The default token is `use_awaitable`.

#### `sleep_until(time_point, token)` {#sleep-until-default}

{{signature:riwo.core.sleep-until.default}}

Without a token, blocks the calling thread until the deadline. Pass an asynchronous token to wait without blocking the caller.

### Run work with a temporary context {#local-dispatch-overloads}

#### `local_dispatch(exec, work, token)` {#local-dispatch-executor-token}

{{signature:riwo.core.local-dispatch.executor-token}}

Temporarily runs work using the supplied execution context. Use it to complete work against a context without starting a long-lived event loop for the process.

#### `local_dispatch(exec, work)` {#local-dispatch-executor}

{{signature:riwo.core.local-dispatch.executor}}

Uses the detached completion token with the supplied context. Keep the context alive until the scheduled work has finished.

#### `local_dispatch(work, token)` {#local-dispatch-token}

{{signature:riwo.core.local-dispatch.token}}

Creates a temporary context for synchronous completion, or schedules asynchronous completion on Asio's system executor so the temporary context does not disappear while a continuation is pending.

#### `local_dispatch(work)` {#local-dispatch}

{{signature:riwo.core.local-dispatch}}

Runs detached work using a temporary context and worker thread. Since the result is detached, exceptions are not returned to the caller as a result value.

### Template constraints for dispatch, sleep, and the default executor {#execution-constraints}

#### `dispatch_work<Work>` {#dispatch-work}

{{signature:riwo.core.dispatch-work}}

Accepts work callable without arguments or an awaitable object. Dispatch invokes a callable and awaits its result when that result is an awaitable.


#### `dispatch_token<Token, Work>` {#dispatch-token}

{{signature:riwo.core.dispatch-token}}

First checks whether `Work` satisfies `dispatch_work`. For void work, the completion signature carries only `std::exception_ptr`. For other work, it also carries the result, using the awaited value type when applicable.


#### `sleep_opt_token<Token>` {#sleep-opt-token}

{{signature:riwo.core.sleep-opt-token}}

Matches a token for a sleep operation completing with `riwo::error_code`. The check strips cv and reference qualifiers and excludes the deferred token.


#### `co_sleep_opt_token<Token>` {#co-sleep-opt-token}

{{signature:riwo.core.co-sleep-opt-token}}

Applies `sleep_opt_token` and excludes tokens classified as synchronous for the coroutine sleep overloads.


#### `is_match_def_exec<NativeExec>` {#match-default-executor-trait}

{{signature:riwo.core.match-default-executor-trait}}

Checks whether the specified type satisfies the executor trait and can be constructed from the result of `get_executor()`.


#### `is_match_def_exec<NativeExec>::value` {#match-default-executor-value}

{{signature:riwo.core.match-default-executor-value}}

Holds the compile-time result of the default-executor compatibility check.


#### `is_match_def_exec_v<NativeExec>` {#match-default-executor-v}

{{signature:riwo.core.match-default-executor-v}}

Variable template exposing `is_match_def_exec<NativeExec>::value`.


#### `match_def_exec<NativeExec>` {#match-default-executor}

{{signature:riwo.core.match-default-executor}}

Concept form of the same check. Use it to constrain a default-executor overload.

## Behavior {#behavior}

The following pattern queues a callback on the default context, then starts that context on the calling thread:

```cpp
riwo::post([] {
	// Runs from the default event loop.
});
riwo::exec();
```

Use `dispatch()` for inline-capable work and `post()` for an unconditional queueing point. For non-void synchronous work, select a completion token such as `riwo::use_future` to retrieve a future. When passing a coroutine or a callable that returns an awaitable, choose a compatible asynchronous token and keep the executor alive until completion.

## Errors, cancellation, and lifetime {#errors}

`exec()` throws `riwo::runtime_error` if the default loop is already active. Exceptions from callbacks are propagated by the execution mechanism, so handle them in the callback or in the asynchronous completion path. Timed `post()` returns a cancellation callable, but cancellation only affects the pending timer. The detached `exec_detach()` overload retains a reference to the supplied context, so that context must remain alive through thread completion.

## Related documentation {#related}

- {{page:core.execution-model}}
- {{page:core.schedule-work}}
- {{page:core.execution}}
- {{page:api.core.execution}}
