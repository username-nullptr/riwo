多个读取者可并发访问共享状态、写入者需要独占访问时，使用 `shared_mutex`。`shared_lock` 管理共享所有权，`shared_unique_lock` 是用于独占所有权的别名。

- [独占和共享获取]({{api:riwo.coro.shared-mutex.lock}})
- [限时获取共享锁]({{api:riwo.coro.shared-mutex.try-lock-shared-for}})
- [使用 `shared_lock` 管理共享所有权]({{api:riwo.coro.shared-lock}})

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/coro/shared_mutex.h>` 并链接 Coroutine 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## 声明 {#declarations}

### `shared_mutex` {#shared-mutex}

{{signature:riwo.coro.shared-mutex}}

异步读写互斥锁。独占所有权允许一个写入者访问，共享所有权允许多个读取者访问。该类型不可复制或移动。

### 底层句柄和生命周期 {#native-handle}

#### `native_handle_t` {#shared-mutex-native-handle-type}

{{signature:riwo.coro.shared-mutex.native-handle-type}}

底层协程 `mutex` 的别名，用作 `native_handle()` 的返回引用类型。

#### 构造函数 {#shared-mutex-construct}

{{signature:riwo.coro.shared-mutex.construct}}

构造初始没有读者或写者持有的共享互斥量。

#### 析构函数 {#shared-mutex-destroy}

{{signature:riwo.coro.shared-mutex.destroy}}

底层句柄类型为 `mutex`。所有读取、写入持有者及等待中的获取操作完成后，才能销毁共享互斥锁。

### 独占访问 {#exclusive}

#### `lock(exec)` {#shared-mutex-lock}

{{signature:riwo.coro.shared-mutex.lock}}

使用 `exec` 等待独占所有权。写入操作完成后使用 `unlock()` 释放。

#### `lock()` {#shared-mutex-lock-current}

{{signature:riwo.coro.shared-mutex.lock-current}}

使用当前协程的执行器等待独占所有权。

#### `try_lock()` {#shared-mutex-try-lock}

{{signature:riwo.coro.shared-mutex.try-lock}}

直接尝试取得独占所有权，不挂起调用方。已有读者或写者持有互斥量时无法立即取得。

#### `unlock()` {#shared-mutex-unlock}

{{signature:riwo.coro.shared-mutex.unlock}}

`lock` 重载异步等待独占访问。带 `exec` 的重载使用指定执行器调度挂起操作，无参数重载使用当前协程执行器。`try_lock()` 返回是否立即获取，`unlock()` 释放独占所有权。

### 共享访问 {#shared}

#### `lock_shared(exec)` {#shared-mutex-lock-shared}

{{signature:riwo.coro.shared-mutex.lock-shared}}

使用 `exec` 等待共享所有权。读者可以加入已有读者，并须使用 `unlock_shared()` 释放自己的共享锁。

#### `lock_shared()` {#shared-mutex-lock-shared-current}

{{signature:riwo.coro.shared-mutex.lock-shared-current}}

使用当前协程的执行器等待共享所有权。

#### `try_lock_shared()` {#shared-mutex-try-lock-shared}

{{signature:riwo.coro.shared-mutex.try-lock-shared}}

立即尝试取得共享所有权。读者入口或底层互斥量无法立即取得时返回 `false`。

#### `unlock_shared()` {#shared-mutex-unlock-shared}

{{signature:riwo.coro.shared-mutex.unlock-shared}}

共享获取会等待，直到加入现有读取者组或开始新的读取者组。多个共享持有者可以共存。活动共享持有者释放锁前，写入者无法获取互斥锁。`try_lock_shared()` 不会挂起。

### 限时独占访问 {#timed-exclusive}

#### `try_lock_for(exec, timeout)` {#shared-mutex-try-lock-for}

{{signature:riwo.coro.shared-mutex.try-lock-for}}

使用 `exec` 尝试取得独占所有权，最多等待 `timeout`。返回 `true` 表示已取得锁。

#### `try_lock_for(timeout)` {#shared-mutex-try-lock-for-current}

{{signature:riwo.coro.shared-mutex.try-lock-for-current}}

使用当前协程的执行器限时尝试取得独占所有权。等待超时返回 `false`。

#### `try_lock_until(exec, timeout)` {#shared-mutex-try-lock-until}

{{signature:riwo.coro.shared-mutex.try-lock-until}}

使用 `exec` 尝试取得独占所有权，最久等到绝对截止时间。截止时间已过时仍会立即尝试一次。

#### `try_lock_until(timeout)` {#shared-mutex-try-lock-until-current}

{{signature:riwo.coro.shared-mutex.try-lock-until-current}}

这些重载等待独占所有权，时长或截止时间到期时返回 `false`。显式执行器重载使用传入执行器，其他重载使用当前协程执行器。

### 限时共享访问 {#timed-shared}

#### `try_lock_shared_for(exec, timeout)` {#shared-mutex-try-lock-shared-for}

{{signature:riwo.coro.shared-mutex.try-lock-shared-for}}

使用 `exec` 尝试取得共享所有权，最多等待 `timeout`。返回 `true` 表示已取得锁。

#### `try_lock_shared_for(timeout)` {#shared-mutex-try-lock-shared-for-current}

{{signature:riwo.coro.shared-mutex.try-lock-shared-for-current}}

使用当前协程的执行器限时尝试取得共享所有权。等待超时返回 `false`。

#### `try_lock_shared_until(exec, timeout)` {#shared-mutex-try-lock-shared-until}

{{signature:riwo.coro.shared-mutex.try-lock-shared-until}}

使用 `exec` 尝试取得共享所有权，最久等到绝对截止时间。截止时间已过时仍会立即尝试一次。

#### `try_lock_shared_until(timeout)` {#shared-mutex-try-lock-shared-until-current}

{{signature:riwo.coro.shared-mutex.try-lock-shared-until-current}}

这些重载等待加入或开始读取者组。获取共享所有权后返回 `true`，超时时返回 `false`。操作开始时，会将时间点转换为 steady clock 截止时间。

### 状态查询 {#state}

#### `is_locked()` {#shared-mutex-is-locked}

{{signature:riwo.coro.shared-mutex.is-locked}}

查询底层锁状态。一个写者或一组读者都可能持有锁，查询本身不会取得锁。

#### `native_handle()` {#shared-mutex-native-handle}

{{signature:riwo.coro.shared-mutex.native-handle}}

`is_locked()` 返回底层独占互斥锁的状态。实现会在读取者组活动期间持有该互斥锁，因此即使当前只有共享读取者，此函数也可能返回 `true`。它是状态快照，不是读取者计数。

### `shared_lock` {#shared-lock}

{{signature:riwo.coro.shared-lock}}

管理读者共享所有权的仅可移动 RAII 守卫。用 `shared_mutex` 构造后，再调用加锁接口取得共享锁。

#### `mutex_t` {#shared-lock-mutex-type}

{{signature:riwo.coro.shared-lock.mutex-type}}

表示守卫所借用的互斥量类型 `shared_mutex`。

#### 构造函数 {#shared-lock-construct}

{{signature:riwo.coro.shared-lock.construct}}

构造时会关联共享互斥锁，但不会获取锁。被引用的互斥锁必须比锁对象活得更久。

### 移动和释放 {#shared-lock-lifetime}

#### 析构函数 {#shared-lock-destroy}

{{signature:riwo.coro.shared-lock.destroy}}

守卫持有共享锁时释放它。关联互斥量须在守卫析构前保持有效。

#### `shared_lock(other)` {#shared-lock-move-construct}

{{signature:riwo.coro.shared-lock.move-construct}}

转移关联互斥量及已有的共享所有权。移动后的源守卫处于未绑定状态。

#### `operator=(other)` {#shared-lock-move-assign}

{{signature:riwo.coro.shared-lock.move-assign}}

对象析构时会释放仍持有的共享所有权。移动操作会转移指针和所有权状态。移动赋值会先释放目标对象当前持有的共享所有权，再接管源对象状态。

### `shared_lock` 操作 {#shared-lock-operations}

#### `lock_shared(exec)` {#shared-lock-lock-shared}

{{signature:riwo.coro.shared-lock.lock-shared}}

使用 `exec` 为当前守卫等待共享所有权。取得锁后会更新守卫的持有状态。

#### `lock_shared()` {#shared-lock-lock-shared-current}

{{signature:riwo.coro.shared-lock.lock-shared-current}}

使用当前协程的执行器，并在取得共享锁后记录守卫的持有状态。

#### `try_lock_shared()` {#shared-lock-try-lock-shared}

{{signature:riwo.coro.shared-lock.try-lock-shared}}

无需等待即可尝试取得共享所有权。已持有锁时返回 `true`，未绑定互斥量时返回 `false`。

#### `unlock_shared()` {#shared-lock-unlock-shared}

{{signature:riwo.coro.shared-lock.unlock-shared}}

异步重载获取共享所有权。对象已经持有共享所有权时调用 `lock_shared()` 不会重复获取。对象为空或已移动时，`lock_shared()` 也会直接完成而不获取任何锁，因此需要确认成功持有时应检查 `is_locked()`。`try_lock_shared()` 在对象为空时返回 `false`，已持锁时返回 `true`。`unlock_shared()` 在对象未持锁时不执行操作。

### `shared_lock` 限时操作 {#shared-lock-timed}

#### `try_lock_shared_for(exec, timeout)` {#shared-lock-try-lock-shared-for}

{{signature:riwo.coro.shared-lock.try-lock-shared-for}}

使用 `exec` 尝试取得共享所有权，最多等待 `timeout`。返回 `true` 表示已取得锁。守卫已持有锁时立即成功。

#### `try_lock_shared_for(timeout)` {#shared-lock-try-lock-shared-for-current}

{{signature:riwo.coro.shared-lock.try-lock-shared-for-current}}

使用当前协程的执行器限时尝试取得共享所有权。等待超时返回 `false`。

#### `try_lock_shared_until(exec, timeout)` {#shared-lock-try-lock-shared-until}

{{signature:riwo.coro.shared-lock.try-lock-shared-until}}

使用 `exec` 尝试取得共享所有权，最久等到绝对截止时间。截止时间已过时仍会立即尝试一次。

#### `try_lock_shared_until(timeout)` {#shared-lock-try-lock-shared-until-current}

{{signature:riwo.coro.shared-lock.try-lock-shared-until-current}}

没有关联互斥锁或等待超时时，限时获取返回 `false`。对象已持有共享所有权时立即返回 `true`。

### `shared_lock` 状态和别名 {#shared-lock-state}

#### `is_locked()` {#shared-lock-is-locked}

{{signature:riwo.coro.shared-lock.is-locked}}

判断当前守卫是否持有一份共享锁。

#### `mutex()` {#shared-lock-mutex}

{{signature:riwo.coro.shared-lock.mutex}}

返回指向关联互斥量的非拥有指针。移动后的源守卫返回 `nullptr`。

#### `shared_unique_lock` {#shared-unique-lock}

{{signature:riwo.coro.shared-unique-lock}}

`is_locked()` 报告此锁对象是否跟踪共享所有权。`mutex()` 返回关联的非拥有指针；对象移动后返回空指针。作用域需要独占访问时，可通过 RAII 锁包装器使用 `shared_unique_lock`。

## 行为 {#behavior}

根据每次访问选择所有权模式。读取者持有 `shared_lock`，写入者持有 `shared_unique_lock`：

{{snippet:coro.shared-mutex.read-and-write}}

## 错误与生命周期 {#errors}

加锁操作不接收取消令牌。销毁互斥锁前，等待所有挂起的获取操作完成并释放所有持有者。限时调用以 `false` 表示失败，普通 `lock` 调用完成时不返回值。每个持有者必须释放自己获取的访问模式。

## 相关文档 {#related}

- {{page:coro.example.shared-mutex}}
- {{page:api.coro.mutex}}
- {{page:api.coro.condition-variable}}
- {{page:module.coro}}
