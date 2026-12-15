`riwo::basic_atomic_shared_mutex<Policy>` 允许多个线程并发读取，写入时只允许一个线程独占访问。读取时获取共享锁，更新时获取独占锁。

## 头文件与 CMake {#header-and-cmake}

包含 `<riwo/core/shared_mutex.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 读取与更新数据 {#behavior}

使用 {{api:riwo.core.atomic-shared-lock}} 在共享锁保护下复制数据，使用 {{api:riwo.core.atomic-shared-unique-lock}} 在独占锁保护下替换数据。两个守卫都会在离开作用域时释放锁。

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

默认的 `balanced` 策略采用原子等待。`low_latency` 策略采用自旋等待，可将 {{api:riwo.core.spin-shared-mutex}} 与 {{api:riwo.core.spin-shared-lock}}、{{api:riwo.core.spin-shared-unique-lock}} 搭配使用。

## 声明与公共成员 {#declarations}

### `basic_atomic_shared_mutex` {#basic-atomic-shared-mutex}

{{signature:riwo.core.basic-atomic-shared-mutex}}

支持共享与独占所有权的原子互斥量。

### `basic_atomic_shared_mutex()` {#atomic-shared-mutex-constructor}

{{signature:riwo.core.atomic-shared-mutex-constructor}}

构造初始无共享持有者或独占持有者的互斥量。

### `~basic_atomic_shared_mutex()` {#atomic-shared-mutex-destructor}

{{signature:riwo.core.atomic-shared-mutex-destructor}}

所有读者、写者和等待者都结束使用后方可销毁。只要还有守卫可能访问互斥量，就须保持互斥量有效。

### `lock` {#shared-mutex-lock}

{{signature:riwo.core.shared-mutex-lock}}

取得独占所有权。

### `try_lock` {#shared-mutex-try-lock}

{{signature:riwo.core.shared-mutex-try-lock}}

尝试取得独占所有权，但不等待。

### `unlock()` {#shared-mutex-unlock}

{{signature:riwo.core.shared-mutex-unlock}}

释放独占所有权。调用线程必须持有独占锁。平衡策略会唤醒等待的写者，没有写者排队时则允许等待的读者继续。

### `lock_shared` {#shared-mutex-lock-shared}

{{signature:riwo.core.shared-mutex-lock-shared}}

取得共享所有权。

### `try_lock_shared` {#shared-mutex-try-lock-shared}

{{signature:riwo.core.shared-mutex-try-lock-shared}}

尝试取得共享所有权，但不等待。

### `unlock_shared` {#shared-mutex-unlock-shared}

{{signature:riwo.core.shared-mutex-unlock-shared}}

释放共享所有权。

## 错误与边界情况 {#errors}

`try_lock()` 和 `try_lock_shared()` 无法立即取得锁时返回 `false`。成功取得独占锁后使用 `unlock()` 释放，取得共享锁后使用 `unlock_shared()` 释放。

持有共享锁时调用 `lock()` 可能导致线程等待自己。应先释放共享锁，再取得独占锁，并重新检查数据，因为其他写者可能在两次操作之间修改了数据。

## 相关文档 {#related}

- {{api:riwo.core.atomic-mutex-policy}}
- {{api:riwo.core.atomic-shared-mutex-alias}}
- {{api:riwo.core.spin-shared-mutex}}
- {{api:riwo.core.basic-atomic-shared-lock}}
- {{api:riwo.core.basic-atomic-shared-unique-lock}}
- {{api:riwo.core.basic-atomic-mutex}}
- {{page:api.core.concurrency-primitives}}
