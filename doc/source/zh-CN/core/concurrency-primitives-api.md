在线程之间传递独立的值时可以使用队列。多步操作需要一致地访问同一对象时，使用互斥量保护共享状态。

- [`riwo::lock_free_queue`](lock-free-queue.md#lock-free-queue-type) 提供链式和环形两种先进先出队列。基类 [`riwo::lock_free_queue_base`](lock-free-queue-base.md#lock-free-queue-base) 提供允许移除旧值的强制入队操作。
- [`riwo::basic_atomic_mutex`](basic-atomic-mutex.md#basic-atomic-mutex) 允许单个线程独占访问。
- [`riwo::basic_atomic_shared_mutex`](basic-atomic-shared-mutex.md#basic-atomic-shared-mutex) 允许多个读者共享访问，写者独占访问。

## 头文件与 CMake <a name="header-and-cmake"></a>

队列使用 `<riwo/core/lock_free_queue.h>`，独占互斥量使用 `<riwo/core/atomic_mutex.h>`，共享互斥量使用 `<riwo/core/shared_mutex.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 选择同步方式 <a name="behavior"></a>

### 队列容量 <a name="queue-capacity"></a>

模板容量为正数时上限固定，为零时可在运行时调整。默认环形队列的初始容量为 64。未指定容量的链式队列可能持续增长，直至分配失败。

### 并发访问 <a name="concurrent-operations"></a>

根据入队或出队操作的返回值判断是否成功。检查 `empty()` 后再调用 `dequeue()`，其他消费者可能已经取走了元素。[Core 无锁队列示例](lock-free-queue-example.md)展示了如何在操作失败时重试。

<!-- snippet:core.lock-free-queue.producer-consumer -->
[`examples/core/lock_free_queue.cpp`](../../../../examples/core/lock_free_queue.cpp)
<!-- /snippet -->

### 选择加锁策略与守卫 <a name="mutex-policy-and-guards"></a>

发生争用时，`balanced` 通过原子等待挂起调用。`low_latency` 使用自旋，`spin` 是其别名。两种原子互斥量都使用这些策略。`basic_atomic_shared_mutex` 有写者等待或持有独占锁时，会阻止新读者加锁，已有读者释放共享锁后写者才能继续。独占访问使用 `lock()`，共享访问使用 `lock_shared()`。

临界区可能因异常或提前返回而退出时，使用守卫管理锁。`*_unique_lock` 别名管理独占所有权，`*_shared_lock` 别名管理兼容共享互斥量的共享所有权。直接加锁时，由持有锁的线程调用对应的解锁操作。在所有守卫、持有者和等待者结束使用之前，保持互斥量有效。

## 策略与类型别名 <a name="declarations"></a>

### `queue_type` <a name="queue-type-enum"></a>

<!-- signature:riwo.core.queue-type-enum -->

选择链式或环形队列实现。

### `linked_lock_free_queue` <a name="linked-queue-alias"></a>

<!-- signature:riwo.core.linked-queue-alias -->

选择链式存储，可指定固定或运行时容量。

### `circular_lock_free_queue` <a name="circular-queue-alias"></a>

<!-- signature:riwo.core.circular-queue-alias -->

选择环形存储，可指定固定或运行时容量。

### `atomic_mutex_policy` <a name="atomic-mutex-policy"></a>

<!-- signature:riwo.core.atomic-mutex-policy -->

选择原子互斥量实现使用的策略。

### `atomic_mutex` <a name="atomic-mutex-alias"></a>

<!-- signature:riwo.core.atomic-mutex-alias -->

默认均衡策略的原子互斥量别名。

### `spin_mutex` <a name="spin-mutex-alias"></a>

<!-- signature:riwo.core.spin-mutex-alias -->

低延迟策略的原子互斥量别名。

### `basic_atomic_unique_lock<Policy>` <a name="basic-atomic-unique-lock"></a>

<!-- signature:riwo.core.basic-atomic-unique-lock -->

用于独占持有所选 `basic_atomic_mutex<Policy>` 的 `std::unique_lock`。持有锁的守卫离开作用域时解锁。

### `atomic_unique_lock` <a name="atomic-unique-lock"></a>

<!-- signature:riwo.core.atomic-unique-lock -->

采用平衡策略、用于 `atomic_mutex` 的独占 RAII 锁。

### `spin_unique_lock` <a name="spin-unique-lock"></a>

<!-- signature:riwo.core.spin-unique-lock -->

用于 `spin_mutex` 的独占 RAII 锁。

### `atomic_shared_mutex` <a name="atomic-shared-mutex-alias"></a>

<!-- signature:riwo.core.atomic-shared-mutex-alias -->

默认均衡策略的原子共享互斥量别名。

### `shared_mutex` <a name="shared-mutex-alias"></a>

<!-- signature:riwo.core.shared-mutex-alias -->

在 `riwo` 命名空间中重新导出的标准共享互斥量类型。

### `shared_timed_mutex` <a name="shared-timed-mutex"></a>

<!-- signature:riwo.core.shared-timed-mutex -->

重新导出 `std::shared_timed_mutex`，提供标准的限时共享与独占加锁操作。

### `shared_shared_lock` <a name="shared-shared-lock"></a>

<!-- signature:riwo.core.shared-shared-lock -->

用于共享持有 `shared_mutex` 的 `std::shared_lock`。

### `shared_shared_timed_lock` <a name="shared-shared-timed-lock"></a>

<!-- signature:riwo.core.shared-shared-timed-lock -->

用于共享持有 `shared_timed_mutex` 的 `std::shared_lock`。

### `shared_unique_lock` <a name="shared-unique-lock"></a>

<!-- signature:riwo.core.shared-unique-lock -->

用于独占持有 `shared_mutex` 的 `std::unique_lock`。

### `shared_unique_timed_lock` <a name="shared-unique-timed-lock"></a>

<!-- signature:riwo.core.shared-unique-timed-lock -->

用于独占持有 `shared_timed_mutex` 的 `std::unique_lock`。

### `spin_shared_mutex` <a name="spin-shared-mutex"></a>

<!-- signature:riwo.core.spin-shared-mutex -->

等待时采用自旋策略的共享原子互斥量。

### `basic_atomic_shared_lock<Policy>` <a name="basic-atomic-shared-lock"></a>

<!-- signature:riwo.core.basic-atomic-shared-lock -->

用于共享持有 `basic_atomic_shared_mutex<Policy>` 的 `std::shared_lock`。

### `basic_atomic_shared_unique_lock<Policy>` <a name="basic-atomic-shared-unique-lock"></a>

<!-- signature:riwo.core.basic-atomic-shared-unique-lock -->

用于独占持有 `basic_atomic_shared_mutex<Policy>` 的 `std::unique_lock`。

### `atomic_shared_lock` <a name="atomic-shared-lock"></a>

<!-- signature:riwo.core.atomic-shared-lock -->

采用平衡策略、用于 `atomic_shared_mutex` 的共享 RAII 锁。

### `atomic_shared_unique_lock` <a name="atomic-shared-unique-lock"></a>

<!-- signature:riwo.core.atomic-shared-unique-lock -->

采用平衡策略、用于 `atomic_shared_mutex` 的独占 RAII 锁。

### `spin_shared_lock` <a name="spin-shared-lock"></a>

<!-- signature:riwo.core.spin-shared-lock -->

用于 `spin_shared_mutex` 的共享 RAII 锁。

### `spin_shared_unique_lock` <a name="spin-shared-unique-lock"></a>

<!-- signature:riwo.core.spin-shared-unique-lock -->

用于 `spin_shared_mutex` 的独占 RAII 锁。

## 错误与生命周期 <a name="errors"></a>

队列已满时，普通入队返回 `false`，强制入队可能移除旧元素。销毁队列或互斥量之前，须等待所有线程结束对它的访问。

## 相关文档 <a name="related"></a>

- [Core 无锁队列示例](lock-free-queue-example.md)
- [Core 模块](../modules/core-index.md)
