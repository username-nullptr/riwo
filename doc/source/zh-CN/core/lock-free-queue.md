`riwo::lock_free_queue<T, DS, N>` 按先进先出顺序在生产者和消费者之间传递元素。默认的 `riwo::lock_free_queue<T>` 使用环形存储，初始容量为 64，可在运行时调整。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/lock_free_queue.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 使用队列 <a name="behavior"></a>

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

示例中的队列只能容纳两个元素。第三次调用 `enqueue()` 返回 `false`，随后 `dequeue()` 仍取出 `10`。多线程用法见[Core 无锁队列示例](lock-free-queue-example.md)。

### 选择存储策略与容量 <a name="queue-capacity"></a>

`queue_type::linked` 使用链式节点。`queue_type::circular` 使用环形存储，运行时定容的版本可增设存储块。两种队列特化均按 FIFO 插入和取出。模板容量 `N` 为正数时固定上限，为零时允许在运行时定容。

插入失败时需要保留旧值，可以使用 `enqueue()` 或 `emplace()`，并检查布尔返回值。新值应优先入队时，使用 `force_enqueue()` 或 `force_emplace()`。它们会重试插入，并可能移除较旧的值。`force_emplace()` 的返回值只统计本次调用实际移除的元素。

强制入队操作继承自 [`riwo::lock_free_queue_base`](lock-free-queue-base.md#lock-free-queue-base)。

### 并发操作与执行进度 <a name="concurrent-operations"></a>

多个生产者和消费者可以并发使用队列。`empty()`、`full()` 和 `size()` 返回调用时观测到的值。生产者可能已经预留容量但还未发布元素。请根据 `enqueue()`、`emplace()` 或 `dequeue()` 各自的返回值判断本次操作是否成功。执行进度可能受并发调用、内存分配，以及元素的构造、赋值或析构影响。

运行时定容环形队列的 `set_capacity()` 和 `compact()` 彼此串行。扩容可能分配环形存储块。缩容只改变允许插入的逻辑上限，并保留当前元素和存储。`compact()` 可以退役已排空的存储块。当目标容量不超过当前存储块的一半、且上一代存储已无待完成的切换时，也可将后续写入切换到更小的块。如果存储仍受活动的生产者或消费者保护，则延后回收。移动或销毁队列之前须停止全部访问。

## 声明与公共成员 <a name="declarations"></a>

### `lock_free_queue` <a name="lock-free-queue-type"></a>

<!-- signature:riwo.core.lock-free-queue-type -->

按存储策略和容量参数化的并发队列。

### `element_t` <a name="queue-element-type"></a>

<!-- signature:riwo.core.queue-element-type -->

表示两种存储策略共同使用的元素类型 `T`。

### `capacity_v` <a name="queue-static-capacity-value"></a>

<!-- signature:riwo.core.queue-static-capacity-value -->

等于模板参数 `N`。零表示运行时设置容量，正数表示编译期固定容量。

### `lock_free_queue(size_t)` <a name="queue-initial-capacity-constructor"></a>

<!-- signature:riwo.core.queue-initial-capacity-constructor -->

构造空的运行时定容队列。正数参数表示初始逻辑容量。零采用存储策略的默认值，环形队列为 64，链式队列为 `size_t` 的最大值。

### `lock_free_queue()` <a name="queue-default-constructor"></a>

<!-- signature:riwo.core.queue-default-constructor -->

构造空队列。固定容量队列使用 `N`。运行时定容队列使用上方所述的存储策略默认值。

### `lock_free_queue(lock_free_queue&&)` <a name="queue-move-constructor"></a>

<!-- signature:riwo.core.queue-move-constructor -->

转移元素及容量状态，并将源对象重置为同一特化的默认构造空队列。须在没有线程使用源对象时移动。

### `operator=(lock_free_queue&&)` <a name="queue-move-assignment"></a>

<!-- signature:riwo.core.queue-move-assignment -->

释放目标中的原有内容，并转移源队列的状态。源队列按移动构造规则重置。自移动赋值没有效果。两条队列都不得有进行中的操作。

### `~lock_free_queue()` <a name="queue-destructor"></a>

<!-- signature:riwo.core.queue-destructor -->

销毁剩余元素并释放队列存储。析构前须等待生产者、消费者和管理操作全部结束。

### `enqueue(element_t&&)` <a name="queue-enqueue-move"></a>

<!-- signature:riwo.core.queue-enqueue-move -->

容量允许时将元素移动到队列中。

### `enqueue(const element_t&)` <a name="queue-enqueue-copy"></a>

<!-- signature:riwo.core.queue-enqueue-copy -->

容量允许时将元素复制到队列中。

### `emplace` <a name="queue-emplace"></a>

<!-- signature:riwo.core.queue-emplace -->

容量允许时在队列内部原位构造元素。

### `dequeue()` <a name="queue-dequeue-optional"></a>

<!-- signature:riwo.core.queue-dequeue-optional -->

移除最早的元素。队列为空时返回空的 `optional`。

### `dequeue(element_t&)` <a name="queue-dequeue-output"></a>

<!-- signature:riwo.core.queue-dequeue-output -->

将最早元素写入给定对象，并通过返回值报告是否成功。

### `empty` <a name="queue-empty"></a>

<!-- signature:riwo.core.queue-empty -->

检查队列当前是否没有元素。

### `full` <a name="queue-full"></a>

<!-- signature:riwo.core.queue-full -->

检查有界队列当前是否已无空位。

### `size` <a name="queue-size"></a>

<!-- signature:riwo.core.queue-size -->

返回队列当前大小。

### `capacity() · N > 0` <a name="queue-fixed-capacity"></a>

<!-- signature:riwo.core.queue-fixed-capacity -->

在编译期返回固定模板容量 `N`。两种队列策略均提供此重载。

### `capacity() · N == 0` <a name="queue-runtime-capacity"></a>

<!-- signature:riwo.core.queue-runtime-capacity -->

读取当前逻辑容量。链式队列采用无限制模式时，返回 `size_t` 的最大值。环形队列保留的存储空间可以大于返回的逻辑容量。

### `set_capacity(size_t) · 链式` <a name="linked-queue-set-capacity"></a>

<!-- signature:riwo.core.linked-queue-set-capacity -->

更改运行时定容链式队列的逻辑容量。零表示无需设置有限上限。缩小时保留已有元素，队列达到或超过新上限时拒绝继续插入。

### `set_capacity(size_t) · 环形` <a name="queue-set-capacity"></a>

<!-- signature:riwo.core.queue-set-capacity -->

设置运行时定容环形队列的逻辑容量。传入零会将上限恢复为 64。缩小时保留已有元素及存储空间。可调用 `compact()` 尝试释放闲置空间。

### `compact` <a name="queue-compact"></a>

<!-- signature:riwo.core.queue-compact -->

管理运行时定容环形队列的存储。替换、退役或回收存储块时返回 `true`。此操作可能分配内存，并与其他存储管理调用串行。受保护的存储会延后回收，无需等待正在运行的生产者或消费者。

## 错误与边界情况 <a name="errors"></a>

无法取得可插入位置时返回 `false`。如果元素构造抛出异常，异常会向外传播，该元素不会留在队列中。出队会先移除元素，再返回该元素。移出元素或向输出对象赋值抛出异常时，已经移除的元素不会放回队列。带输出参数的重载除了要求构造，还要求可从取出的元素赋值。运行时分配可能失败。强制插入在元素构造失败之前可能已经移除了旧元素。

## 相关文档 <a name="related"></a>

- [`riwo::queue_type`](concurrency-primitives-api.md#queue-type-enum)
- [`riwo::linked_lock_free_queue`](concurrency-primitives-api.md#linked-queue-alias)
- [`riwo::circular_lock_free_queue`](concurrency-primitives-api.md#circular-queue-alias)
- [`riwo::lock_free_queue_base`](lock-free-queue-base.md#lock-free-queue-base)
- [Core 无锁队列示例](lock-free-queue-example.md)
- [无锁队列与互斥量](concurrency-primitives-api.md)
