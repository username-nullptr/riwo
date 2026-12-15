Use `shared_mutex` when readers may access the same state concurrently and writers need exclusive access. The accompanying `shared_lock` manages shared ownership, while `shared_unique_lock` is an alias for exclusive ownership.

- [Exclusive and shared acquisition]({{api:riwo.coro.shared-mutex.lock}})
- [Timed shared acquisition]({{api:riwo.coro.shared-mutex.try-lock-shared-for}})
- [Manage shared ownership with `shared_lock`]({{api:riwo.coro.shared-lock}})

## Header and CMake {#header-and-cmake}

Include `<riwo/coro/shared_mutex.h>` and link the Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations {#declarations}

### `shared_mutex` {#shared-mutex}

{{signature:riwo.coro.shared-mutex}}

An asynchronous reader-writer mutex. Exclusive ownership permits one writer. Shared ownership permits concurrent readers. The type cannot be copied or moved.

### Native handle and lifetime {#native-handle}

#### `native_handle_t` {#shared-mutex-native-handle-type}

{{signature:riwo.coro.shared-mutex.native-handle-type}}

Aliases the underlying coroutine `mutex` used by `native_handle()`.

#### Constructor {#shared-mutex-construct}

{{signature:riwo.coro.shared-mutex.construct}}

Creates a shared mutex with no readers or writer.

#### Destructor {#shared-mutex-destroy}

{{signature:riwo.coro.shared-mutex.destroy}}

The native handle type is `mutex`. Keep the shared mutex alive until all read and write owners and pending acquisition operations have completed.

### Exclusive access {#exclusive}

#### `lock(exec)` {#shared-mutex-lock}

{{signature:riwo.coro.shared-mutex.lock}}

Uses `exec` to await exclusive ownership. Release it with `unlock()` after the write operation.

#### `lock()` {#shared-mutex-lock-current}

{{signature:riwo.coro.shared-mutex.lock-current}}

Awaits exclusive ownership using the current coroutine executor.

#### `try_lock()` {#shared-mutex-try-lock}

{{signature:riwo.coro.shared-mutex.try-lock}}

Attempts exclusive ownership without suspending the caller. A reader or writer already holding the mutex prevents immediate acquisition.

#### `unlock()` {#shared-mutex-unlock}

{{signature:riwo.coro.shared-mutex.unlock}}

The `lock` overloads asynchronously wait for exclusive access. The explicit-executor overload routes the suspended operation through `exec`; the no-argument overload uses the current coroutine executor. `try_lock()` reports immediate acquisition, and `unlock()` releases exclusive ownership.

### Shared access {#shared}

#### `lock_shared(exec)` {#shared-mutex-lock-shared}

{{signature:riwo.coro.shared-mutex.lock-shared}}

Uses `exec` to await shared ownership. A reader may join existing readers, and must release its share with `unlock_shared()`.

#### `lock_shared()` {#shared-mutex-lock-shared-current}

{{signature:riwo.coro.shared-mutex.lock-shared-current}}

Awaits shared ownership using the current coroutine executor.

#### `try_lock_shared()` {#shared-mutex-try-lock-shared}

{{signature:riwo.coro.shared-mutex.try-lock-shared}}

Tries to acquire shared ownership immediately. Returns `false` if the reader gate or underlying mutex prevents an immediate acquisition.

#### `unlock_shared()` {#shared-mutex-unlock-shared}

{{signature:riwo.coro.shared-mutex.unlock-shared}}

Shared acquisition waits until it can join the current reader group or start one. Multiple shared owners may coexist. A writer cannot acquire the mutex until the active shared owners release it. `try_lock_shared()` never suspends.

### Timed exclusive access {#timed-exclusive}

#### `try_lock_for(exec, timeout)` {#shared-mutex-try-lock-for}

{{signature:riwo.coro.shared-mutex.try-lock-for}}

Uses `exec` to attempt exclusive acquisition for up to `timeout`. A `true` result grants ownership.

#### `try_lock_for(timeout)` {#shared-mutex-try-lock-for-current}

{{signature:riwo.coro.shared-mutex.try-lock-for-current}}

Attempts exclusive acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_until(exec, timeout)` {#shared-mutex-try-lock-until}

{{signature:riwo.coro.shared-mutex.try-lock-until}}

Uses `exec` to attempt exclusive acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_until(timeout)` {#shared-mutex-try-lock-until-current}

{{signature:riwo.coro.shared-mutex.try-lock-until-current}}

These overloads wait for exclusive ownership and return `false` if the duration or deadline expires. Explicit-executor overloads use the supplied executor. The other overloads use the current coroutine executor.

### Timed shared access {#timed-shared}

#### `try_lock_shared_for(exec, timeout)` {#shared-mutex-try-lock-shared-for}

{{signature:riwo.coro.shared-mutex.try-lock-shared-for}}

Uses `exec` to attempt shared acquisition for up to `timeout`. A `true` result grants ownership.

#### `try_lock_shared_for(timeout)` {#shared-mutex-try-lock-shared-for-current}

{{signature:riwo.coro.shared-mutex.try-lock-shared-for-current}}

Attempts shared acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_shared_until(exec, timeout)` {#shared-mutex-try-lock-shared-until}

{{signature:riwo.coro.shared-mutex.try-lock-shared-until}}

Uses `exec` to attempt shared acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_shared_until(timeout)` {#shared-mutex-try-lock-shared-until-current}

{{signature:riwo.coro.shared-mutex.try-lock-shared-until-current}}

These overloads wait to join or start a reader group. They return `false` on timeout and `true` after acquiring shared ownership. A time point is translated into a steady-clock deadline when the operation begins.

### State inspection {#state}

#### `is_locked()` {#shared-mutex-is-locked}

{{signature:riwo.coro.shared-mutex.is-locked}}

Checks the underlying lock state. It can be held by one writer or by a group of readers. The result grants no ownership.

#### `native_handle()` {#shared-mutex-native-handle}

{{signature:riwo.coro.shared-mutex.native-handle}}

`is_locked()` exposes the state of the underlying exclusive mutex. The implementation holds that mutex for the active reader group, so this value can be true while shared readers hold the lock. It is a snapshot, not a reader count.

### `shared_lock` {#shared-lock}

{{signature:riwo.coro.shared-lock}}

Move-only RAII guard for shared reader ownership. Construct it with a `shared_mutex` and then acquire the shared lock.

#### `mutex_t` {#shared-lock-mutex-type}

{{signature:riwo.coro.shared-lock.mutex-type}}

Names `shared_mutex`, the mutex type this guard borrows.

#### Constructor {#shared-lock-construct}

{{signature:riwo.coro.shared-lock.construct}}

Construction associates the lock object with a shared mutex but does not acquire it. The referenced mutex must outlive the lock object.

### Move and release {#shared-lock-lifetime}

#### Destructor {#shared-lock-destroy}

{{signature:riwo.coro.shared-lock.destroy}}

Releases the guard's shared ownership if held. Keep the associated mutex alive until destruction.

#### `shared_lock(other)` {#shared-lock-move-construct}

{{signature:riwo.coro.shared-lock.move-construct}}

Transfers the associated mutex and any shared ownership. The moved-from guard is unbound.

#### `operator=(other)` {#shared-lock-move-assign}

{{signature:riwo.coro.shared-lock.move-assign}}

The destructor releases shared ownership when held. Move operations transfer the pointer and ownership state. Move assignment releases any shared ownership already held by the destination before taking the source state.

### `shared_lock` operations {#shared-lock-operations}

#### `lock_shared(exec)` {#shared-lock-lock-shared}

{{signature:riwo.coro.shared-lock.lock-shared}}

Uses `exec` to await shared ownership for this guard. Its ownership flag is set after acquisition.

#### `lock_shared()` {#shared-lock-lock-shared-current}

{{signature:riwo.coro.shared-lock.lock-shared-current}}

Uses the current coroutine executor and records shared ownership in the guard after acquisition.

#### `try_lock_shared()` {#shared-lock-try-lock-shared}

{{signature:riwo.coro.shared-lock.try-lock-shared}}

Attempts shared ownership without waiting. An already owning guard returns `true`; an unbound guard returns `false`.

#### `unlock_shared()` {#shared-lock-unlock-shared}

{{signature:riwo.coro.shared-lock.unlock-shared}}

The asynchronous overloads acquire shared ownership. Calling `lock_shared()` when ownership is already held completes without reacquiring. On an empty or moved-from lock it also completes without acquiring anything, so check `is_locked()` when successful ownership matters. `try_lock_shared()` returns `false` for an empty lock and `true` if ownership is already held. `unlock_shared()` has no effect when the object does not own the lock.

### Timed `shared_lock` operations {#shared-lock-timed}

#### `try_lock_shared_for(exec, timeout)` {#shared-lock-try-lock-shared-for}

{{signature:riwo.coro.shared-lock.try-lock-shared-for}}

Uses `exec` to attempt shared acquisition for up to `timeout`. A `true` result grants ownership. An already owning guard succeeds immediately.

#### `try_lock_shared_for(timeout)` {#shared-lock-try-lock-shared-for-current}

{{signature:riwo.coro.shared-lock.try-lock-shared-for-current}}

Attempts shared acquisition for the relative duration using the current coroutine executor. Returns `false` if the wait times out.

#### `try_lock_shared_until(exec, timeout)` {#shared-lock-try-lock-shared-until}

{{signature:riwo.coro.shared-lock.try-lock-shared-until}}

Uses `exec` to attempt shared acquisition until the absolute deadline. An elapsed deadline still allows an immediate attempt.

#### `try_lock_shared_until(timeout)` {#shared-lock-try-lock-shared-until-current}

{{signature:riwo.coro.shared-lock.try-lock-shared-until-current}}

Timed acquisition returns `false` when the lock has no associated mutex or when its wait expires. If it already owns shared access, it returns `true` immediately.

### `shared_lock` state and aliases {#shared-lock-state}

#### `is_locked()` {#shared-lock-is-locked}

{{signature:riwo.coro.shared-lock.is-locked}}

Reports whether this guard currently owns one shared lock.

#### `mutex()` {#shared-lock-mutex}

{{signature:riwo.coro.shared-lock.mutex}}

Returns the non-owning pointer to the associated mutex, or `nullptr` after a move.

#### `shared_unique_lock` {#shared-unique-lock}

{{signature:riwo.coro.shared-unique-lock}}

`is_locked()` reports whether this lock object tracks shared ownership. `mutex()` returns the associated non-owning pointer, or null after a move. Use `shared_unique_lock` when a scope needs exclusive access through the RAII lock wrapper.

## Behavior {#behavior}

Choose an ownership mode for each access. Readers hold a `shared_lock` and writers hold a `shared_unique_lock`:

{{snippet:coro.shared-mutex.read-and-write}}

## Errors and lifetime {#errors}

The lock calls do not take cancellation tokens. Wait for all pending acquisitions to finish and release all owners before destroying the mutex. Timed calls report failure with `false`; ordinary `lock` calls complete with no value. Each owner must release only the access mode it acquired.

## Related documentation {#related}

- {{page:coro.example.shared-mutex}}
- {{page:api.coro.mutex}}
- {{page:api.coro.condition-variable}}
- {{page:module.coro}}
