Use `mutex` when a coroutine must serialize access to shared state. Pair it with `unique_lock` so ownership follows a clear scope and is released on every normal exit path.

- [Lock and unlock](mutex-api.md#mutex-lock)
- [Timed acquisition](mutex-api.md#mutex-try-lock-for)
- [Manage ownership with `unique_lock`](mutex-api.md#unique-lock)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/coro/mutex.h>` and link the Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations <a name="declarations"></a>

### `mutex` <a name="mutex"></a>

<!-- signature:riwo.coro.mutex -->

An asynchronous mutual-exclusion primitive. A contending coroutine suspends while it waits, allowing its executor to run other work. A `mutex` cannot be copied or moved.

### `native_handle_t` <a name="native-handle-type"></a>

#### `native_handle_t` <a name="mutex-native-handle-type"></a>

<!-- signature:riwo.coro.mutex.native-handle-type -->

The exposed native state is an atomic flag. `native_handle()` returns a mutable reference to this state. Directly changing it bypasses the mutex wait queue and can break the lock protocol.

### Construction and destruction <a name="lifetime"></a>

#### Constructor <a name="mutex-construct"></a>

<!-- signature:riwo.coro.mutex.construct -->

Creates an unlocked coroutine mutex.

#### Destructor <a name="mutex-destroy"></a>

<!-- signature:riwo.coro.mutex.destroy -->

Keep the mutex alive until every owner and pending lock operation has finished. Destroying a mutex with active users invalidates their operation state.

### `lock` <a name="lock"></a>

#### `lock(exec)` <a name="mutex-lock"></a>

<!-- signature:riwo.coro.mutex.lock -->

Acquires exclusive ownership. If the mutex is busy, suspends the caller and uses `exec` for the wait.

#### `lock()` <a name="mutex-lock-current"></a>

<!-- signature:riwo.coro.mutex.lock-current -->

Both overloads asynchronously acquire exclusive ownership and complete with no value. The explicit-executor overload schedules the suspended operation on `exec`. The no-argument overload uses the current coroutine executor.

### `try_lock` and `unlock` <a name="try-lock"></a>

#### `try_lock()` <a name="mutex-try-lock"></a>

<!-- signature:riwo.coro.mutex.try-lock -->

Attempts to acquire exclusive ownership immediately. Returns `false` if the mutex is busy, without queuing a waiter.

#### `unlock()` <a name="mutex-unlock"></a>

<!-- signature:riwo.coro.mutex.unlock -->

`try_lock()` does not suspend. It returns `true` only when it acquires the mutex immediately. Call `unlock()` only for an acquired lock.

### Timed acquisition <a name="timed"></a>

#### `try_lock_for(exec, timeout)` <a name="mutex-try-lock-for"></a>

<!-- signature:riwo.coro.mutex.try-lock-for -->

Uses `exec` to attempt exclusive acquisition for up to `timeout`. A `true` result grants ownership.

#### `try_lock_for(timeout)` <a name="mutex-try-lock-for-current"></a>

<!-- signature:riwo.coro.mutex.try-lock-for-current -->

Attempts exclusive acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_until(exec, timeout)` <a name="mutex-try-lock-until"></a>

<!-- signature:riwo.coro.mutex.try-lock-until -->

Uses `exec` to attempt exclusive acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_until(timeout)` <a name="mutex-try-lock-until-current"></a>

<!-- signature:riwo.coro.mutex.try-lock-until-current -->

The overloads with `exec` resume through that executor. The other overloads use the current coroutine executor. They return `true` after acquisition and `false` when the duration or deadline expires first. A time point is converted to a steady-clock deadline when the operation starts.

### State access <a name="state"></a>

#### `is_locked()` <a name="mutex-is-locked"></a>

<!-- signature:riwo.coro.mutex.is-locked -->

Reads whether the mutex is held. The result is a snapshot and grants no ownership.

#### `native_handle()` <a name="mutex-native-handle"></a>

<!-- signature:riwo.coro.mutex.native-handle -->

`is_locked()` reports a momentary snapshot. The state can change as soon as the call returns.

### `unique_lock` <a name="unique-lock"></a>

<!-- signature:riwo.coro.unique-lock -->

Move-only guard for exclusive ownership of a coroutine mutex. It releases an owned mutex when destroyed.

#### `mutex_t` <a name="unique-lock-mutex-type"></a>

<!-- signature:riwo.coro.unique-lock.mutex-type -->

Names the underlying `Mutex` type accepted by the guard.

#### Constructor <a name="unique-lock-construct"></a>

<!-- signature:riwo.coro.unique-lock.construct -->

`unique_lock<Mutex>` stores a pointer to the referenced mutex and tracks whether it owns the lock. Construction records the mutex but does not acquire it. The referenced mutex must outlive the lock object.

### Move and release <a name="unique-lock-lifetime"></a>

#### Destructor <a name="unique-lock-destroy"></a>

<!-- signature:riwo.coro.unique-lock.destroy -->

Unlocks the associated mutex if the guard still owns it. The mutex must outlive the guard.

#### `unique_lock(other)` <a name="unique-lock-move-construct"></a>

<!-- signature:riwo.coro.unique-lock.move-construct -->

Transfers the mutex pointer and any exclusive ownership. The moved-from guard is unbound.

#### `operator=(other)` <a name="unique-lock-move-assign"></a>

<!-- signature:riwo.coro.unique-lock.move-assign -->

The destructor unlocks only when this object owns the lock. Move construction and assignment transfer the mutex pointer and ownership flag, leaving the source empty. Move assignment first releases any lock already owned by the destination.

### `unique_lock::lock`, `try_lock`, and `unlock` <a name="unique-lock-operations"></a>

#### `lock(exec)` <a name="unique-lock-lock"></a>

<!-- signature:riwo.coro.unique-lock.lock -->

Acquires exclusive ownership through `exec` for a bound guard. An already owning guard completes immediately.

#### `lock()` <a name="unique-lock-lock-current"></a>

<!-- signature:riwo.coro.unique-lock.lock-current -->

Uses the current coroutine executor to acquire exclusive ownership and records it in the guard.

#### `try_lock()` <a name="unique-lock-try-lock"></a>

<!-- signature:riwo.coro.unique-lock.try-lock -->

Attempts immediate acquisition and records success in the guard. Returns `true` if the guard already owns the mutex, or `false` if it is unbound.

#### `unlock()` <a name="unique-lock-unlock"></a>

<!-- signature:riwo.coro.unique-lock.unlock -->

The asynchronous overloads acquire through the associated mutex. Calling `lock()` while this object already owns the lock completes without acquiring a second time. On an empty or moved-from lock, `lock()` also completes without acquiring anything, so check `is_locked()` when successful ownership matters. `try_lock()` returns `false` for an empty lock and `true` if ownership is already held. `unlock()` is a no-op when the object is empty or does not own the mutex.

### Timed `unique_lock` acquisition <a name="unique-lock-timed"></a>

#### `try_lock_for(exec, timeout)` <a name="unique-lock-try-lock-for"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-for -->

Uses `exec` to attempt exclusive acquisition for up to `timeout`. A `true` result grants ownership. An already owning guard succeeds immediately.

#### `try_lock_for(timeout)` <a name="unique-lock-try-lock-for-current"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-for-current -->

Attempts exclusive acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_until(exec, timeout)` <a name="unique-lock-try-lock-until"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-until -->

Uses `exec` to attempt exclusive acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_until(timeout)` <a name="unique-lock-try-lock-until-current"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-until-current -->

Timed acquisition returns `false` if the lock has no associated mutex or if its wait expires. It returns `true` immediately when ownership is already held. Otherwise the result matches the underlying mutex operation.

### `unique_lock` state <a name="unique-lock-state"></a>

#### `is_locked()` <a name="unique-lock-is-locked"></a>

<!-- signature:riwo.coro.unique-lock.is-locked -->

Reports the guard's own exclusive ownership. It does not query whether another guard holds the mutex.

#### `mutex()` <a name="unique-lock-mutex"></a>

<!-- signature:riwo.coro.unique-lock.mutex -->

`is_locked()` reports ownership tracked by this lock object. `mutex()` returns the non-owning pointer supplied at construction, or null after the object has been moved from.

## Behavior <a name="behavior"></a>

The normal pattern is to construct a lock, await its acquisition, access the protected state, then let the lock leave scope:

<!-- snippet:coro.mutex.serialize-workers -->
[`examples/coro/mutex.cpp`](../../../../examples/coro/mutex.cpp)
<!-- /snippet -->

## Errors and lifetime <a name="errors"></a>

The mutex operations do not take a cancellation token. A suspended lock request must be allowed to finish before the mutex is destroyed. Timed operations signal timeout with `false`; lock acquisition itself completes with no value. Calling `unlock()` without ownership violates the synchronization protocol.

## Related documentation <a name="related"></a>

- [Coroutine mutex example](mutex-example.md)
- [shared_mutex and shared_lock](shared-mutex-api.md)
- [condition_variable and its members](condition-variable-api.md)
- [Coroutine Module](../modules/coroutine-index.md)
