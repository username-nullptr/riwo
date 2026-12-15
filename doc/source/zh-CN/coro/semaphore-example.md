Coroutine 的 `semaphore` 示例将信号量初始化为两个许可，将六个协程任务同时执行的操作数限制为最多两个。

## 示例功能 <a name="what-it-does"></a>

每个任务等待 `slots.acquire()`，递增活动任务计数，输出进入信息，挂起 15 毫秒，然后释放许可。最后完成的任务输出观察到的最大并发数并停止事件循环。代码摘自 [`examples/coro/semaphore.cpp`](../../../../examples/coro/semaphore.cpp)：

<!-- snippet:coro.semaphore.limit-concurrency -->
[`examples/coro/semaphore.cpp`](../../../../examples/coro/semaphore.cpp)
<!-- /snippet -->

`riwo.example.coro.semaphore` target 链接 `riwo.coro` 和 [Core](../modules/core-index.md)，不接受参数。最大并发数不应超过初始许可数 2。

## 构建和运行 <a name="build-and-run"></a>

配置 Coroutine 示例并构建 semaphore target：

```sh
cmake -S . -B build-coro-semaphore -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-semaphore --config Release --target riwo.example.coro.semaphore --parallel
./build-coro-semaphore/output/examples/coro/semaphore
```

Windows 上运行 `build-coro-semaphore/output/examples/coro/semaphore.exe`。多配置生成器会在输出路径中加入 `Release`。共享库构建可能需要将对应的 `output/bin` 目录加入 `PATH`。

任务的进入顺序可能变化。最后会输出 `maximum concurrency = 2`，程序以状态码 0 退出。

## 跟踪控制流程 <a name="control-flow"></a>

程序将六个任务调度到一个初始许可数为 2 的信号量上。任务获取许可前不会递增 `active`，因此进入定时工作区的任务不会超过两个。每个任务递减计数并释放许可，然后记录完成数。六个任务全部完成后，最后一个任务输出最大并发数并调用 `riwo::exit()`。

[Coroutine 模块概览](../modules/coroutine-index.md) 介绍同步原语。
