Use a queue to transfer independent values between threads. Use a mutex to protect a shared object across several operations.

- {{api:riwo.core.lock-free-queue-type}} supports linked and circular FIFO queues. Its base {{api:riwo.core.lock-free-queue-base}} provides operations that can discard older values.
- {{api:riwo.core.basic-atomic-mutex}} gives exclusive access to one thread.
- {{api:riwo.core.basic-atomic-shared-mutex}} lets readers share the mutex and gives writers exclusive access.

## Headers and CMake {#header-and-cmake}

Use `<riwo/core/lock_free_queue.h>` for queues, `<riwo/core/atomic_mutex.h>` for exclusive mutexes and `<riwo/core/shared_mutex.h>` for shared mutexes.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Choosing a synchronization primitive {#behavior}

### Queue capacity {#queue-capacity}

Use a positive template capacity for a fixed limit or zero for a runtime limit. The default circular queue starts with a limit of 64. A linked queue with no explicit limit can grow until allocation fails.

### Concurrent access {#concurrent-operations}

Act on the result of each insertion or removal. Checking `empty()` and then calling `dequeue()` leaves time for another consumer to take the value. The {{page:core.example.lock-free-queue}} shows how to retry a failed operation.

{{snippet:core.lock-free-queue.producer-consumer}}

### Select a lock policy and guard {#mutex-policy-and-guards}

`balanced` uses atomic waits when locking is contended. `low_latency` spins, and `spin` is its alias. These policies apply to both atomic mutex types. A waiting or active writer on `basic_atomic_shared_mutex` prevents new readers from acquiring the mutex. Existing readers release their shared ownership before the writer proceeds. Use `lock()` for exclusive access and `lock_shared()` for shared access.

Prefer a guard when an exception or early return can leave a critical section. The `*_unique_lock` aliases manage exclusive ownership, and the `*_shared_lock` aliases manage shared ownership of a compatible shared mutex. Pair direct acquisition with the corresponding unlock operation on the owning thread. Keep the mutex alive until all guards, owners and waiters have finished using it.

## Policies and aliases {#declarations}

### `queue_type` {#queue-type-enum}

{{signature:riwo.core.queue-type-enum}}

Selects the linked or circular queue implementation.

### `linked_lock_free_queue` {#linked-queue-alias}

{{signature:riwo.core.linked-queue-alias}}

Selects linked storage with either fixed or runtime capacity.

### `circular_lock_free_queue` {#circular-queue-alias}

{{signature:riwo.core.circular-queue-alias}}

Selects circular storage with either fixed or runtime capacity.

### `atomic_mutex_policy` {#atomic-mutex-policy}

{{signature:riwo.core.atomic-mutex-policy}}

Selects the policy used by an atomic mutex implementation.

### `atomic_mutex` {#atomic-mutex-alias}

{{signature:riwo.core.atomic-mutex-alias}}

The default balanced atomic mutex alias.

### `spin_mutex` {#spin-mutex-alias}

{{signature:riwo.core.spin-mutex-alias}}

The low-latency atomic mutex alias.

### `basic_atomic_unique_lock<Policy>` {#basic-atomic-unique-lock}

{{signature:riwo.core.basic-atomic-unique-lock}}

A `std::unique_lock` for exclusive ownership of the selected `basic_atomic_mutex<Policy>`. An owning guard unlocks it at scope exit.

### `atomic_unique_lock` {#atomic-unique-lock}

{{signature:riwo.core.atomic-unique-lock}}

An exclusive RAII lock for `atomic_mutex` using the balanced policy.

### `spin_unique_lock` {#spin-unique-lock}

{{signature:riwo.core.spin-unique-lock}}

An exclusive RAII lock for `spin_mutex`.

### `atomic_shared_mutex` {#atomic-shared-mutex-alias}

{{signature:riwo.core.atomic-shared-mutex-alias}}

The default balanced atomic shared mutex alias.

### `shared_mutex` {#shared-mutex-alias}

{{signature:riwo.core.shared-mutex-alias}}

The standard shared mutex type re-exported in namespace riwo.

### `shared_timed_mutex` {#shared-timed-mutex}

{{signature:riwo.core.shared-timed-mutex}}

Re-exports `std::shared_timed_mutex` with the standard timed shared and exclusive locking operations.

### `shared_shared_lock` {#shared-shared-lock}

{{signature:riwo.core.shared-shared-lock}}

A `std::shared_lock` for shared ownership of a `shared_mutex`.

### `shared_shared_timed_lock` {#shared-shared-timed-lock}

{{signature:riwo.core.shared-shared-timed-lock}}

A `std::shared_lock` for shared ownership of a `shared_timed_mutex`.

### `shared_unique_lock` {#shared-unique-lock}

{{signature:riwo.core.shared-unique-lock}}

A `std::unique_lock` for exclusive ownership of a `shared_mutex`.

### `shared_unique_timed_lock` {#shared-unique-timed-lock}

{{signature:riwo.core.shared-unique-timed-lock}}

A `std::unique_lock` for exclusive ownership of a `shared_timed_mutex`.

### `spin_shared_mutex` {#spin-shared-mutex}

{{signature:riwo.core.spin-shared-mutex}}

The shared atomic mutex configured to spin while waiting.

### `basic_atomic_shared_lock<Policy>` {#basic-atomic-shared-lock}

{{signature:riwo.core.basic-atomic-shared-lock}}

A `std::shared_lock` for shared ownership of a `basic_atomic_shared_mutex<Policy>`.

### `basic_atomic_shared_unique_lock<Policy>` {#basic-atomic-shared-unique-lock}

{{signature:riwo.core.basic-atomic-shared-unique-lock}}

A `std::unique_lock` for exclusive ownership of a `basic_atomic_shared_mutex<Policy>`.

### `atomic_shared_lock` {#atomic-shared-lock}

{{signature:riwo.core.atomic-shared-lock}}

A shared RAII lock for `atomic_shared_mutex` using the balanced policy.

### `atomic_shared_unique_lock` {#atomic-shared-unique-lock}

{{signature:riwo.core.atomic-shared-unique-lock}}

An exclusive RAII lock for `atomic_shared_mutex` using the balanced policy.

### `spin_shared_lock` {#spin-shared-lock}

{{signature:riwo.core.spin-shared-lock}}

A shared RAII lock for `spin_shared_mutex`.

### `spin_shared_unique_lock` {#spin-shared-unique-lock}

{{signature:riwo.core.spin-shared-unique-lock}}

An exclusive RAII lock for `spin_shared_mutex`.

## Errors and lifetime {#errors}

When a queue is full, ordinary insertion returns `false`. Forced insertion can discard old elements. Wait until all threads have finished using a queue or mutex before destroying it.

## See also {#related}

- {{page:core.example.lock-free-queue}}
- {{page:module.core}}
