`riwo::lock_free_queue_base<T, Derived>` gives both specializations of [`riwo::lock_free_queue`](lock-free-queue.md#lock-free-queue-type) a way to admit a new value when the queue is full. Use these inherited operations only if the application can discard older values.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/lock_free_queue.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Making room for a new value <a name="behavior"></a>

Call `force_enqueue()` on the queue to copy or move a value. To construct a value from arguments and count evictions, call `force_emplace()`.

```cpp
#include <riwo/core/lock_free_queue.h>

int main()
{
	riwo::circular_lock_free_queue<int, 2> samples;
	samples.force_enqueue(10);
	samples.force_enqueue(20);
	const auto removed = samples.force_emplace(30);
	auto first = samples.dequeue();
	return removed == 1 and first and *first == 20 ? 0 : 1;
}
```

The third insertion evicts `10`. The call returns `1` and the next value in FIFO order is `20`.

The base calls `full()`, `dequeue()` and `emplace()` on `Derived`. These operations can interleave with other producers and consumers. Insertion may require several attempts. Only values that this call actually removes count toward the return value.

## Declaration and public members <a name="declarations"></a>

### `lock_free_queue_base<T, Derived>` <a name="lock-free-queue-base"></a>

<!-- signature:riwo.core.lock-free-queue-base -->

The common CRTP base for the linked and circular queue types. It supplies the force-insertion members through the concrete `Derived` queue. Create and use a concrete queue specialization.

### `force_enqueue` <a name="queue-force-enqueue-move"></a>

<!-- signature:riwo.core.queue-force-enqueue-move -->

Inserts while removing old elements as needed to make room.

### `force_enqueue(const element_t&)` <a name="queue-force-enqueue-copy"></a>

<!-- signature:riwo.core.queue-force-enqueue-copy -->

Copies a value into the queue, evicting older values when needed. Available when `element_t` satisfies the copy-construction concept. Use `force_emplace()` to obtain the number evicted by the call.

### `force_emplace` <a name="queue-force-emplace"></a>

<!-- signature:riwo.core.queue-force-emplace -->

Constructs an element and returns the number of elements forced out.

## Errors and boundary cases <a name="errors"></a>

Removing an old element and constructing its replacement are separate operations. If construction throws, the exception propagates and the queue cannot restore elements already removed. Use [`riwo::lock_free_queue<T, queue_type::circular, N>::emplace`](lock-free-queue.md#queue-emplace) when an insertion must preserve existing values.

## See also <a name="related"></a>

- [`riwo::lock_free_queue`](lock-free-queue.md#lock-free-queue-type)
- [`riwo::lock_free_queue<T, queue_type::circular, N>::emplace`](lock-free-queue.md#queue-emplace)
- [`riwo::lock_free_queue<T, queue_type::circular, N>::dequeue`](lock-free-queue.md#queue-dequeue-optional)
- [Core lock-free queue example](lock-free-queue-example.md)
- [Lock-free queues and mutexes](concurrency-primitives-api.md)
