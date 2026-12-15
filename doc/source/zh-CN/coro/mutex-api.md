协程需要串行访问共享状态时使用 `mutex`。将它与 `unique_lock` 配合使用，使锁所有权有明确的作用域，并在正常退出作用域时释放。

- [加锁和解锁](mutex-api.md#mutex-lock)
- [限时获取](mutex-api.md#mutex-try-lock-for)
- [使用 `unique_lock` 管理所有权](mutex-api.md#unique-lock)

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/coro/mutex.h>` 并链接 Coroutine 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## 声明 <a name="declarations"></a>

### `mutex` <a name="mutex"></a>

<!-- signature:riwo.coro.mutex -->

异步互斥原语。发生竞争时，协程会在等待期间挂起，让执行器继续处理其他工作。`mutex` 不可复制或移动。

### `native_handle_t` <a name="native-handle-type"></a>

#### `native_handle_t` <a name="mutex-native-handle-type"></a>

<!-- signature:riwo.coro.mutex.native-handle-type -->

公开的底层状态是一个原子标志。`native_handle()` 返回该状态的可变引用。直接修改它会绕过互斥锁的等待队列并破坏锁协议。

### 构造和析构 <a name="lifetime"></a>

#### 构造函数 <a name="mutex-construct"></a>

<!-- signature:riwo.coro.mutex.construct -->

构造初始未加锁的协程互斥量。

#### 析构函数 <a name="mutex-destroy"></a>

<!-- signature:riwo.coro.mutex.destroy -->

所有持有者和等待中的加锁操作完成后，才能销毁互斥锁。若仍有操作使用互斥锁就销毁，会使它们引用的操作状态失效。

### `lock` <a name="lock"></a>

#### `lock(exec)` <a name="mutex-lock"></a>

<!-- signature:riwo.coro.mutex.lock -->

取得独占所有权。互斥量已被持有时，挂起调用方并使用 `exec` 等待。

#### `lock()` <a name="mutex-lock-current"></a>

<!-- signature:riwo.coro.mutex.lock-current -->

两个重载都异步获取独占所有权，完成时不返回值。显式执行器重载通过 `exec` 调度挂起操作；无参数重载使用当前协程执行器。

### `try_lock` 和 `unlock` <a name="try-lock"></a>

#### `try_lock()` <a name="mutex-try-lock"></a>

<!-- signature:riwo.coro.mutex.try-lock -->

立即尝试取得独占所有权。互斥量已被持有时直接返回 `false`，不加入等待队列。

#### `unlock()` <a name="mutex-unlock"></a>

<!-- signature:riwo.coro.mutex.unlock -->

`try_lock()` 不会挂起。只有立即获取互斥锁时才返回 `true`。仅在已获取锁时调用 `unlock()`。

### 限时获取 <a name="timed"></a>

#### `try_lock_for(exec, timeout)` <a name="mutex-try-lock-for"></a>

<!-- signature:riwo.coro.mutex.try-lock-for -->

使用 `exec` 尝试取得独占所有权，最多等待 `timeout`。返回 `true` 表示已取得锁。

#### `try_lock_for(timeout)` <a name="mutex-try-lock-for-current"></a>

<!-- signature:riwo.coro.mutex.try-lock-for-current -->

使用当前协程的执行器限时尝试取得独占所有权。等待超时返回 `false`。

#### `try_lock_until(exec, timeout)` <a name="mutex-try-lock-until"></a>

<!-- signature:riwo.coro.mutex.try-lock-until -->

使用 `exec` 尝试取得独占所有权，最久等到绝对截止时间。截止时间已过时仍会立即尝试一次。

#### `try_lock_until(timeout)` <a name="mutex-try-lock-until-current"></a>

<!-- signature:riwo.coro.mutex.try-lock-until-current -->

带 `exec` 的重载通过指定执行器恢复协程，其他重载使用当前协程执行器。成功获取时返回 `true`，在时长或截止时间到期前未能获取时返回 `false`。操作开始时，会将时间点转换为 steady clock 截止时间。

### 状态访问 <a name="state"></a>

#### `is_locked()` <a name="mutex-is-locked"></a>

<!-- signature:riwo.coro.mutex.is-locked -->

读取互斥量是否已被持有。该结果仅表示查询时的状态，不会取得锁。

#### `native_handle()` <a name="mutex-native-handle"></a>

<!-- signature:riwo.coro.mutex.native-handle -->

`is_locked()` 返回某一时刻的状态快照。调用返回后，状态可能立即改变。

### `unique_lock` <a name="unique-lock"></a>

<!-- signature:riwo.coro.unique-lock -->

管理协程互斥量独占所有权的仅可移动守卫。析构时释放其持有的互斥量。

#### `mutex_t` <a name="unique-lock-mutex-type"></a>

<!-- signature:riwo.coro.unique-lock.mutex-type -->

表示守卫可绑定的 `Mutex` 类型。

#### 构造函数 <a name="unique-lock-construct"></a>

<!-- signature:riwo.coro.unique-lock.construct -->

`unique_lock<Mutex>` 保存互斥锁指针，并跟踪自身是否持有锁。构造只记录互斥锁，不会获取锁。被引用的互斥锁必须比锁对象活得更久。

### 移动和释放 <a name="unique-lock-lifetime"></a>

#### 析构函数 <a name="unique-lock-destroy"></a>

<!-- signature:riwo.coro.unique-lock.destroy -->

守卫仍持有互斥量时解锁。互斥量必须在守卫析构前保持有效。

#### `unique_lock(other)` <a name="unique-lock-move-construct"></a>

<!-- signature:riwo.coro.unique-lock.move-construct -->

转移互斥量指针和已有的独占所有权。移动后的源守卫处于未绑定状态。

#### `operator=(other)` <a name="unique-lock-move-assign"></a>

<!-- signature:riwo.coro.unique-lock.move-assign -->

析构函数仅在对象持有锁时解锁。移动构造和移动赋值会转移互斥锁指针和所有权标志，并将源对象置空。移动赋值前会先释放目标对象当前持有的锁。

### `unique_lock::lock`、`try_lock` 和 `unlock` <a name="unique-lock-operations"></a>

#### `lock(exec)` <a name="unique-lock-lock"></a>

<!-- signature:riwo.coro.unique-lock.lock -->

使用 `exec` 为已绑定守卫取得独占所有权。守卫已持有锁时立即完成。

#### `lock()` <a name="unique-lock-lock-current"></a>

<!-- signature:riwo.coro.unique-lock.lock-current -->

使用当前协程的执行器取得独占所有权，并在守卫中记录。

#### `try_lock()` <a name="unique-lock-try-lock"></a>

<!-- signature:riwo.coro.unique-lock.try-lock -->

立即尝试取得锁并在守卫中记录结果。已持有锁时返回 `true`，未绑定互斥量时返回 `false`。

#### `unlock()` <a name="unique-lock-unlock"></a>

<!-- signature:riwo.coro.unique-lock.unlock -->

异步重载通过关联的互斥锁获取锁。对象已经持锁时调用 `lock()` 会完成而不会再次获取。对象为空或已移动时，`lock()` 也会直接完成而不获取任何锁，因此需要确认成功持有时应检查 `is_locked()`。`try_lock()` 在对象为空时返回 `false`，已持锁时返回 `true`。`unlock()` 在对象为空或未持锁时不执行操作。

### `unique_lock` 限时获取 <a name="unique-lock-timed"></a>

#### `try_lock_for(exec, timeout)` <a name="unique-lock-try-lock-for"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-for -->

使用 `exec` 尝试取得独占所有权，最多等待 `timeout`。返回 `true` 表示已取得锁。守卫已持有锁时立即成功。

#### `try_lock_for(timeout)` <a name="unique-lock-try-lock-for-current"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-for-current -->

使用当前协程的执行器限时尝试取得独占所有权。等待超时返回 `false`。

#### `try_lock_until(exec, timeout)` <a name="unique-lock-try-lock-until"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-until -->

使用 `exec` 尝试取得独占所有权，最久等到绝对截止时间。截止时间已过时仍会立即尝试一次。

#### `try_lock_until(timeout)` <a name="unique-lock-try-lock-until-current"></a>

<!-- signature:riwo.coro.unique-lock.try-lock-until-current -->

没有关联互斥锁或等待超时时，限时获取返回 `false`。对象已持锁时立即返回 `true`，否则结果与底层互斥锁操作一致。

### `unique_lock` 状态 <a name="unique-lock-state"></a>

#### `is_locked()` <a name="unique-lock-is-locked"></a>

<!-- signature:riwo.coro.unique-lock.is-locked -->

判断当前守卫是否持有独占锁。结果不反映其他守卫持有的锁。

#### `mutex()` <a name="unique-lock-mutex"></a>

<!-- signature:riwo.coro.unique-lock.mutex -->

`is_locked()` 报告此锁对象跟踪的所有权。`mutex()` 返回构造时传入的非拥有指针；对象移动后返回空指针。

## 行为 <a name="behavior"></a>

常见模式是构造锁、等待获取、访问受保护状态，然后让锁随作用域结束：

<!-- snippet:coro.mutex.serialize-workers -->
[`examples/coro/mutex.cpp`](../../../../examples/coro/mutex.cpp)
<!-- /snippet -->

## 错误与生命周期 <a name="errors"></a>

互斥锁操作不接收取消令牌。销毁互斥锁前，必须等待挂起的加锁操作完成。限时操作以 `false` 表示超时；普通加锁操作完成时不返回值。未持有锁时调用 `unlock()` 会违反同步协议。

## 相关文档 <a name="related"></a>

- [Coroutine 互斥锁示例](mutex-example.md)
- [shared_mutex 与 shared_lock](shared-mutex-api.md)
- [condition_variable 及其成员](condition-variable-api.md)
- [Coroutine 模块](../modules/coroutine-index.md)
