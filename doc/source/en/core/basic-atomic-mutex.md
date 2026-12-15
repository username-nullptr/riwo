`riwo::basic_atomic_mutex<Policy>` gives one thread at a time exclusive access to shared state. The template parameter selects how a thread waits for another owner to release the mutex.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/atomic_mutex.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Protecting shared state <a name="behavior"></a>

Use [`riwo::atomic_mutex`](concurrency-primitives-api.md#atomic-mutex-alias) with [`riwo::atomic_unique_lock`](concurrency-primitives-api.md#atomic-unique-lock) for the default `balanced` policy. The guard locks the mutex on construction and releases it when `next_id()` returns.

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

Under contention, `balanced` waits on the atomic state and `unlock()` wakes one waiter. The `low_latency` policy, also named `spin`, checks the state in a loop. To use it, pair [`riwo::spin_mutex`](concurrency-primitives-api.md#spin-mutex-alias) with [`riwo::spin_unique_lock`](concurrency-primitives-api.md#spin-unique-lock).

## Declaration and public members <a name="declarations"></a>

### `basic_atomic_mutex` <a name="basic-atomic-mutex"></a>

<!-- signature:riwo.core.basic-atomic-mutex -->

A mutex implementation whose lock state is atomic.

### `native_handle_t` <a name="atomic-mutex-native-handle-type"></a>

<!-- signature:riwo.core.atomic-mutex-native-handle-type -->

Aliases `std::atomic_uint32_t`, the type of the native lock state.

### `basic_atomic_mutex()` <a name="atomic-mutex-constructor"></a>

<!-- signature:riwo.core.atomic-mutex-constructor -->

Constructs an unlocked mutex with the selected contention policy.

### `~basic_atomic_mutex()` <a name="atomic-mutex-destructor"></a>

<!-- signature:riwo.core.atomic-mutex-destructor -->

Destroy only after all owners and waiters have finished using the mutex. Destruction does not release a held lock or wake waiters.

### `lock` <a name="atomic-mutex-lock"></a>

<!-- signature:riwo.core.atomic-mutex-lock -->

Blocks or spins until exclusive ownership is acquired.

### `try_lock` <a name="atomic-mutex-try-lock"></a>

<!-- signature:riwo.core.atomic-mutex-try-lock -->

Attempts to acquire exclusive ownership without waiting.

### `unlock` <a name="atomic-mutex-unlock"></a>

<!-- signature:riwo.core.atomic-mutex-unlock -->

Releases exclusive ownership.

### `native_handle()` <a name="atomic-mutex-native-handle"></a>

<!-- signature:riwo.core.atomic-mutex-native-handle -->

Borrows the underlying atomic state for the lifetime of the mutex. Direct writes or notifications are outside the locking contract. Use the lock operations to change ownership.

## Errors and boundary cases <a name="errors"></a>

`try_lock()` returns `false` when it cannot acquire ownership immediately. Only call `unlock()` after successfully acquiring the lock. Calling `lock()` again while holding this mutex can block the calling thread indefinitely.

Keep the mutex alive until all guards, owners and waiting threads have finished using it.

## See also <a name="related"></a>

- [`riwo::atomic_mutex_policy`](concurrency-primitives-api.md#atomic-mutex-policy)
- [`riwo::atomic_mutex`](concurrency-primitives-api.md#atomic-mutex-alias)
- [`riwo::spin_mutex`](concurrency-primitives-api.md#spin-mutex-alias)
- [`riwo::basic_atomic_unique_lock`](concurrency-primitives-api.md#basic-atomic-unique-lock)
- [`riwo::basic_atomic_shared_mutex`](basic-atomic-shared-mutex.md#basic-atomic-shared-mutex)
- [Lock-free queues and mutexes](concurrency-primitives-api.md)
