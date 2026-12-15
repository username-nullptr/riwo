`riwo::basic_atomic_mutex<Policy>` 允许一个线程独占访问共享状态。模板参数决定其他线程遇到锁争用时如何等待。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/atomic_mutex.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 保护共享状态 <a name="behavior"></a>

默认的 `balanced` 策略可搭配使用 [`riwo::atomic_mutex`](concurrency-primitives-api.md#atomic-mutex-alias) 和 [`riwo::atomic_unique_lock`](concurrency-primitives-api.md#atomic-unique-lock)。守卫在构造时加锁，在 `next_id()` 返回时释放锁。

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

所有访问 `count` 的线程都应使用同一把互斥量。读取、递增、复制返回值这三步都在守卫持锁期间完成。

发生争用时，`balanced` 策略会等待原子状态变化，`unlock()` 唤醒一个等待线程。`low_latency` 策略（也称 `spin`）会循环检查锁状态。使用此策略时，可将 [`riwo::spin_mutex`](concurrency-primitives-api.md#spin-mutex-alias) 与 [`riwo::spin_unique_lock`](concurrency-primitives-api.md#spin-unique-lock) 搭配使用。

## 声明与公共成员 <a name="declarations"></a>

### `basic_atomic_mutex` <a name="basic-atomic-mutex"></a>

<!-- signature:riwo.core.basic-atomic-mutex -->

锁状态由原子变量管理的互斥量实现。

### `native_handle_t` <a name="atomic-mutex-native-handle-type"></a>

<!-- signature:riwo.core.atomic-mutex-native-handle-type -->

`std::atomic_uint32_t` 的别名，表示原生锁状态的类型。

### `basic_atomic_mutex()` <a name="atomic-mutex-constructor"></a>

<!-- signature:riwo.core.atomic-mutex-constructor -->

按选定的争用策略构造初始未加锁的互斥量。

### `~basic_atomic_mutex()` <a name="atomic-mutex-destructor"></a>

<!-- signature:riwo.core.atomic-mutex-destructor -->

所有持有者和等待者都结束使用后方可销毁。析构不会释放已持有的锁或唤醒等待者。

### `lock` <a name="atomic-mutex-lock"></a>

<!-- signature:riwo.core.atomic-mutex-lock -->

等待或自旋，直到取得独占所有权。

### `try_lock` <a name="atomic-mutex-try-lock"></a>

<!-- signature:riwo.core.atomic-mutex-try-lock -->

尝试取得独占所有权，但不等待。

### `unlock` <a name="atomic-mutex-unlock"></a>

<!-- signature:riwo.core.atomic-mutex-unlock -->

释放独占所有权。

### `native_handle()` <a name="atomic-mutex-native-handle"></a>

<!-- signature:riwo.core.atomic-mutex-native-handle -->

借用互斥量内部的原子状态，引用的有效期与互斥量一致。直接写入或通知不属于加锁契约。通过加锁接口更改所有权。

## 错误与边界情况 <a name="errors"></a>

`try_lock()` 无法立即取得独占所有权时返回 `false`。只有成功加锁的线程才能调用 `unlock()`。持锁线程再次调用 `lock()` 可能会一直等待。

在所有守卫、持有者和等待线程都结束使用之后再销毁互斥量。

## 相关文档 <a name="related"></a>

- [`riwo::atomic_mutex_policy`](concurrency-primitives-api.md#atomic-mutex-policy)
- [`riwo::atomic_mutex`](concurrency-primitives-api.md#atomic-mutex-alias)
- [`riwo::spin_mutex`](concurrency-primitives-api.md#spin-mutex-alias)
- [`riwo::basic_atomic_unique_lock`](concurrency-primitives-api.md#basic-atomic-unique-lock)
- [`riwo::basic_atomic_shared_mutex`](basic-atomic-shared-mutex.md#basic-atomic-shared-mutex)
- [无锁队列与互斥量](concurrency-primitives-api.md)
