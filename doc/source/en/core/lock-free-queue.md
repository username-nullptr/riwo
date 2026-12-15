`riwo::lock_free_queue<T, DS, N>` transfers values in FIFO order between producers and consumers. `riwo::lock_free_queue<T>` starts with a circular buffer for 64 values and allows you to change the capacity at runtime.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/lock_free_queue.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Using the queue <a name="behavior"></a>

```cpp
#include <riwo/core/lock_free_queue.h>

int main()
{
	riwo::lock_free_queue<int> queue(2);
	if( not queue.enqueue(10) or not queue.enqueue(20) )
		return 1;

	const bool accepted = queue.enqueue(30);
	auto first = queue.dequeue();
	return not accepted and first and *first == 10 ? 0 : 1;
}
```

In this example the queue has room for two values. The third call to `enqueue()` returns `false` and `dequeue()` still returns `10`. For a threaded example, see [Core lock-free queue example](lock-free-queue-example.md).

### Choose the storage and capacity <a name="queue-capacity"></a>

`queue_type::linked` stores values in linked nodes. `queue_type::circular` uses a ring, with a runtime-sized version that can add storage blocks. Both queue specializations implement FIFO insertion and removal. A positive template capacity `N` fixes the limit, and `N == 0` enables runtime sizing.

Use `enqueue()` or `emplace()` when a failed insertion should leave earlier values in place. Check their boolean result. Use `force_enqueue()` or `force_emplace()` when a new item should take precedence. They retry insertion and may remove older values. The count from `force_emplace()` includes only elements removed by that call.

The forced insertion operations are inherited from [`riwo::lock_free_queue_base`](lock-free-queue-base.md#lock-free-queue-base).

### Concurrent operations and progress <a name="concurrent-operations"></a>

Multiple producers and consumers can use a queue concurrently. `empty()`, `full()` and `size()` are observations. In particular, a producer may have reserved capacity before publishing its value. Use the result of `enqueue()`, `emplace()` or `dequeue()` to decide whether its operation succeeded. Progress can depend on competing calls, allocation and the element's construction, assignment or destruction.

Runtime circular `set_capacity()` and `compact()` serialize with each other. Growth may allocate a ring block. Shrinking changes the logical admission limit and retains current values and storage. `compact()` can retire drained blocks and switch future writes to a smaller block when the target is at most half the current block and an earlier generation is no longer pending. It defers reclamation of storage still protected by an active producer or consumer. Stop all access before moving or destroying the queue.

## Declaration and public members <a name="declarations"></a>

### `lock_free_queue` <a name="lock-free-queue-type"></a>

<!-- signature:riwo.core.lock-free-queue-type -->

A concurrent queue selected by storage strategy and capacity.

### `element_t` <a name="queue-element-type"></a>

<!-- signature:riwo.core.queue-element-type -->

Names the element type `T` stored by either queue strategy.

### `capacity_v` <a name="queue-static-capacity-value"></a>

<!-- signature:riwo.core.queue-static-capacity-value -->

Equals template argument `N`. Zero selects runtime sizing, and a positive value fixes the capacity at compile time.

### `lock_free_queue(size_t)` <a name="queue-initial-capacity-constructor"></a>

<!-- signature:riwo.core.queue-initial-capacity-constructor -->

Constructs an empty, runtime-sized queue. A positive argument is the initial logical capacity. Zero chooses the strategy default, which is 64 for circular queues and the maximum `size_t` value for linked queues.

### `lock_free_queue()` <a name="queue-default-constructor"></a>

<!-- signature:riwo.core.queue-default-constructor -->

Constructs an empty queue. A fixed-capacity queue uses `N`. A runtime-sized queue uses the corresponding strategy default described above.

### `lock_free_queue(lock_free_queue&&)` <a name="queue-move-constructor"></a>

<!-- signature:riwo.core.queue-move-constructor -->

Transfers the elements and capacity state. The source receives an empty, default-constructed queue of the same specialization. Move only when no thread is using the source.

### `operator=(lock_free_queue&&)` <a name="queue-move-assignment"></a>

<!-- signature:riwo.core.queue-move-assignment -->

Releases the destination's old contents and replaces them with the source state. The source is reset as in the move constructor. Self-assignment has no effect. Both queues must have no active operations.

### `~lock_free_queue()` <a name="queue-destructor"></a>

<!-- signature:riwo.core.queue-destructor -->

Destroys remaining elements and releases the queue storage. Wait for all producers, consumers and management operations to finish before destruction.

### `enqueue(element_t&&)` <a name="queue-enqueue-move"></a>

<!-- signature:riwo.core.queue-enqueue-move -->

Moves an element into the queue when capacity permits.

### `enqueue(const element_t&)` <a name="queue-enqueue-copy"></a>

<!-- signature:riwo.core.queue-enqueue-copy -->

Copies an element into the queue when capacity permits.

### `emplace` <a name="queue-emplace"></a>

<!-- signature:riwo.core.queue-emplace -->

Constructs an element in place when capacity permits.

### `dequeue()` <a name="queue-dequeue-optional"></a>

<!-- signature:riwo.core.queue-dequeue-optional -->

Removes the oldest element and returns empty when the queue is empty.

### `dequeue(element_t&)` <a name="queue-dequeue-output"></a>

<!-- signature:riwo.core.queue-dequeue-output -->

Writes the oldest element to the supplied object and reports success.

### `empty` <a name="queue-empty"></a>

<!-- signature:riwo.core.queue-empty -->

Checks whether the queue currently has no elements.

### `full` <a name="queue-full"></a>

<!-- signature:riwo.core.queue-full -->

Checks whether the bounded queue currently has no free slot.

### `size` <a name="queue-size"></a>

<!-- signature:riwo.core.queue-size -->

Returns the current queue size.

### `capacity() · N > 0` <a name="queue-fixed-capacity"></a>

<!-- signature:riwo.core.queue-fixed-capacity -->

Returns the fixed template capacity `N` at compile time. Available in both queue strategies.

### `capacity() · N == 0` <a name="queue-runtime-capacity"></a>

<!-- signature:riwo.core.queue-runtime-capacity -->

Reads the current logical capacity. For a linked queue configured without a bound, it returns the maximum `size_t` value. A circular queue can retain storage beyond this reported limit.

### `set_capacity(size_t) · linked` <a name="linked-queue-set-capacity"></a>

<!-- signature:riwo.core.linked-queue-set-capacity -->

Changes the logical limit of a runtime-sized linked queue. Zero makes it effectively unbounded. Shrinking retains existing elements and prevents new insertion while the queue is at or above the new limit.

### `set_capacity(size_t) · circular` <a name="queue-set-capacity"></a>

<!-- signature:riwo.core.queue-set-capacity -->

Sets the logical capacity of a runtime-sized circular queue. Zero restores the limit of 64. Shrinking preserves the elements and allocated storage. Call `compact()` to try to release unused storage.

### `compact` <a name="queue-compact"></a>

<!-- signature:riwo.core.queue-compact -->

Manages storage for a runtime-sized circular queue. Returns `true` if a block was replaced, retired or reclaimed. This operation can allocate and serializes with other storage-management calls. Storage still in use by producers or consumers is reclaimed later.

## Errors and boundary cases <a name="errors"></a>

Insertion returns `false` when it cannot reserve an insertion position. If constructing the element throws, the exception propagates without retaining that element. Dequeue removes the element before returning it. If moving it out or assigning it to the output object throws, the removed element stays removed. The output overload requires assignment from the extracted value in addition to construction. Runtime allocation can fail. Forced insertion can already have evicted a value when element construction fails.

## See also <a name="related"></a>

- [`riwo::queue_type`](concurrency-primitives-api.md#queue-type-enum)
- [`riwo::linked_lock_free_queue`](concurrency-primitives-api.md#linked-queue-alias)
- [`riwo::circular_lock_free_queue`](concurrency-primitives-api.md#circular-queue-alias)
- [`riwo::lock_free_queue_base`](lock-free-queue-base.md#lock-free-queue-base)
- [Core lock-free queue example](lock-free-queue-example.md)
- [Lock-free queues and mutexes](concurrency-primitives-api.md)
