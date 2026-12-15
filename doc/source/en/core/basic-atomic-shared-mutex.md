`riwo::basic_atomic_shared_mutex<Policy>` allows multiple concurrent readers or a single writer. Use shared ownership for reads and exclusive ownership for updates.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/shared_mutex.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Reading and updating a value {#behavior}

Use {{api:riwo.core.atomic-shared-lock}} to copy a value under shared ownership and {{api:riwo.core.atomic-shared-unique-lock}} to replace it under exclusive ownership. Both guards release the mutex on scope exit.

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

The default `balanced` policy uses atomic waits. The `low_latency` policy spins. For the latter, use {{api:riwo.core.spin-shared-mutex}} with {{api:riwo.core.spin-shared-lock}} and {{api:riwo.core.spin-shared-unique-lock}}.

## Declaration and public members {#declarations}

### `basic_atomic_shared_mutex` {#basic-atomic-shared-mutex}

{{signature:riwo.core.basic-atomic-shared-mutex}}

An atomic mutex with separate shared and exclusive ownership.

### `basic_atomic_shared_mutex()` {#atomic-shared-mutex-constructor}

{{signature:riwo.core.atomic-shared-mutex-constructor}}

Constructs a mutex with neither shared nor exclusive owners.

### `~basic_atomic_shared_mutex()` {#atomic-shared-mutex-destructor}

{{signature:riwo.core.atomic-shared-mutex-destructor}}

Destroy only after every reader, writer and waiter has finished. Keep the mutex alive while any guard can access it.

### `lock` {#shared-mutex-lock}

{{signature:riwo.core.shared-mutex-lock}}

Acquires exclusive ownership.

### `try_lock` {#shared-mutex-try-lock}

{{signature:riwo.core.shared-mutex-try-lock}}

Attempts to acquire exclusive ownership without waiting.

### `unlock()` {#shared-mutex-unlock}

{{signature:riwo.core.shared-mutex-unlock}}

Releases exclusive ownership. The calling thread must hold the mutex exclusively. The balanced policy wakes a waiting writer or admits waiting readers if no writer is queued.

### `lock_shared` {#shared-mutex-lock-shared}

{{signature:riwo.core.shared-mutex-lock-shared}}

Acquires shared ownership.

### `try_lock_shared` {#shared-mutex-try-lock-shared}

{{signature:riwo.core.shared-mutex-try-lock-shared}}

Attempts to acquire shared ownership without waiting.

### `unlock_shared` {#shared-mutex-unlock-shared}

{{signature:riwo.core.shared-mutex-unlock-shared}}

Releases shared ownership.

## Errors and boundary cases {#errors}

`try_lock()` and `try_lock_shared()` return `false` if acquisition would require waiting. Pair successful exclusive acquisition with `unlock()` and shared acquisition with `unlock_shared()`.

Calling `lock()` while holding a shared lock can make the thread wait for itself. Release shared ownership first, acquire exclusive ownership, then recheck the data because another writer could have changed it in between.

## See also {#related}

- {{api:riwo.core.atomic-mutex-policy}}
- {{api:riwo.core.atomic-shared-mutex-alias}}
- {{api:riwo.core.spin-shared-mutex}}
- {{api:riwo.core.basic-atomic-shared-lock}}
- {{api:riwo.core.basic-atomic-shared-unique-lock}}
- {{api:riwo.core.basic-atomic-mutex}}
- {{page:api.core.concurrency-primitives}}
