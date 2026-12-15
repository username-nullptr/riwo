Use a `condition_variable` to suspend a coroutine until shared state may have changed. Protect the state with a `unique_lock`, update it while holding the same mutex, and check a predicate after every wake-up.

- [Wait with a predicate](condition-variable-api.md#condition-variable-wait-predicate)
- [Notify one or all waiters](condition-variable-api.md#condition-variable-notify-one)
- [Use a timed wait](condition-variable-api.md#condition-variable-wait-for-predicate)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/coro/condition_variable.h>` and link the Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations <a name="declarations"></a>

### `condition_variable` <a name="condition-variable"></a>

<!-- signature:riwo.coro.condition-variable -->

The condition variable stores waiters until a notification or timeout completes them. It cannot be copied or moved.

### Construction and destruction <a name="lifetime"></a>

#### Constructor <a name="condition-variable-construct"></a>

<!-- signature:riwo.coro.condition-variable.construct -->

Creates a condition variable with an empty wait queue.

#### Destructor <a name="condition-variable-destroy"></a>

<!-- signature:riwo.coro.condition-variable.destroy -->

Keep the condition variable and the lock's mutex alive until all waits have completed. A notification does not store a permit for a future waiter.

### `wait` without a predicate <a name="wait"></a>

#### `wait(lock)` <a name="condition-variable-wait"></a>

<!-- signature:riwo.coro.condition-variable.wait -->

Uses the current coroutine executor. It releases the held lock while waiting and reacquires it before returning after notification.

#### `wait(exec, lock)` <a name="condition-variable-wait-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-on -->

The wait operation registers the current coroutine, releases `lock`, and reacquires it before resuming. The overload with `exec` uses that scheduler for the suspended operation. The no-executor overload uses the current coroutine executor. A wake-up only means that the condition variable notified the waiter. Always check shared state while holding the lock.

### Predicate `wait` <a name="wait-predicate"></a>

#### `wait(lock, pred)` <a name="condition-variable-wait-predicate"></a>

<!-- signature:riwo.coro.condition-variable.wait-predicate -->

Checks `pred` with the lock held. If false, waits using the current coroutine executor and checks again after reacquiring the lock.

#### `wait(exec, lock, pred)` <a name="condition-variable-wait-predicate-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-predicate-on -->

The predicate overload repeats the wait until `pred()` returns true. It checks the predicate while the lock is held and handles notifications that arrive before the predicate becomes true.

### Notifications <a name="notify"></a>

#### `notify_one()` <a name="condition-variable-notify-one"></a>

<!-- signature:riwo.coro.condition-variable.notify-one -->

Wakes one queued waiter, skipping waiters already completed by a timeout. A woken waiter still has to reacquire its lock.

#### `notify_all()` <a name="condition-variable-notify-all"></a>

<!-- signature:riwo.coro.condition-variable.notify-all -->

`notify_one()` resumes one queued waiter, if any. `notify_all()` resumes the waiters queued at that call. If no waiter is queued, the notification is discarded. Notifications do not acquire the associated mutex for you.

### Timed `wait_for` <a name="wait-for"></a>

#### `wait_for(lock, rtime)` <a name="condition-variable-wait-for"></a>

<!-- signature:riwo.coro.condition-variable.wait-for -->

Waits for a notification within the relative duration using the current coroutine executor. Returns `false` on timeout and reacquires the lock either way.

#### `wait_for(lock, rtime, pred)` <a name="condition-variable-wait-for-predicate"></a>

<!-- signature:riwo.coro.condition-variable.wait-for-predicate -->

Computes one deadline from the relative duration and checks `pred` after each wake while holding the lock. The result reports whether the predicate holds.

#### `wait_for(exec, lock, rtime)` <a name="condition-variable-wait-for-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-for-on -->

Uses `exec` for the relative wait and lock reacquisition. Returns `true` if notification wins, or `false` if the timer expires first.

#### `wait_for(exec, lock, rtime, pred)` <a name="condition-variable-wait-for-predicate-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-for-predicate-on -->

The no-predicate overload returns `true` if notified and `false` if the timeout expires. The predicate overload returns whether the predicate became true by the end of the wait. The overloads with `exec` use that scheduler. The other overloads use the current coroutine executor.

### Timed `wait_until` <a name="wait-until"></a>

#### `wait_until(lock, atime)` <a name="condition-variable-wait-until"></a>

<!-- signature:riwo.coro.condition-variable.wait-until -->

Uses the current coroutine executor to await notification until `atime`. Reacquires the lock before reporting whether the wait was notified.

#### `wait_until(lock, atime, pred)` <a name="condition-variable-wait-until-predicate"></a>

<!-- signature:riwo.coro.condition-variable.wait-until-predicate -->

Rechecks `pred` after each wake through the same absolute deadline, using the current coroutine executor. It checks again with the lock held after timeout.

#### `wait_until(exec, lock, atime)` <a name="condition-variable-wait-until-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-until-on -->

Translates `atime` to a steady-clock deadline and uses `exec` for the timed wait and lock reacquisition. The result distinguishes notification from timeout.

#### `wait_until(exec, lock, atime, pred)` <a name="condition-variable-wait-until-predicate-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-until-predicate-on -->

These overloads wait until an absolute time point. Without a predicate, the result reports whether notification beat the deadline. With a predicate, the result reports whether the predicate holds after checking at wake-up or timeout. Explicit-executor overloads route the operation through `exec`.

## Behavior <a name="behavior"></a>

The producer changes the predicate while holding the mutex, releases the lock, then notifies. The consumer uses the predicate overload:

<!-- snippet:coro.condition-variable.wait-and-notify -->
[`examples/coro/condition_variable.cpp`](../../../../examples/coro/condition_variable.cpp)
<!-- /snippet -->

## Errors and lifetime <a name="errors"></a>

The wait operation temporarily releases the lock and reacquires it before returning. The caller must pass a lock associated with a live mutex and should own that lock before starting the wait. Destroying the condition variable while a wait is pending invalidates the wait operation. The API has no cancellation-token parameter.

## Related documentation <a name="related"></a>

- [Coroutine condition-variable example](condition-variable-example.md)
- [mutex and unique_lock](mutex-api.md)
- [shared_mutex and shared_lock](shared-mutex-api.md)
- [Coroutine Module](../modules/coroutine-index.md)
