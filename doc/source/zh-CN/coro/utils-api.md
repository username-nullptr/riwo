Coroutine 工具提供异步延时、等待标准 future 和线程完成，以及显式切换执行器的功能。

- [挂起指定时长](utils-api.md#sleep-for)
- [等待 future 或线程](utils-api.md#wait-future)
- [切换执行器](utils-api.md#goto-exec)
- [使用协程时长字面量](utils-api.md#literal-ms-integer)

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/coro/utils.h>` 并链接 Coroutine 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## 声明 <a name="declarations"></a>

### 延时 <a name="delays"></a>

### `sleep_for` <a name="sleep-for"></a>

<!-- signature:riwo.coro.sleep-for -->

使用指定执行器等待 `rtime`。完成 token 决定返回形式，默认使用 `use_awaitable`。

#### `sleep_for(rtime, token)` <a name="sleep-for-current"></a>

<!-- signature:riwo.coro.sleep-for-current -->

显式执行器重载通过 `exec` 调度计时器，其他重载使用当前协程执行器。默认完成令牌是 `use_awaitable`。也可以传入同步完成令牌或其他受支持的异步令牌，返回形式会遵循该令牌的规则。

### `sleep_until` <a name="sleep-until"></a>

<!-- signature:riwo.coro.sleep-until -->

等待至绝对时间点 `atime`，由传入的执行器调度计时器。

#### `sleep_until(atime, token)` <a name="sleep-until-current"></a>

<!-- signature:riwo.coro.sleep-until-current -->

等待指定时间点。显式执行器重载使用 `exec`；无执行器重载使用当前协程执行器。操作开始时，会将时间点转换为计时器使用的 steady clock 截止时间。

## 等待结果和线程 <a name="wait"></a>

### `wait(std::future)` <a name="wait-future"></a>

<!-- signature:riwo.coro.wait-future -->

协程会挂起，直到 future 就绪，然后返回 `future.get()` 的结果。`std::future<void>` 对应的 awaitable 完成时不返回值。`get()` 会消费 future 的共享状态，因此只能使用一次。等待完成前，future 必须保持有效。future 结果中的异常会通过 await 操作传递。

### `wait(thread_pool)` <a name="wait-pool"></a>

<!-- signature:riwo.coro.wait-pool -->

协程会挂起，直到线程池的阻塞式 `wait()` 操作完成。此操作不会代替调用方调用 `stop()`。如果线程池仍有工作使线程继续运行，协程会继续等待。等待完成前，线程池必须保持有效。

### `wait(thread)` 和 `wait(jthread)` <a name="wait-thread"></a>

<!-- signature:riwo.coro.wait-thread -->

协程挂起期间，在本地工作执行器上对借用的 `std::thread` 调用 `join()`。完成前须保持线程对象有效且可连接。

#### `wait(thread)` <a name="wait-jthread"></a>

<!-- signature:riwo.coro.wait-jthread -->

这些重载通过调用 `join()` 等待线程完成。它们不会向 `jthread` 请求停止。线程必须处于可 join 状态，并在等待完成前保持有效。对不可 join 的线程调用，或在被 join 的同一线程上调用，会通过 awaitable 报告 `std::system_error`。

## 切换执行器 <a name="executor-switching"></a>

### `goto_exec` <a name="goto-exec"></a>

<!-- signature:riwo.coro.goto-exec -->

将挂起的协程 post 到 `exec`，并返回切换前挂起协程所在的执行器。不带参数时，目标是 Riwo 默认执行器。如果后续工作要回到原执行器，可使用返回值。

### `goto_thread` <a name="goto-thread"></a>

<!-- signature:riwo.coro.goto-thread -->

为协程后续部分启动一个脱离管理的工作线程，并返回之前的执行器。此线程没有可供调用方 join 或取消的句柄。协程后续部分引用的数据必须保持有效；如果任务必须绑定到受管理的线程生命周期，请勿使用此操作。

## 错误令牌辅助函数 <a name="check-error"></a>

<!-- signature:riwo.coro.check-error -->

`check_error` 将错误码适配为受支持的异步完成令牌。使用 `use_awaitable` 时，若 `error` 已设置就抛出对应系统错误，成功时返回 `true`。使用 `redirect_error` 时，将错误存入令牌并返回 `false`。取消槽和 redirect-time 包装会递归解包。令牌必须是可修改的左值，因为辅助函数可能更新它。

## 时长字面量 <a name="duration-literals"></a>

导入 `riwo::coro::literals`，即可在协程表达式中使用后缀。每个字面量都会返回一个在指定延时后完成的 `awaitable<error_code>`。

### 整数字面量 <a name="integer-literals"></a>

#### 整数字面量 `_y` <a name="literal-y-integer"></a>

<!-- signature:riwo.coro.literal-y-integer -->

等待 `1_y` 可延迟 1 年。编译期会检查整数是否可用 `std::chrono::years` 表示。

#### 整数字面量 `_mon` <a name="literal-mon-integer"></a>

<!-- signature:riwo.coro.literal-mon-integer -->

等待 `1_mon` 可延迟 1 月。编译期会检查整数是否可用 `std::chrono::months` 表示。

#### 整数字面量 `_d` <a name="literal-d-integer"></a>

<!-- signature:riwo.coro.literal-d-integer -->

等待 `1_d` 可延迟 1 天。编译期会检查整数是否可用 `std::chrono::days` 表示。

#### 整数字面量 `_h` <a name="literal-h-integer"></a>

<!-- signature:riwo.coro.literal-h-integer -->

等待 `2_h` 可延迟 2 小时。编译期会检查整数是否可用 `std::chrono::hours` 表示。

#### 整数字面量 `_min` <a name="literal-min-integer"></a>

<!-- signature:riwo.coro.literal-min-integer -->

等待 `2_min` 可延迟 2 分钟。编译期会检查整数是否可用 `std::chrono::minutes` 表示。

#### 整数字面量 `_s` <a name="literal-s-integer"></a>

<!-- signature:riwo.coro.literal-s-integer -->

等待 `2_s` 可延迟 2 秒。编译期会检查整数是否可用 `std::chrono::seconds` 表示。

#### 整数字面量 `_ms` <a name="literal-ms-integer"></a>

<!-- signature:riwo.coro.literal-ms-integer -->

等待 `250_ms` 可延迟 250 毫秒。编译期会检查整数是否可用 `std::chrono::milliseconds` 表示。

#### 整数字面量 `_us` <a name="literal-us-integer"></a>

<!-- signature:riwo.coro.literal-us-integer -->

等待 `250_us` 可延迟 250 微秒。编译期会检查整数是否可用 `std::chrono::microseconds` 表示。

#### 整数字面量 `_ns` <a name="literal-ns-integer"></a>

<!-- signature:riwo.coro.literal-ns-integer -->

等待 `250_ns` 可延迟 250 纳秒。编译期会检查整数是否可用 `std::chrono::nanoseconds` 表示。

整数字面量在编译期解析，接受 C++ 数字分隔符和编译器支持的整数进制。数字无效或超出时长类型的表示范围时，编译失败。

### 浮点数字面量 <a name="floating-literals"></a>

#### 浮点字面量 `_y` <a name="literal-y-floating"></a>

<!-- signature:riwo.coro.literal-y-floating -->

等待 `0.5_y` 可按年表示小数时长。实参是以 `std::chrono::years` 为周期的 `long double` 数值。

#### 浮点字面量 `_mon` <a name="literal-mon-floating"></a>

<!-- signature:riwo.coro.literal-mon-floating -->

等待 `1.5_mon` 可按月表示小数时长。实参是以 `std::chrono::months` 为周期的 `long double` 数值。

#### 浮点字面量 `_d` <a name="literal-d-floating"></a>

<!-- signature:riwo.coro.literal-d-floating -->

等待 `0.5_d` 可按天表示小数时长。实参是以 `std::chrono::days` 为周期的 `long double` 数值。

#### 浮点字面量 `_h` <a name="literal-h-floating"></a>

<!-- signature:riwo.coro.literal-h-floating -->

等待 `1.5_h` 可按小时表示小数时长。实参是以 `std::chrono::hours` 为周期的 `long double` 数值。

#### 浮点字面量 `_min` <a name="literal-min-floating"></a>

<!-- signature:riwo.coro.literal-min-floating -->

等待 `0.5_min` 可按分钟表示小数时长。实参是以 `std::chrono::minutes` 为周期的 `long double` 数值。

#### 浮点字面量 `_s` <a name="literal-s-floating"></a>

<!-- signature:riwo.coro.literal-s-floating -->

等待 `0.5_s` 可按秒表示小数时长。实参是以 `std::chrono::seconds` 为周期的 `long double` 数值。

#### 浮点字面量 `_ms` <a name="literal-ms-floating"></a>

<!-- signature:riwo.coro.literal-ms-floating -->

等待 `1.5_ms` 可按毫秒表示小数时长。实参是以 `std::chrono::milliseconds` 为周期的 `long double` 数值。

#### 浮点字面量 `_us` <a name="literal-us-floating"></a>

<!-- signature:riwo.coro.literal-us-floating -->

等待 `1.5_us` 可按微秒表示小数时长。实参是以 `std::chrono::microseconds` 为周期的 `long double` 数值。

#### 浮点字面量 `_ns` <a name="literal-ns-floating"></a>

<!-- signature:riwo.coro.literal-ns-floating -->

浮点 `_ns` 形式接收 `long double` 类型的纳秒数，例如 `1.5_ns`。

浮点数形式可表示对应时长单位的小数数量。后缀分别对应 `std::chrono::years`、`months`、`days`、`hours`、`minutes`、`seconds`、`milliseconds`、`microseconds` 和 `nanoseconds`。

## 行为 <a name="behavior"></a>

[协程基础示例](basics-example.md) 在同一个协程中依次演示延时、等待 future 和切换线程。

包含 `<riwo/coro/utils.h>` 后，可通过不带限定符的名称使用 `asio::experimental::awaitable_operators` 中的运算符。这些运算符由当前配置的 Asio 提供方定义。

## 错误、取消和生命周期 <a name="errors"></a>

使用 `use_awaitable` 等待操作时，其错误行为遵循完成令牌的规则。`check_error` 可用于显式实现相同的处理。延时和执行器切换函数没有独立的取消参数。若操作支持，可以传入支持取消的完成令牌。

待处理的协程操作完成前，future、线程、执行器以及操作引用的对象都必须保持有效。`goto_thread()` 创建的线程没有 join 句柄，因此后续部分不能依赖必须通过 join 才能完成的清理操作。

## 相关文档 <a name="related"></a>

- [启动并协调协程](start-and-coordinate.md)
- [Coroutine 基础示例](basics-example.md)
- [mutex 与 unique_lock](mutex-api.md)
- [Coroutine 模块](../modules/coroutine-index.md)
