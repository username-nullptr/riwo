将基于回调的异步操作接入 Riwo 的完成令牌模型，或安排对象在其所属执行器上析构。本页介绍 `<riwo/core/execution.h>` 中用于这些任务的公开辅助接口。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/execution.h>` 并链接 Core。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 <a name="declarations"></a>

### 重复执行定时工作 <a name="start-timer"></a>

#### `start_timer(exec, duration, work, immediately)` <a name="start-timer-executor"></a>

<!-- signature:riwo.core.start-timer.executor -->

按指定间隔在给定执行器上重复调用 `work`。`immediately` 为 `true` 时，首次调用发生在第一次等待间隔之前。可调用对象可以接收计时器取消函数，以停止后续重复调用。

#### `start_timer(duration, work, immediately)` <a name="start-timer-default"></a>

<!-- signature:riwo.core.start-timer.default -->

使用默认上下文。当重复操作需要停止时，保留并调用返回的取消函数。

### 适配回调式异步工作 <a name="async-work"></a>

#### `basic_async_work<Exec, Args...>` <a name="basic-async-work"></a>

<!-- signature:riwo.core.basic-async-work -->

将接收 Asio 完成处理器的唤醒回调适配为基于令牌的操作。`Exec` 描述执行器类型，`Args...` 是完成参数。该类不可复制或移动。

#### `basic_async_work::handler_t` <a name="async-work-handler-type"></a>

<!-- signature:riwo.core.basic-async-work.handler-type -->

适配器使用的完成处理器类型。它是 Asio 实现类型，大多数应用应让 `handle()` 自动推导，而不必直接命名它。

#### `basic_async_work::basic_async_work()` <a name="async-work-constructor"></a>

<!-- signature:riwo.core.basic-async-work.constructor -->

构造无状态适配器。无需初始化每个实例独有的操作状态。

#### `basic_async_work::is_wake_up_v<T>` <a name="async-work-wake-up-trait"></a>

<!-- signature:riwo.core.basic-async-work.is-wake-up -->

编译期谓词，判断唤醒可调用对象是否接受受支持形式的完成处理器。

#### `basic_async_work::is_token_v<T>` <a name="async-work-token-trait"></a>

<!-- signature:riwo.core.basic-async-work.is-token -->

编译期谓词，判断完成令牌是否接受该操作的结果参数类型。

#### `basic_async_work::handle(exec, wake_up, token)` <a name="async-work-handle-executor"></a>

<!-- signature:riwo.core.basic-async-work.handle-executor -->

在显式执行器上启动适配器。唤醒回调以右值形式接收完成处理器，也可以同时接收 `asio::any_io_executor`。底层操作完成时应恰好调用一次完成处理器。

#### `basic_async_work::handle(wake_up, token)` <a name="async-work-handle"></a>

<!-- signature:riwo.core.basic-async-work.handle -->

使用完成处理器的关联执行器启动适配器。默认令牌为 `use_awaitable`，因此可在协程中 `co_await` 此重载。

#### `async_work<Args...>` <a name="async-work-alias"></a>

<!-- signature:riwo.core.async-work -->

使用 `asio::any_io_executor` 作为适配器执行器类型的便捷别名。

### 延迟销毁对象 <a name="delete-later"></a>

#### `delete_later(exec, obj)` <a name="delete-later-executor"></a>

<!-- signature:riwo.core.delete-later.executor -->

将 `delete obj` 排入给定执行器。调用后由该任务负责销毁对象，并确保执行器会继续运行以处理任务。

#### `delete_later(exec_context, obj)` <a name="delete-later-context"></a>

<!-- signature:riwo.core.delete-later.context -->

在给定执行上下文中排入销毁操作。排队的处理器执行前，对象必须保持有效。

#### `delete_later(obj)` <a name="delete-later-default"></a>

<!-- signature:riwo.core.delete-later -->

在默认上下文中排入销毁操作。此调用不会同步销毁对象。

### 定时器与回调的模板约束 <a name="async-work-constraints"></a>

#### `timer_work<Work>` <a name="timer-work"></a>

<!-- signature:riwo.core.timer-work -->

接受可调度的工作，或接受 `work_canceller_t` 参数的可调用对象。后一形式可在一次定时回调内部停止定时器。


#### `async_wake_up<Func, Handler>` <a name="async-wake-up"></a>

<!-- signature:riwo.core.async-wake-up -->

要求处理函数为右值引用。函数须能仅接收移入的处理函数，或同时接收该处理函数和一个 `asio::any_io_executor`。

## 行为 <a name="behavior"></a>

当库通过回调启动操作，并在稍后调用该回调传递完成值时，通常可用此适配器。回调应保留收到的处理器，并且只在操作达到规定的完成点后调用它。若操作可能失败，应把错误作为 `Args...` 中的参数，以便支持错误处理的令牌能够接收它。

## 错误与生命周期 <a name="errors"></a>

这些辅助接口不会为适配后的操作增加取消能力。取消应由唤醒操作实现，并通过完成处理器交付结果。`delete_later()` 会把裸指针存入排队任务，因此不能由其他路径销毁该对象，并且所选执行器或上下文必须比处理器存活更久。

## 相关文档 <a name="related"></a>

- [执行调度函数](execution-scheduling-api.md)
- [Core execution 如何调度任务](execution-model.md)
- [安排并停止 Core 任务](schedule-work.md)
