将回调和协程调度到 Riwo 默认事件循环或显式执行器上。兼容的工作可以立即运行时使用 `dispatch()`，需要排队时使用 `post()`，需要等待时限时使用定时重载。

- [进入或查询默认事件循环](execution-scheduling-api.md#io-context)
- [调度立即执行的工作](execution-scheduling-api.md#dispatch-default)
- [调度延迟工作](execution-scheduling-api.md#post-after-default)
- [在协程中休眠](execution-scheduling-api.md#sleep-for-default)

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/execution.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 <a name="declarations"></a>

这些函数位于 `riwo` 命名空间。默认重载使用 `io_context()`；接受执行器的重载会把工作提交给该执行器。

### 默认上下文与执行器 <a name="context"></a>

#### `io_context_t` <a name="io-context-type"></a>

<!-- signature:riwo.core.io-context-type -->

默认 Asio 上下文的类型。与要求上下文对象的 API 集成时，使用 `io_context()` 返回的引用。

#### `io_executor_t` <a name="io-executor-type"></a>

<!-- signature:riwo.core.io-executor-type -->

默认上下文的执行器类型。执行器可按值复制，传递给只需要调度能力而不需要上下文对象的 API。

#### `io_context()` <a name="io-context"></a>

<!-- signature:riwo.core.io-context -->

返回默认上下文的引用。它是进程共享状态，不要销毁它，也不要在 `riwo::exec()` 管理其生命周期时自行运行它。

#### `get_executor()` <a name="get-executor"></a>

<!-- signature:riwo.core.get-executor -->

按值返回默认上下文的执行器。API 接受执行器、且工作应属于默认事件循环时，可以显式传入它。

### 进入和查询事件循环 <a name="event-loops"></a>

#### `exec(io_context_t&)` <a name="exec-context"></a>

<!-- signature:riwo.core.exec-context -->

在调用线程上执行 `ioc.run()`。运行期间，`exec(ioc)` 持有 Asio 的 `executor_work_guard`，即使所有任务都已完成，事件循环也会继续等待新任务。要停止独立上下文的事件循环，请在回调中或从另一个线程调用 `ioc.stop()`。

该重载不会自动调用 `ioc.restart()`。如果 `ioc` 已停止，`exec(ioc)` 会立即返回。要复用该上下文，请等所有运行它的调用都返回后，再调用 `ioc.restart()`。该重载不改变 `is_run()` 报告的默认事件循环状态。

#### `exec_detach(io_context_t&)` <a name="exec-detach"></a>

<!-- signature:riwo.core.exec-detach -->

在分离线程中调用 [`exec(ioc)`](execution-scheduling-api.md#exec-context)。队列清空后，线程仍会等待新任务。`ioc.stop()` 发出停止请求后即返回，上下文必须保持有效，直到线程退出。需要确认线程已退出时，请自行创建线程运行 `exec(ioc)`，并调用 `join()` 等待它结束。

#### `is_run()` <a name="is-run"></a>

<!-- signature:riwo.core.is-run -->

报告默认 `exec()` 循环是否处于运行状态。它不报告独立传入的 `io_context_t` 是否正在运行。

### 调度与排队 <a name="dispatch-post"></a>

#### `dispatch(exec, work, token)` <a name="dispatch-executor"></a>

<!-- signature:riwo.core.dispatch.executor -->

把可调用对象或 awaitable 调度到 `exec`。当前执行上下文与该执行器兼容时，工作可能立即运行，否则进入队列。完成令牌决定结果以分离方式处理、通过 future 返回，还是通过异步处理器交付。

#### `dispatch(work, token)` <a name="dispatch-default"></a>

<!-- signature:riwo.core.dispatch.default -->

使用默认上下文。应用工作属于默认事件循环时使用此重载。若必须让出当前队列轮次并稍后执行，应使用 `post()`。

#### `post(exec, work, token)` <a name="post-executor"></a>

<!-- signature:riwo.core.post.executor -->

将工作排入 `exec` 的队列。即使调用方已经在该执行器的处理器中运行，工作仍会稍后执行。

#### `post(work, token)` <a name="post-default"></a>

<!-- signature:riwo.core.post.default -->

将工作排入默认上下文。其完成令牌与返回行为和 `dispatch()` 一致。

### 延迟调度 <a name="timed-post"></a>

#### `post(exec, duration, work)` <a name="post-after-executor"></a>

<!-- signature:riwo.core.post.after-executor -->

在相对时长之后将工作调度到 `exec`，并返回取消函数。非正时长转换为立即到期的计时器。

#### `post(duration, work)` <a name="post-after-default"></a>

<!-- signature:riwo.core.post.after-default -->

使用默认执行器。若可能需要在计时器到期前取消操作，应保存返回的 `work_canceller_t`。

#### `post(exec, time_point, work)` <a name="post-at-executor"></a>

<!-- signature:riwo.core.post.at-executor -->

在给定时钟时间点将工作调度到 `exec`，并返回取消函数。

#### `post(time_point, work)` <a name="post-at-default"></a>

<!-- signature:riwo.core.post.at-default -->

在绝对时间点通过默认执行器调度。应为该操作的期限选择合适的时钟类型。

#### `work_canceller_t` <a name="work-canceller-type"></a>

<!-- signature:riwo.core.work-canceller-type -->

定时 `post()` 和 `start_timer()` 返回的可调用取消句柄。调用它会请求取消计时器。若到期已经派发了工作，取消不能撤销已开始的工作。

### 等待一段时长或直到期限 <a name="sleep"></a>

#### `sleep_for(exec, duration, token)` <a name="sleep-for-executor"></a>

<!-- signature:riwo.core.sleep-for.executor -->

使用给定执行器等待相对时长。默认令牌为 `use_awaitable`，适合使用 `co_await`。

#### `sleep_for(duration, token)` <a name="sleep-for-default"></a>

<!-- signature:riwo.core.sleep-for.default -->

不传令牌时会阻塞调用线程。在协程中传入 `use_awaitable` 可挂起协程，也可以传入其他受支持的完成令牌执行异步等待。

#### `sleep_until(exec, time_point, token)` <a name="sleep-until-executor"></a>

<!-- signature:riwo.core.sleep-until.executor -->

使用给定执行器挂起，直到指定时间点。默认令牌为 `use_awaitable`。

#### `sleep_until(time_point, token)` <a name="sleep-until-default"></a>

<!-- signature:riwo.core.sleep-until.default -->

不传令牌时会阻塞调用线程直到期限。传入异步令牌可在不阻塞调用线程的情况下等待。

### 使用临时上下文执行工作 <a name="local-dispatch-overloads"></a>

#### `local_dispatch(exec, work, token)` <a name="local-dispatch-executor-token"></a>

<!-- signature:riwo.core.local-dispatch.executor-token -->

使用给定执行上下文临时运行工作。无需为进程启动长期事件循环时，可用它完成上下文上的工作。

#### `local_dispatch(exec, work)` <a name="local-dispatch-executor"></a>

<!-- signature:riwo.core.local-dispatch.executor -->

使用分离完成令牌以及给定上下文。工作完成前必须保持上下文有效。

#### `local_dispatch(work, token)` <a name="local-dispatch-token"></a>

<!-- signature:riwo.core.local-dispatch.token -->

同步完成时创建临时上下文；异步完成时在 Asio 系统执行器上调度，以免续体等待期间临时上下文提前销毁。

#### `local_dispatch(work)` <a name="local-dispatch"></a>

<!-- signature:riwo.core.local-dispatch -->

使用临时上下文和工作线程运行分离工作。结果已分离，异常不会作为结果值返回给调用方。

### 调度、休眠与默认执行器的模板约束 <a name="execution-constraints"></a>

#### `dispatch_work<Work>` <a name="dispatch-work"></a>

<!-- signature:riwo.core.dispatch-work -->

接受可无参调用的工作对象或 awaitable 对象。调度时会调用可调用对象；若其返回 awaitable，则继续等待它。


#### `dispatch_token<Token, Work>` <a name="dispatch-token"></a>

<!-- signature:riwo.core.dispatch-token -->

先检查 `Work` 是否满足 `dispatch_work`。工作结果为 void 时，完成签名只含 `std::exception_ptr`；否则还包含结果，若工作可等待则取等待后的值类型。


#### `sleep_opt_token<Token>` <a name="sleep-opt-token"></a>

<!-- signature:riwo.core.sleep-opt-token -->

匹配以 `riwo::error_code` 完成的休眠操作所需令牌。检查时会移除 cv 和引用限定符，并排除 deferred 令牌。


#### `co_sleep_opt_token<Token>` <a name="co-sleep-opt-token"></a>

<!-- signature:riwo.core.co-sleep-opt-token -->

在 `sleep_opt_token` 的基础上排除被判为同步的令牌，供协程休眠重载使用。


#### `is_match_def_exec<NativeExec>` <a name="match-default-executor-trait"></a>

<!-- signature:riwo.core.match-default-executor-trait -->

检查指定类型是否满足执行器 trait，并且能否用 `get_executor()` 的结果构造。


#### `is_match_def_exec<NativeExec>::value` <a name="match-default-executor-value"></a>

<!-- signature:riwo.core.match-default-executor-value -->

保存与默认执行器是否兼容的编译期检查结果。


#### `is_match_def_exec_v<NativeExec>` <a name="match-default-executor-v"></a>

<!-- signature:riwo.core.match-default-executor-v -->

提供 `is_match_def_exec<NativeExec>::value` 的变量模板。


#### `match_def_exec<NativeExec>` <a name="match-default-executor"></a>

<!-- signature:riwo.core.match-default-executor -->

同一检查的概念形式，可用于约束使用默认执行器的重载。

## 行为 <a name="behavior"></a>

下面的代码将回调排入默认上下文，然后在调用线程上运行该上下文：

```cpp
riwo::post([] {
	// 在默认事件循环中运行。
});
riwo::exec();
```

需要允许内联执行时使用 `dispatch()`，需要无条件排队时使用 `post()`。非 `void` 的同步工作可以选择 `riwo::use_future` 等完成令牌来取得 future。传入协程或返回 awaitable 的可调用对象时，应选择兼容的异步令牌，并保持执行器在操作完成前有效。

## 错误、取消与生命周期 <a name="errors"></a>

默认循环已经运行时再次调用 `exec()` 会抛出 `riwo::runtime_error`。处理器中的异常由执行机制传播，应在回调或异步完成路径中处理。定时 `post()` 返回的取消函数只影响尚未到期的计时器。分离重载 `exec_detach()` 持有给定上下文的引用，因此该上下文必须一直存活到线程结束。

## 相关文档 <a name="related"></a>

- [Core 如何调度任务](execution-model.md)
- [安排并停止 Core 任务](schedule-work.md)
- [Core 任务调度示例](execution.md)
- [Core 事件循环函数](execution-api.md)
