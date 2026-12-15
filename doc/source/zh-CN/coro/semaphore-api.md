限制同时进入同一段工作的协程数量。用可用容量初始化计数信号量，进入前获取一个许可，使用该许可的工作结束后再释放。

- [获取许可]({{api:riwo.coro.basic-semaphore.acquire}})
- [限时获取]({{api:riwo.coro.basic-semaphore.try-acquire-for}})
- [释放许可]({{api:riwo.coro.basic-semaphore.release}})

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/coro/semaphore.h>`，使用已安装的 Coroutine 组件配置目标。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## 声明 {#declarations}

信号量模板与别名位于 `riwo::coro` 命名空间。下列构造函数、析构函数和操作均为 `basic_semaphore<Max>` 的成员。声明中的类常量 `max_v` 等于 `Max`。

### `basic_semaphore<Max>` {#basic-semaphore}

{{signature:riwo.coro.basic-semaphore}}

通过有限数量的许可控制并发访问。`Max` 指定编译期上限，必须大于零。信号量对象不能复制或移动。

### `semaphore` {#semaphore}

{{signature:riwo.coro.semaphore}}

使用默认许可上限的计数信号量。`semaphore slots(2)` 表示初始可用许可数为二。

### `binary_semaphore` {#binary-semaphore}

{{signature:riwo.coro.binary-semaphore}}

最多可用一个许可。初始计数设为零时，等待方需等到首次释放才能取得许可。

### `basic_semaphore(initial_count)` {#construct}

{{signature:riwo.coro.basic-semaphore.construct}}

初始可用许可数为 `initial_count`，默认值 `max_v` 等于 `Max`。

### `~basic_semaphore` {#destroy}

{{signature:riwo.coro.basic-semaphore.destroy}}

释放信号量的内部状态。销毁对象前，需等待所有使用者及尚未完成的获取操作结束。

### `acquire()` {#acquire}

{{signature:riwo.coro.basic-semaphore.acquire}}

等待此操作以取得一个许可。若无可用许可，协程使用当前执行器等待释放。

### `acquire(exec)` {#acquire-on}

{{signature:riwo.coro.basic-semaphore.acquire-on}}

若需要等待许可，使用 `exec` 调度唤醒操作。

### `try_acquire` {#try-acquire}

{{signature:riwo.coro.basic-semaphore.try-acquire}}

取得一个许可后返回 `true`。若当前计数为零，立即返回 `false`。

### `release(n)` {#release}

{{signature:riwo.coro.basic-semaphore.release}}

释放 `n` 个许可。每个许可可直接交给等待者，也可增加可用计数。返回释放后观察到的可用计数。

### `release()` {#release-binary}

{{signature:riwo.coro.basic-semaphore.release-binary}}

释放二值信号量的一个许可，返回观察到的可用计数。等待中的协程可以直接取得该许可。

### `try_acquire_for(timeout)` {#try-acquire-for}

{{signature:riwo.coro.basic-semaphore.try-acquire-for}}

在当前执行器上最多等待 `timeout`，返回是否取得许可。

### `try_acquire_for(exec, timeout)` {#try-acquire-for-on}

{{signature:riwo.coro.basic-semaphore.try-acquire-for-on}}

使用传入的执行器，在给定时长内等待许可。

### `try_acquire_until(timeout)` {#try-acquire-until}

{{signature:riwo.coro.basic-semaphore.try-acquire-until}}

使用当前执行器，等待到指定时间点。只有取得许可时才会返回 `true`。

### `try_acquire_until(exec, timeout)` {#try-acquire-until-on}

{{signature:riwo.coro.basic-semaphore.try-acquire-until-on}}

使用传入的执行器，在指定截止时间前等待许可。

### `max` {#max}

{{signature:riwo.coro.basic-semaphore.max}}

返回编译期许可上限 `Max`。

### `count` {#count}

{{signature:riwo.coro.basic-semaphore.count}}

返回当前可用许可数的快照。其他协程可能在查询结束后立即取得许可。

## 行为 {#behavior}

创建 `basic_semaphore<3> slots(2)` 时有两个可用许可。连续两次成功获取后，第三次 `try_acquire()` 返回 `false`。释放许可时，如果已有协程等待，许可可能直接交给等待者，此时可用计数仍可为零。为恢复容量，每次成功获取后都需对应一次释放。

```cpp
riwo::coro::basic_semaphore<3> slots(2);
const bool acquired = slots.try_acquire();
if( acquired )
{
	slots.release();
}
```

## 错误和边界情况 {#errors}

初始计数大于 `Max` 时，构造函数抛出 `riwo::invalid_argument`。计数信号量的 `release(n)` 在 `n` 为零、或大于检查时的 `Max - count` 时抛出 `riwo::invalid_argument`。二值信号量已有一个可用许可时再次调用 `release()` 会抛出 `riwo::runtime_error`。限时获取超时后返回 `false`。

## 执行和生命周期 {#execution-and-lifetime}

`acquire()` 与限时获取成员返回可等待对象。缺少许可时协程可以挂起；唤醒已入队等待者的操作会投递到其执行器。省略执行器的重载使用当前协程的执行器。存在未完成操作期间，需维持信号量和执行上下文的生命周期。需要限制等待时间时，使用 `try_acquire_for()` 或 `try_acquire_until()`，先检查返回的 `bool` 确认取得许可，再考虑释放。

## 相关文档 {#related}

- {{page:coro.example.semaphore}}
- {{page:coro.start-and-coordinate}}
- {{page:module.coro}}
