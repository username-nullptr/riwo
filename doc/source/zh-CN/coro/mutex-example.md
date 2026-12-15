Coroutine 的 `mutex` 示例使用协程互斥锁串行执行四个 worker。每个任务在获取锁后挂起一段时间，再输出分配给自己的值。

## 示例功能 <a name="what-it-does"></a>

每个协程通过 `riwo::coro::unique_lock` 获取 `riwo::coro::mutex`，递增共享计数器，持锁等待 10 毫秒，然后输出分配给该 worker 的值。最后一个完成的 worker 会停止事件循环。代码摘自 [`examples/coro/mutex.cpp`](../../../../examples/coro/mutex.cpp)：

<!-- snippet:coro.mutex.serialize-workers -->
[`examples/coro/mutex.cpp`](../../../../examples/coro/mutex.cpp)
<!-- /snippet -->

`riwo.example.coro.mutex` target 链接 `riwo.coro` 和 [Core](../modules/core-index.md)，不接受参数，每个 worker 输出一行。worker 的输出顺序可能变化，但分配到的值唯一且范围为 0 到 3。

## 构建和运行 <a name="build-and-run"></a>

配置 Coroutine 示例并构建 mutex target：

```sh
cmake -S . -B build-coro-mutex -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-mutex --config Release --target riwo.example.coro.mutex --parallel
./build-coro-mutex/output/examples/coro/mutex
```

Windows 上运行 `build-coro-mutex/output/examples/coro/mutex.exe`；Visual Studio 会加入 `Release` 目录。共享库构建时，将对应的 `output/bin` 目录加入 `PATH`。

程序会输出四行 `worker N observed M`，每个 `M` 只出现一次，并以状态码 0 退出。

## 跟踪控制流程 <a name="control-flow"></a>

`riwo::dispatch()` 启动四个协程任务。每个任务创建 unique lock，并异步等待加锁后再访问共享计数器。持锁期间会挂起 10 毫秒，因此其他 worker 需要等待。解锁后任务递增 `completed`。第四个任务完成时调用 `riwo::exit()`，随后 `riwo::exec()` 返回。

参阅 [Coroutine 模块概览](../modules/coroutine-index.md) 和[启动并协调协程教程](start-and-coordinate.md)。
