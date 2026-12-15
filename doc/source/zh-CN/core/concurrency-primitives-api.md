在线程之间传递独立的值时可以使用队列。多步操作需要一致地访问同一对象时，使用互斥量保护共享状态。

- {{api:riwo.core.lock-free-queue-type}} 提供链式和环形两种先进先出队列。基类 {{api:riwo.core.lock-free-queue-base}} 提供允许移除旧值的强制入队操作。
- {{api:riwo.core.basic-atomic-mutex}} 允许单个线程独占访问。
- {{api:riwo.core.basic-atomic-shared-mutex}} 允许多个读者共享访问，写者独占访问。

## 头文件与 CMake {#header-and-cmake}

队列使用 `<riwo/core/lock_free_queue.h>`，独占互斥量使用 `<riwo/core/atomic_mutex.h>`，共享互斥量使用 `<riwo/core/shared_mutex.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 选择同步方式 {#behavior}

### 队列容量 {#queue-capacity}

模板容量为正数时上限固定，为零时可在运行时调整。默认环形队列的初始容量为 64。未指定容量的链式队列可能持续增长，直至分配失败。

### 并发访问 {#concurrent-operations}

根据入队或出队操作的返回值判断是否成功。检查 `empty()` 后再调用 `dequeue()`，其他消费者可能已经取走了元素。{{page:core.example.lock-free-queue}}展示了如何在操作失败时重试。

{{snippet:core.lock-free-queue.producer-consumer}}

### 选择加锁策略与守卫 {#mutex-policy-and-guards}

发生争用时，`balanced` 通过原子等待挂起调用。`low_latency` 使用自旋，`spin` 是其别名。两种原子互斥量都使用这些策略。`basic_atomic_shared_mutex` 有写者等待或持有独占锁时，会阻止新读者加锁，已有读者释放共享锁后写者才能继续。独占访问使用 `lock()`，共享访问使用 `lock_shared()`。

临界区可能因异常或提前返回而退出时，使用守卫管理锁。`*_unique_lock` 别名管理独占所有权，`*_shared_lock` 别名管理兼容共享互斥量的共享所有权。直接加锁时，由持有锁的线程调用对应的解锁操作。在所有守卫、持有者和等待者结束使用之前，保持互斥量有效。

## 策略与类型别名 {#declarations}

### `queue_type` {#queue-type-enum}

{{signature:riwo.core.queue-type-enum}}

选择链式或环形队列实现。

### `linked_lock_free_queue` {#linked-queue-alias}

{{signature:riwo.core.linked-queue-alias}}

选择链式存储，可指定固定或运行时容量。

### `circular_lock_free_queue` {#circular-queue-alias}

{{signature:riwo.core.circular-queue-alias}}

选择环形存储，可指定固定或运行时容量。

### `atomic_mutex_policy` {#atomic-mutex-policy}

{{signature:riwo.core.atomic-mutex-policy}}

选择原子互斥量实现使用的策略。

### `atomic_mutex` {#atomic-mutex-alias}

{{signature:riwo.core.atomic-mutex-alias}}

默认均衡策略的原子互斥量别名。

### `spin_mutex` {#spin-mutex-alias}

{{signature:riwo.core.spin-mutex-alias}}

低延迟策略的原子互斥量别名。

### `basic_atomic_unique_lock<Policy>` {#basic-atomic-unique-lock}

{{signature:riwo.core.basic-atomic-unique-lock}}

用于独占持有所选 `basic_atomic_mutex<Policy>` 的 `std::unique_lock`。持有锁的守卫离开作用域时解锁。

### `atomic_unique_lock` {#atomic-unique-lock}

{{signature:riwo.core.atomic-unique-lock}}

采用平衡策略、用于 `atomic_mutex` 的独占 RAII 锁。

### `spin_unique_lock` {#spin-unique-lock}

{{signature:riwo.core.spin-unique-lock}}

用于 `spin_mutex` 的独占 RAII 锁。

### `atomic_shared_mutex` {#atomic-shared-mutex-alias}

{{signature:riwo.core.atomic-shared-mutex-alias}}

默认均衡策略的原子共享互斥量别名。

### `shared_mutex` {#shared-mutex-alias}

{{signature:riwo.core.shared-mutex-alias}}

在 `riwo` 命名空间中重新导出的标准共享互斥量类型。

### `shared_timed_mutex` {#shared-timed-mutex}

{{signature:riwo.core.shared-timed-mutex}}

重新导出 `std::shared_timed_mutex`，提供标准的限时共享与独占加锁操作。

### `shared_shared_lock` {#shared-shared-lock}

{{signature:riwo.core.shared-shared-lock}}

用于共享持有 `shared_mutex` 的 `std::shared_lock`。

### `shared_shared_timed_lock` {#shared-shared-timed-lock}

{{signature:riwo.core.shared-shared-timed-lock}}

用于共享持有 `shared_timed_mutex` 的 `std::shared_lock`。

### `shared_unique_lock` {#shared-unique-lock}

{{signature:riwo.core.shared-unique-lock}}

用于独占持有 `shared_mutex` 的 `std::unique_lock`。

### `shared_unique_timed_lock` {#shared-unique-timed-lock}

{{signature:riwo.core.shared-unique-timed-lock}}

用于独占持有 `shared_timed_mutex` 的 `std::unique_lock`。

### `spin_shared_mutex` {#spin-shared-mutex}

{{signature:riwo.core.spin-shared-mutex}}

等待时采用自旋策略的共享原子互斥量。

### `basic_atomic_shared_lock<Policy>` {#basic-atomic-shared-lock}

{{signature:riwo.core.basic-atomic-shared-lock}}

用于共享持有 `basic_atomic_shared_mutex<Policy>` 的 `std::shared_lock`。

### `basic_atomic_shared_unique_lock<Policy>` {#basic-atomic-shared-unique-lock}

{{signature:riwo.core.basic-atomic-shared-unique-lock}}

用于独占持有 `basic_atomic_shared_mutex<Policy>` 的 `std::unique_lock`。

### `atomic_shared_lock` {#atomic-shared-lock}

{{signature:riwo.core.atomic-shared-lock}}

采用平衡策略、用于 `atomic_shared_mutex` 的共享 RAII 锁。

### `atomic_shared_unique_lock` {#atomic-shared-unique-lock}

{{signature:riwo.core.atomic-shared-unique-lock}}

采用平衡策略、用于 `atomic_shared_mutex` 的独占 RAII 锁。

### `spin_shared_lock` {#spin-shared-lock}

{{signature:riwo.core.spin-shared-lock}}

用于 `spin_shared_mutex` 的共享 RAII 锁。

### `spin_shared_unique_lock` {#spin-shared-unique-lock}

{{signature:riwo.core.spin-shared-unique-lock}}

用于 `spin_shared_mutex` 的独占 RAII 锁。

## 错误与生命周期 {#errors}

队列已满时，普通入队返回 `false`，强制入队可能移除旧元素。销毁队列或互斥量之前，须等待所有线程结束对它的访问。

## 相关文档 {#related}

- {{page:core.example.lock-free-queue}}
- {{page:module.core}}
