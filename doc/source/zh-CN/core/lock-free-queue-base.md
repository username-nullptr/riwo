`riwo::lock_free_queue_base<T, Derived>` 为 {{api:riwo.core.lock-free-queue-type}} 的两种特化提供强制入队操作。队列已满时，这些操作可以移除旧元素来腾出空间。只在允许丢弃旧值时使用。

## 头文件与 CMake {#header-and-cmake}

包含 `<riwo/core/lock_free_queue.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 为新元素腾出空间 {#behavior}

在具体队列上调用 `force_enqueue()` 复制或移动一个值。需要从参数构造元素并统计移除数量时，调用 `force_emplace()`。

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

第三次插入时移除了 `10`。本次 `force_emplace()` 返回 `1`，接下来出队的值为 `20`。

基类通过 `Derived` 调用 `full()`、`dequeue()` 和 `emplace()`。其他生产者和消费者可能在各步之间操作队列，因此插入可能需要多次重试。返回值只统计本次调用实际移除的元素。

## 声明与公共成员 {#declarations}

### `lock_free_queue_base<T, Derived>` {#lock-free-queue-base}

{{signature:riwo.core.lock-free-queue-base}}

链式和环形队列的公共 CRTP 基类。它通过具体队列类型 `Derived` 提供强制插入成员。请创建并使用具体的队列特化。

### `force_enqueue` {#queue-force-enqueue-move}

{{signature:riwo.core.queue-force-enqueue-move}}

插入元素，并在需要时移除旧元素以腾出空间。

### `force_enqueue(const element_t&)` {#queue-force-enqueue-copy}

{{signature:riwo.core.queue-force-enqueue-copy}}

复制值并插入队列，必要时移除较旧的值。`element_t` 须满足复制构造概念。需要获知本次调用移除的元素数量时，使用 `force_emplace()`。

### `force_emplace` {#queue-force-emplace}

{{signature:riwo.core.queue-force-emplace}}

构造元素，并返回因此强制移除的元素数量。

## 错误与边界情况 {#errors}

移除旧元素和构造新元素分两步完成。如果构造抛出异常，异常会向外传播，已经移除的元素无法恢复。需要保留所有旧元素时，使用 {{api:riwo.core.queue-emplace}}。

## 相关文档 {#related}

- {{api:riwo.core.lock-free-queue-type}}
- {{api:riwo.core.queue-emplace}}
- {{api:riwo.core.queue-dequeue-optional}}
- {{page:core.example.lock-free-queue}}
- {{page:api.core.concurrency-primitives}}
