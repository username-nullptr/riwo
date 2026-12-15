Use a `condition_variable` to suspend a coroutine until shared state may have changed. Protect the state with a `unique_lock`, update it while holding the same mutex, and check a predicate after every wake-up.

- [Wait with a predicate]({{api:riwo.coro.condition-variable.wait-predicate}})
- [Notify one or all waiters]({{api:riwo.coro.condition-variable.notify-one}})
- [Use a timed wait]({{api:riwo.coro.condition-variable.wait-for-predicate}})

## Header and CMake {#header-and-cmake}

Include `<riwo/coro/condition_variable.h>` and link the Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations {#declarations}

### `condition_variable` {#condition-variable}

{{signature:riwo.coro.condition-variable}}

The condition variable stores waiters until a notification or timeout completes them. It cannot be copied or moved.

### Construction and destruction {#lifetime}

#### Constructor {#condition-variable-construct}

{{signature:riwo.coro.condition-variable.construct}}

Creates a condition variable with an empty wait queue.

#### Destructor {#condition-variable-destroy}

{{signature:riwo.coro.condition-variable.destroy}}

Keep the condition variable and the lock's mutex alive until all waits have completed. A notification does not store a permit for a future waiter.

### `wait` without a predicate {#wait}

#### `wait(lock)` {#condition-variable-wait}

{{signature:riwo.coro.condition-variable.wait}}

Uses the current coroutine executor. It releases the held lock while waiting and reacquires it before returning after notification.

#### `wait(exec, lock)` {#condition-variable-wait-on}

{{signature:riwo.coro.condition-variable.wait-on}}

The wait operation registers the current coroutine, releases `lock`, and reacquires it before resuming. The overload with `exec` uses that scheduler for the suspended operation. The no-executor overload uses the current coroutine executor. A wake-up only means that the condition variable notified the waiter. Always check shared state while holding the lock.

### Predicate `wait` {#wait-predicate}

#### `wait(lock, pred)` {#condition-variable-wait-predicate}

{{signature:riwo.coro.condition-variable.wait-predicate}}

Checks `pred` with the lock held. If false, waits using the current coroutine executor and checks again after reacquiring the lock.

#### `wait(exec, lock, pred)` {#condition-variable-wait-predicate-on}

{{signature:riwo.coro.condition-variable.wait-predicate-on}}

The predicate overload repeats the wait until `pred()` returns true. It checks the predicate while the lock is held and handles notifications that arrive before the predicate becomes true.

### Notifications {#notify}

#### `notify_one()` {#condition-variable-notify-one}

{{signature:riwo.coro.condition-variable.notify-one}}

Wakes one queued waiter, skipping waiters already completed by a timeout. A woken waiter still has to reacquire its lock.

#### `notify_all()` {#condition-variable-notify-all}

{{signature:riwo.coro.condition-variable.notify-all}}

`notify_one()` resumes one queued waiter, if any. `notify_all()` resumes the waiters queued at that call. If no waiter is queued, the notification is discarded. Notifications do not acquire the associated mutex for you.

### Timed `wait_for` {#wait-for}

#### `wait_for(lock, rtime)` {#condition-variable-wait-for}

{{signature:riwo.coro.condition-variable.wait-for}}

Waits for a notification within the relative duration using the current coroutine executor. Returns `false` on timeout and reacquires the lock either way.

#### `wait_for(lock, rtime, pred)` {#condition-variable-wait-for-predicate}

{{signature:riwo.coro.condition-variable.wait-for-predicate}}

Computes one deadline from the relative duration and checks `pred` after each wake while holding the lock. The result reports whether the predicate holds.

#### `wait_for(exec, lock, rtime)` {#condition-variable-wait-for-on}

{{signature:riwo.coro.condition-variable.wait-for-on}}

Uses `exec` for the relative wait and lock reacquisition. Returns `true` if notification wins, or `false` if the timer expires first.

#### `wait_for(exec, lock, rtime, pred)` {#condition-variable-wait-for-predicate-on}

{{signature:riwo.coro.condition-variable.wait-for-predicate-on}}

The no-predicate overload returns `true` if notified and `false` if the timeout expires. The predicate overload returns whether the predicate became true by the end of the wait. The overloads with `exec` use that scheduler. The other overloads use the current coroutine executor.

### Timed `wait_until` {#wait-until}

#### `wait_until(lock, atime)` {#condition-variable-wait-until}

{{signature:riwo.coro.condition-variable.wait-until}}

Uses the current coroutine executor to await notification until `atime`. Reacquires the lock before reporting whether the wait was notified.

#### `wait_until(lock, atime, pred)` {#condition-variable-wait-until-predicate}

{{signature:riwo.coro.condition-variable.wait-until-predicate}}

Rechecks `pred` after each wake through the same absolute deadline, using the current coroutine executor. It checks again with the lock held after timeout.

#### `wait_until(exec, lock, atime)` {#condition-variable-wait-until-on}

{{signature:riwo.coro.condition-variable.wait-until-on}}

Translates `atime` to a steady-clock deadline and uses `exec` for the timed wait and lock reacquisition. The result distinguishes notification from timeout.

#### `wait_until(exec, lock, atime, pred)` {#condition-variable-wait-until-predicate-on}

{{signature:riwo.coro.condition-variable.wait-until-predicate-on}}

These overloads wait until an absolute time point. Without a predicate, the result reports whether notification beat the deadline. With a predicate, the result reports whether the predicate holds after checking at wake-up or timeout. Explicit-executor overloads route the operation through `exec`.

## Behavior {#behavior}

The producer changes the predicate while holding the mutex, releases the lock, then notifies. The consumer uses the predicate overload:

{{snippet:coro.condition-variable.wait-and-notify}}

## Errors and lifetime {#errors}

The wait operation temporarily releases the lock and reacquires it before returning. The caller must pass a lock associated with a live mutex and should own that lock before starting the wait. Destroying the condition variable while a wait is pending invalidates the wait operation. The API has no cancellation-token parameter.

## Related documentation {#related}

- {{page:coro.example.condition-variable}}
- {{page:api.coro.mutex}}
- {{page:api.coro.shared-mutex}}
- {{page:module.coro}}
