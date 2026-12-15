`riwo::basic_atomic_shared_mutex<Policy>` allows multiple concurrent readers or a single writer. Use shared ownership for reads and exclusive ownership for updates.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/shared_mutex.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Reading and updating a value <a name="behavior"></a>

Use [`riwo::atomic_shared_lock`](concurrency-primitives-api.md#atomic-shared-lock) to copy a value under shared ownership and [`riwo::atomic_shared_unique_lock`](concurrency-primitives-api.md#atomic-shared-unique-lock) to replace it under exclusive ownership. Both guards release the mutex on scope exit.

```cpp
#include <riwo/core/shared_mutex.h>

riwo::atomic_shared_mutex mutex;
int value = 0;

int read_value()
{
	riwo::atomic_shared_lock guard(mutex);
	return value;
}

void write_value(int replacement)
{
	riwo::atomic_shared_unique_lock guard(mutex);
	value = replacement;
}
```

Several threads can call `read_value()` concurrently. Once a writer is active or waiting, new readers must wait. The writer can update `value` after the existing readers release their locks.

The default `balanced` policy uses atomic waits. The `low_latency` policy spins. For the latter, use [`riwo::spin_shared_mutex`](concurrency-primitives-api.md#spin-shared-mutex) with [`riwo::spin_shared_lock`](concurrency-primitives-api.md#spin-shared-lock) and [`riwo::spin_shared_unique_lock`](concurrency-primitives-api.md#spin-shared-unique-lock).

## Declaration and public members <a name="declarations"></a>

### `basic_atomic_shared_mutex` <a name="basic-atomic-shared-mutex"></a>

<!-- signature:riwo.core.basic-atomic-shared-mutex -->

An atomic mutex with separate shared and exclusive ownership.

### `basic_atomic_shared_mutex()` <a name="atomic-shared-mutex-constructor"></a>

<!-- signature:riwo.core.atomic-shared-mutex-constructor -->

Constructs a mutex with neither shared nor exclusive owners.

### `~basic_atomic_shared_mutex()` <a name="atomic-shared-mutex-destructor"></a>

<!-- signature:riwo.core.atomic-shared-mutex-destructor -->

Destroy only after every reader, writer and waiter has finished. Keep the mutex alive while any guard can access it.

### `lock` <a name="shared-mutex-lock"></a>

<!-- signature:riwo.core.shared-mutex-lock -->

Acquires exclusive ownership.

### `try_lock` <a name="shared-mutex-try-lock"></a>

<!-- signature:riwo.core.shared-mutex-try-lock -->

Attempts to acquire exclusive ownership without waiting.

### `unlock()` <a name="shared-mutex-unlock"></a>

<!-- signature:riwo.core.shared-mutex-unlock -->

Releases exclusive ownership. The calling thread must hold the mutex exclusively. The balanced policy wakes a waiting writer or admits waiting readers if no writer is queued.

### `lock_shared` <a name="shared-mutex-lock-shared"></a>

<!-- signature:riwo.core.shared-mutex-lock-shared -->

Acquires shared ownership.

### `try_lock_shared` <a name="shared-mutex-try-lock-shared"></a>

<!-- signature:riwo.core.shared-mutex-try-lock-shared -->

Attempts to acquire shared ownership without waiting.

### `unlock_shared` <a name="shared-mutex-unlock-shared"></a>

<!-- signature:riwo.core.shared-mutex-unlock-shared -->

Releases shared ownership.

## Errors and boundary cases <a name="errors"></a>

`try_lock()` and `try_lock_shared()` return `false` if acquisition would require waiting. Pair successful exclusive acquisition with `unlock()` and shared acquisition with `unlock_shared()`.

Calling `lock()` while holding a shared lock can make the thread wait for itself. Release shared ownership first, acquire exclusive ownership, then recheck the data because another writer could have changed it in between.

## See also <a name="related"></a>

- [`riwo::atomic_mutex_policy`](concurrency-primitives-api.md#atomic-mutex-policy)
- [`riwo::atomic_shared_mutex`](concurrency-primitives-api.md#atomic-shared-mutex-alias)
- [`riwo::spin_shared_mutex`](concurrency-primitives-api.md#spin-shared-mutex)
- [`riwo::basic_atomic_shared_lock`](concurrency-primitives-api.md#basic-atomic-shared-lock)
- [`riwo::basic_atomic_shared_unique_lock`](concurrency-primitives-api.md#basic-atomic-shared-unique-lock)
- [`riwo::basic_atomic_mutex`](basic-atomic-mutex.md#basic-atomic-mutex)
- [Lock-free queues and mutexes](concurrency-primitives-api.md)
