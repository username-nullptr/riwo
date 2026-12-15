Coroutine 的 `basics` 示例会启动 awaitable、等待标准 future、切换到工作线程，并停止 Core 事件循环。

## 示例功能 <a name="what-it-does"></a>

程序通过 `riwo::dispatch()` 调度协程，挂起 20 毫秒，等待异步结果 42，然后切换到工作线程恢复执行。代码摘自 [`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp)：

<!-- snippet:coro.basics.await-and-resume -->
[`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp)
<!-- /snippet -->

`riwo.example.coro.basics` target 链接 `riwo.coro` 和 [Core](../modules/core-index.md)，不接受参数。输出包含结果和线程 ID，随后示例以状态码 0 退出。

## 构建和运行 <a name="build-and-run"></a>

配置 Coroutine 示例并构建 target：

```sh
cmake -S . -B build-coro-basics -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-basics --config Release --target riwo.example.coro.basics --parallel
./build-coro-basics/output/examples/coro/basics
```

Windows 上运行 `build-coro-basics/output/examples/coro/basics.exe`。多配置生成器会在路径中加入 `Release`。共享库构建可能需要将对应的 `output/bin` 目录加入 `PATH`。

预期输出包含 `Future result: 42` 和 `Moved to worker thread`。线程标识和输出顺序取决于调度。

## 跟踪控制流程 <a name="control-flow"></a>

协程首先等待 Riwo 的 duration literal。随后使用 `riwo::coro::wait()` 适配 `std::future`，并在 future 完成后输出结果。`goto_thread()` 让协程切换到工作线程恢复执行。完成后协程调用 `riwo::exit()`，使 `main()` 中的 `riwo::exec()` 返回。

[Coroutine 模块概览](../modules/coroutine-index.md) 链接同步原语示例和逐步[协程教程](start-and-coordinate.md)。
