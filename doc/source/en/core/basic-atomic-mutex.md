`riwo::basic_atomic_mutex<Policy>` gives one thread at a time exclusive access to shared state. The template parameter selects how a thread waits for another owner to release the mutex.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/atomic_mutex.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Protecting shared state {#behavior}

Use {{api:riwo.core.atomic-mutex-alias}} with {{api:riwo.core.atomic-unique-lock}} for the default `balanced` policy. The guard locks the mutex on construction and releases it when `next_id()` returns.

```cpp
#include <riwo/core/atomic_mutex.h>
#include <cstdint>

riwo::atomic_mutex mutex;
std::uint32_t count = 0;

std::uint32_t next_id()
{
	riwo::atomic_unique_lock guard(mutex);
	return ++count;
}
```

Every thread accessing `count` must use the same mutex. Keep the guard in scope for the entire read, update and copy of the result.

Under contention, `balanced` waits on the atomic state and `unlock()` wakes one waiter. The `low_latency` policy, also named `spin`, checks the state in a loop. To use it, pair {{api:riwo.core.spin-mutex-alias}} with {{api:riwo.core.spin-unique-lock}}.

## Declaration and public members {#declarations}

### `basic_atomic_mutex` {#basic-atomic-mutex}

{{signature:riwo.core.basic-atomic-mutex}}

A mutex implementation whose lock state is atomic.

### `native_handle_t` {#atomic-mutex-native-handle-type}

{{signature:riwo.core.atomic-mutex-native-handle-type}}

Aliases `std::atomic_uint32_t`, the type of the native lock state.

### `basic_atomic_mutex()` {#atomic-mutex-constructor}

{{signature:riwo.core.atomic-mutex-constructor}}

Constructs an unlocked mutex with the selected contention policy.

### `~basic_atomic_mutex()` {#atomic-mutex-destructor}

{{signature:riwo.core.atomic-mutex-destructor}}

Destroy only after all owners and waiters have finished using the mutex. Destruction does not release a held lock or wake waiters.

### `lock` {#atomic-mutex-lock}

{{signature:riwo.core.atomic-mutex-lock}}

Blocks or spins until exclusive ownership is acquired.

### `try_lock` {#atomic-mutex-try-lock}

{{signature:riwo.core.atomic-mutex-try-lock}}

Attempts to acquire exclusive ownership without waiting.

### `unlock` {#atomic-mutex-unlock}

{{signature:riwo.core.atomic-mutex-unlock}}

Releases exclusive ownership.

### `native_handle()` {#atomic-mutex-native-handle}

{{signature:riwo.core.atomic-mutex-native-handle}}

Borrows the underlying atomic state for the lifetime of the mutex. Direct writes or notifications are outside the locking contract. Use the lock operations to change ownership.

## Errors and boundary cases {#errors}

`try_lock()` returns `false` when it cannot acquire ownership immediately. Only call `unlock()` after successfully acquiring the lock. Calling `lock()` again while holding this mutex can block the calling thread indefinitely.

Keep the mutex alive until all guards, owners and waiting threads have finished using it.

## See also {#related}

- {{api:riwo.core.atomic-mutex-policy}}
- {{api:riwo.core.atomic-mutex-alias}}
- {{api:riwo.core.spin-mutex-alias}}
- {{api:riwo.core.basic-atomic-unique-lock}}
- {{api:riwo.core.basic-atomic-shared-mutex}}
- {{page:api.core.concurrency-primitives}}
