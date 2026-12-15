`condition_variable` 可让协程等待共享状态发生变化。使用 `unique_lock` 保护状态，持有同一个互斥锁修改状态，并在每次唤醒后检查条件谓词。

- [使用谓词等待](condition-variable-api.md#condition-variable-wait-predicate)
- [通知一个或所有等待者](condition-variable-api.md#condition-variable-notify-one)
- [使用限时等待](condition-variable-api.md#condition-variable-wait-for-predicate)

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/coro/condition_variable.h>` 并链接 Coroutine 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## 声明 <a name="declarations"></a>

### `condition_variable` <a name="condition-variable"></a>

<!-- signature:riwo.coro.condition-variable -->

条件变量会保存等待者，直到通知或超时使等待完成。该类型不可复制或移动。

### 构造和析构 <a name="lifetime"></a>

#### 构造函数 <a name="condition-variable-construct"></a>

<!-- signature:riwo.coro.condition-variable.construct -->

构造等待队列为空的条件变量。

#### 析构函数 <a name="condition-variable-destroy"></a>

<!-- signature:riwo.coro.condition-variable.destroy -->

所有等待操作完成前，条件变量及锁所关联的互斥锁都必须保持有效。通知不会为未来的等待者保留许可。

### 不带谓词的 `wait` <a name="wait"></a>

#### `wait(lock)` <a name="condition-variable-wait"></a>

<!-- signature:riwo.coro.condition-variable.wait -->

使用当前协程的执行器。等待期间释放已持有的锁，收到通知后重新取得锁再返回。

#### `wait(exec, lock)` <a name="condition-variable-wait-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-on -->

等待操作会注册当前协程、释放 `lock`，并在恢复前重新获取该锁。带 `exec` 的重载使用指定调度器处理挂起操作。无执行器重载使用当前协程执行器。被唤醒只表示条件变量通知了等待者，不代表共享状态已经满足条件。始终在持锁时检查共享状态。

### 谓词 `wait` <a name="wait-predicate"></a>

#### `wait(lock, pred)` <a name="condition-variable-wait-predicate"></a>

<!-- signature:riwo.coro.condition-variable.wait-predicate -->

持锁检查 `pred`。条件为假时在当前协程的执行器上等待，重新取得锁后再次检查。

#### `wait(exec, lock, pred)` <a name="condition-variable-wait-predicate-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-predicate-on -->

谓词重载会重复等待，直到 `pred()` 返回 `true`。它在持锁时检查谓词，并处理谓词尚未满足时收到的通知。

### 通知 <a name="notify"></a>

#### `notify_one()` <a name="condition-variable-notify-one"></a>

<!-- signature:riwo.coro.condition-variable.notify-one -->

唤醒一个排队等待者，跳过已超时完成的等待者。被唤醒的等待者仍须重新取得锁。

#### `notify_all()` <a name="condition-variable-notify-all"></a>

<!-- signature:riwo.coro.condition-variable.notify-all -->

`notify_one()` 在有排队等待者时恢复其中一个。`notify_all()` 恢复调用时已经排队的等待者。没有等待者时，通知会被丢弃。通知操作不会替调用方获取关联互斥锁。

### 限时 `wait_for` <a name="wait-for"></a>

#### `wait_for(lock, rtime)` <a name="condition-variable-wait-for"></a>

<!-- signature:riwo.coro.condition-variable.wait-for -->

使用当前协程的执行器，在指定相对时长内等待通知。超时返回 `false`，两种结果都会在返回前重新取得锁。

#### `wait_for(lock, rtime, pred)` <a name="condition-variable-wait-for-predicate"></a>

<!-- signature:riwo.coro.condition-variable.wait-for-predicate -->

由相对时长计算一个固定截止时间。每次唤醒并重新持锁后检查 `pred`，结果表示谓词是否成立。

#### `wait_for(exec, lock, rtime)` <a name="condition-variable-wait-for-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-for-on -->

使用 `exec` 执行相对等待并重新取得锁。通知先到时返回 `true`，计时器先到期时返回 `false`。

#### `wait_for(exec, lock, rtime, pred)` <a name="condition-variable-wait-for-predicate-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-for-predicate-on -->

不带谓词的重载在收到通知时返回 `true`，超时时返回 `false`。谓词重载返回等待结束时谓词是否成立。带 `exec` 的重载使用指定调度器，其他重载使用当前协程执行器。

### 限时 `wait_until` <a name="wait-until"></a>

#### `wait_until(lock, atime)` <a name="condition-variable-wait-until"></a>

<!-- signature:riwo.coro.condition-variable.wait-until -->

使用当前协程的执行器等待通知，最久等到 `atime`。返回是否收到通知前会重新取得锁。

#### `wait_until(lock, atime, pred)` <a name="condition-variable-wait-until-predicate"></a>

<!-- signature:riwo.coro.condition-variable.wait-until-predicate -->

使用当前协程的执行器，在同一绝对截止时间前每次唤醒后重新检查 `pred`。超时后仍会在持锁状态下再检查一次。

#### `wait_until(exec, lock, atime)` <a name="condition-variable-wait-until-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-until-on -->

将 `atime` 转换为单调时钟截止时间，用 `exec` 执行限时等待并重新取得锁。返回值区分通知与超时。

#### `wait_until(exec, lock, atime, pred)` <a name="condition-variable-wait-until-predicate-on"></a>

<!-- signature:riwo.coro.condition-variable.wait-until-predicate-on -->

这些重载等待到绝对时间点。不带谓词时，返回值表示通知是否先于截止时间到达。带谓词时，返回值表示唤醒或超时后检查时谓词是否成立。显式执行器重载会通过 `exec` 调度操作。

## 行为 <a name="behavior"></a>

生产者持锁修改谓词状态，释放锁后再发送通知。消费者使用谓词重载：

<!-- snippet:coro.condition-variable.wait-and-notify -->
[`examples/coro/condition_variable.cpp`](../../../../examples/coro/condition_variable.cpp)
<!-- /snippet -->

## 错误与生命周期 <a name="errors"></a>

等待操作会暂时释放锁，并在返回前重新获取。调用方应传入关联有效互斥锁的锁对象，并在等待前持有该锁。仍有等待操作时销毁条件变量会使等待操作失效。该 API 不接收取消令牌。

## 相关文档 <a name="related"></a>

- [Coroutine 条件变量示例](condition-variable-example.md)
- [mutex 与 unique_lock](mutex-api.md)
- [shared_mutex 与 shared_lock](shared-mutex-api.md)
- [Coroutine 模块](../modules/coroutine-index.md)
