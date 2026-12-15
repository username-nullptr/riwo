Use `shared_mutex` when readers may access the same state concurrently and writers need exclusive access. The accompanying `shared_lock` manages shared ownership, while `shared_unique_lock` is an alias for exclusive ownership.

- [Exclusive and shared acquisition](shared-mutex-api.md#shared-mutex-lock)
- [Timed shared acquisition](shared-mutex-api.md#shared-mutex-try-lock-shared-for)
- [Manage shared ownership with `shared_lock`](shared-mutex-api.md#shared-lock)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/coro/shared_mutex.h>` and link the Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations <a name="declarations"></a>

### `shared_mutex` <a name="shared-mutex"></a>

<!-- signature:riwo.coro.shared-mutex -->

An asynchronous reader-writer mutex. Exclusive ownership permits one writer. Shared ownership permits concurrent readers. The type cannot be copied or moved.

### Native handle and lifetime <a name="native-handle"></a>

#### `native_handle_t` <a name="shared-mutex-native-handle-type"></a>

<!-- signature:riwo.coro.shared-mutex.native-handle-type -->

Aliases the underlying coroutine `mutex` used by `native_handle()`.

#### Constructor <a name="shared-mutex-construct"></a>

<!-- signature:riwo.coro.shared-mutex.construct -->

Creates a shared mutex with no readers or writer.

#### Destructor <a name="shared-mutex-destroy"></a>

<!-- signature:riwo.coro.shared-mutex.destroy -->

The native handle type is `mutex`. Keep the shared mutex alive until all read and write owners and pending acquisition operations have completed.

### Exclusive access <a name="exclusive"></a>

#### `lock(exec)` <a name="shared-mutex-lock"></a>

<!-- signature:riwo.coro.shared-mutex.lock -->

Uses `exec` to await exclusive ownership. Release it with `unlock()` after the write operation.

#### `lock()` <a name="shared-mutex-lock-current"></a>

<!-- signature:riwo.coro.shared-mutex.lock-current -->

Awaits exclusive ownership using the current coroutine executor.

#### `try_lock()` <a name="shared-mutex-try-lock"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock -->

Attempts exclusive ownership without suspending the caller. A reader or writer already holding the mutex prevents immediate acquisition.

#### `unlock()` <a name="shared-mutex-unlock"></a>

<!-- signature:riwo.coro.shared-mutex.unlock -->

The `lock` overloads asynchronously wait for exclusive access. The explicit-executor overload routes the suspended operation through `exec`; the no-argument overload uses the current coroutine executor. `try_lock()` reports immediate acquisition, and `unlock()` releases exclusive ownership.

### Shared access <a name="shared"></a>

#### `lock_shared(exec)` <a name="shared-mutex-lock-shared"></a>

<!-- signature:riwo.coro.shared-mutex.lock-shared -->

Uses `exec` to await shared ownership. A reader may join existing readers, and must release its share with `unlock_shared()`.

#### `lock_shared()` <a name="shared-mutex-lock-shared-current"></a>

<!-- signature:riwo.coro.shared-mutex.lock-shared-current -->

Awaits shared ownership using the current coroutine executor.

#### `try_lock_shared()` <a name="shared-mutex-try-lock-shared"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-shared -->

Tries to acquire shared ownership immediately. Returns `false` if the reader gate or underlying mutex prevents an immediate acquisition.

#### `unlock_shared()` <a name="shared-mutex-unlock-shared"></a>

<!-- signature:riwo.coro.shared-mutex.unlock-shared -->

Shared acquisition waits until it can join the current reader group or start one. Multiple shared owners may coexist. A writer cannot acquire the mutex until the active shared owners release it. `try_lock_shared()` never suspends.

### Timed exclusive access <a name="timed-exclusive"></a>

#### `try_lock_for(exec, timeout)` <a name="shared-mutex-try-lock-for"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-for -->

Uses `exec` to attempt exclusive acquisition for up to `timeout`. A `true` result grants ownership.

#### `try_lock_for(timeout)` <a name="shared-mutex-try-lock-for-current"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-for-current -->

Attempts exclusive acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_until(exec, timeout)` <a name="shared-mutex-try-lock-until"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-until -->

Uses `exec` to attempt exclusive acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_until(timeout)` <a name="shared-mutex-try-lock-until-current"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-until-current -->

These overloads wait for exclusive ownership and return `false` if the duration or deadline expires. Explicit-executor overloads use the supplied executor. The other overloads use the current coroutine executor.

### Timed shared access <a name="timed-shared"></a>

#### `try_lock_shared_for(exec, timeout)` <a name="shared-mutex-try-lock-shared-for"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-shared-for -->

Uses `exec` to attempt shared acquisition for up to `timeout`. A `true` result grants ownership.

#### `try_lock_shared_for(timeout)` <a name="shared-mutex-try-lock-shared-for-current"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-shared-for-current -->

Attempts shared acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_shared_until(exec, timeout)` <a name="shared-mutex-try-lock-shared-until"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-shared-until -->

Uses `exec` to attempt shared acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_shared_until(timeout)` <a name="shared-mutex-try-lock-shared-until-current"></a>

<!-- signature:riwo.coro.shared-mutex.try-lock-shared-until-current -->

These overloads wait to join or start a reader group. They return `false` on timeout and `true` after acquiring shared ownership. A time point is translated into a steady-clock deadline when the operation begins.

### State inspection <a name="state"></a>

#### `is_locked()` <a name="shared-mutex-is-locked"></a>

<!-- signature:riwo.coro.shared-mutex.is-locked -->

Checks the underlying lock state. It can be held by one writer or by a group of readers. The result grants no ownership.

#### `native_handle()` <a name="shared-mutex-native-handle"></a>

<!-- signature:riwo.coro.shared-mutex.native-handle -->

`is_locked()` exposes the state of the underlying exclusive mutex. The implementation holds that mutex for the active reader group, so this value can be true while shared readers hold the lock. It is a snapshot, not a reader count.

### `shared_lock` <a name="shared-lock"></a>

<!-- signature:riwo.coro.shared-lock -->

Move-only RAII guard for shared reader ownership. Construct it with a `shared_mutex` and then acquire the shared lock.

#### `mutex_t` <a name="shared-lock-mutex-type"></a>

<!-- signature:riwo.coro.shared-lock.mutex-type -->

Names `shared_mutex`, the mutex type this guard borrows.

#### Constructor <a name="shared-lock-construct"></a>

<!-- signature:riwo.coro.shared-lock.construct -->

Construction associates the lock object with a shared mutex but does not acquire it. The referenced mutex must outlive the lock object.

### Move and release <a name="shared-lock-lifetime"></a>

#### Destructor <a name="shared-lock-destroy"></a>

<!-- signature:riwo.coro.shared-lock.destroy -->

Releases the guard's shared ownership if held. Keep the associated mutex alive until destruction.

#### `shared_lock(other)` <a name="shared-lock-move-construct"></a>

<!-- signature:riwo.coro.shared-lock.move-construct -->

Transfers the associated mutex and any shared ownership. The moved-from guard is unbound.

#### `operator=(other)` <a name="shared-lock-move-assign"></a>

<!-- signature:riwo.coro.shared-lock.move-assign -->

The destructor releases shared ownership when held. Move operations transfer the pointer and ownership state. Move assignment releases any shared ownership already held by the destination before taking the source state.

### `shared_lock` operations <a name="shared-lock-operations"></a>

#### `lock_shared(exec)` <a name="shared-lock-lock-shared"></a>

<!-- signature:riwo.coro.shared-lock.lock-shared -->

Uses `exec` to await shared ownership for this guard. Its ownership flag is set after acquisition.

#### `lock_shared()` <a name="shared-lock-lock-shared-current"></a>

<!-- signature:riwo.coro.shared-lock.lock-shared-current -->

Uses the current coroutine executor and records shared ownership in the guard after acquisition.

#### `try_lock_shared()` <a name="shared-lock-try-lock-shared"></a>

<!-- signature:riwo.coro.shared-lock.try-lock-shared -->

Attempts shared ownership without waiting. An already owning guard returns `true`; an unbound guard returns `false`.

#### `unlock_shared()` <a name="shared-lock-unlock-shared"></a>

<!-- signature:riwo.coro.shared-lock.unlock-shared -->

The asynchronous overloads acquire shared ownership. Calling `lock_shared()` when ownership is already held completes without reacquiring. On an empty or moved-from lock it also completes without acquiring anything, so check `is_locked()` when successful ownership matters. `try_lock_shared()` returns `false` for an empty lock and `true` if ownership is already held. `unlock_shared()` has no effect when the object does not own the lock.

### Timed `shared_lock` operations <a name="shared-lock-timed"></a>

#### `try_lock_shared_for(exec, timeout)` <a name="shared-lock-try-lock-shared-for"></a>

<!-- signature:riwo.coro.shared-lock.try-lock-shared-for -->

Uses `exec` to attempt shared acquisition for up to `timeout`. A `true` result grants ownership. An already owning guard succeeds immediately.

#### `try_lock_shared_for(timeout)` <a name="shared-lock-try-lock-shared-for-current"></a>

<!-- signature:riwo.coro.shared-lock.try-lock-shared-for-current -->

Attempts shared acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_shared_until(exec, timeout)` <a name="shared-lock-try-lock-shared-until"></a>

<!-- signature:riwo.coro.shared-lock.try-lock-shared-until -->

Uses `exec` to attempt shared acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_shared_until(timeout)` <a name="shared-lock-try-lock-shared-until-current"></a>

<!-- signature:riwo.coro.shared-lock.try-lock-shared-until-current -->

Timed acquisition returns `false` when the lock has no associated mutex or when its wait expires. If it already owns shared access, it returns `true` immediately.

### `shared_lock` state and aliases <a name="shared-lock-state"></a>

#### `is_locked()` <a name="shared-lock-is-locked"></a>

<!-- signature:riwo.coro.shared-lock.is-locked -->

Reports whether this guard currently owns one shared lock.

#### `mutex()` <a name="shared-lock-mutex"></a>

<!-- signature:riwo.coro.shared-lock.mutex -->

Returns the non-owning pointer to the associated mutex, or `nullptr` after a move.

#### `shared_unique_lock` <a name="shared-unique-lock"></a>

<!-- signature:riwo.coro.shared-unique-lock -->

`is_locked()` reports whether this lock object tracks shared ownership. `mutex()` returns the associated non-owning pointer, or null after a move. Use `shared_unique_lock` when a scope needs exclusive access through the RAII lock wrapper.

## Behavior <a name="behavior"></a>

Choose an ownership mode for each access. Readers hold a `shared_lock` and writers hold a `shared_unique_lock`:

<!-- snippet:coro.shared-mutex.read-and-write -->
[`examples/coro/shared_mutex.cpp`](../../../../examples/coro/shared_mutex.cpp)
<!-- /snippet -->

## Errors and lifetime <a name="errors"></a>

The lock calls do not take cancellation tokens. Wait for all pending acquisitions to finish and release all owners before destroying the mutex. Timed calls report failure with `false`; ordinary `lock` calls complete with no value. Each owner must release only the access mode it acquired.

## Related documentation <a name="related"></a>

- [Coroutine shared-mutex example](shared-mutex-example.md)
- [mutex and unique_lock](mutex-api.md)
- [condition_variable and its members](condition-variable-api.md)
- [Coroutine Module](../modules/coroutine-index.md)
