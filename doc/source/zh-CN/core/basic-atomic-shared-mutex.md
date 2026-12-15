`riwo::basic_atomic_shared_mutex<Policy>` 允许多个线程并发读取，写入时只允许一个线程独占访问。读取时获取共享锁，更新时获取独占锁。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/shared_mutex.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 读取与更新数据 <a name="behavior"></a>

使用 [`riwo::atomic_shared_lock`](concurrency-primitives-api.md#atomic-shared-lock) 在共享锁保护下复制数据，使用 [`riwo::atomic_shared_unique_lock`](concurrency-primitives-api.md#atomic-shared-unique-lock) 在独占锁保护下替换数据。两个守卫都会在离开作用域时释放锁。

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

多个线程可同时执行 `read_value()`。一旦有写者持锁或等待，新的读者便需要等待。已有读者全部释放锁后，写者才能更新 `value`。

默认的 `balanced` 策略采用原子等待。`low_latency` 策略采用自旋等待，可将 [`riwo::spin_shared_mutex`](concurrency-primitives-api.md#spin-shared-mutex) 与 [`riwo::spin_shared_lock`](concurrency-primitives-api.md#spin-shared-lock)、[`riwo::spin_shared_unique_lock`](concurrency-primitives-api.md#spin-shared-unique-lock) 搭配使用。

## 声明与公共成员 <a name="declarations"></a>

### `basic_atomic_shared_mutex` <a name="basic-atomic-shared-mutex"></a>

<!-- signature:riwo.core.basic-atomic-shared-mutex -->

支持共享与独占所有权的原子互斥量。

### `basic_atomic_shared_mutex()` <a name="atomic-shared-mutex-constructor"></a>

<!-- signature:riwo.core.atomic-shared-mutex-constructor -->

构造初始无共享持有者或独占持有者的互斥量。

### `~basic_atomic_shared_mutex()` <a name="atomic-shared-mutex-destructor"></a>

<!-- signature:riwo.core.atomic-shared-mutex-destructor -->

所有读者、写者和等待者都结束使用后方可销毁。只要还有守卫可能访问互斥量，就须保持互斥量有效。

### `lock` <a name="shared-mutex-lock"></a>

<!-- signature:riwo.core.shared-mutex-lock -->

取得独占所有权。

### `try_lock` <a name="shared-mutex-try-lock"></a>

<!-- signature:riwo.core.shared-mutex-try-lock -->

尝试取得独占所有权，但不等待。

### `unlock()` <a name="shared-mutex-unlock"></a>

<!-- signature:riwo.core.shared-mutex-unlock -->

释放独占所有权。调用线程必须持有独占锁。平衡策略会唤醒等待的写者，没有写者排队时则允许等待的读者继续。

### `lock_shared` <a name="shared-mutex-lock-shared"></a>

<!-- signature:riwo.core.shared-mutex-lock-shared -->

取得共享所有权。

### `try_lock_shared` <a name="shared-mutex-try-lock-shared"></a>

<!-- signature:riwo.core.shared-mutex-try-lock-shared -->

尝试取得共享所有权，但不等待。

### `unlock_shared` <a name="shared-mutex-unlock-shared"></a>

<!-- signature:riwo.core.shared-mutex-unlock-shared -->

释放共享所有权。

## 错误与边界情况 <a name="errors"></a>

`try_lock()` 和 `try_lock_shared()` 无法立即取得锁时返回 `false`。成功取得独占锁后使用 `unlock()` 释放，取得共享锁后使用 `unlock_shared()` 释放。

持有共享锁时调用 `lock()` 可能导致线程等待自己。应先释放共享锁，再取得独占锁，并重新检查数据，因为其他写者可能在两次操作之间修改了数据。

## 相关文档 <a name="related"></a>

- [`riwo::atomic_mutex_policy`](concurrency-primitives-api.md#atomic-mutex-policy)
- [`riwo::atomic_shared_mutex`](concurrency-primitives-api.md#atomic-shared-mutex-alias)
- [`riwo::spin_shared_mutex`](concurrency-primitives-api.md#spin-shared-mutex)
- [`riwo::basic_atomic_shared_lock`](concurrency-primitives-api.md#basic-atomic-shared-lock)
- [`riwo::basic_atomic_shared_unique_lock`](concurrency-primitives-api.md#basic-atomic-shared-unique-lock)
- [`riwo::basic_atomic_mutex`](basic-atomic-mutex.md#basic-atomic-mutex)
- [无锁队列与互斥量](concurrency-primitives-api.md)
