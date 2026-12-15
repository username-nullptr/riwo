Coroutine 的 `shared_mutex` 示例先以独占模式加锁并更新值，然后以共享模式加锁读取该值。

## 示例功能 <a name="what-it-does"></a>

一个协程创建 `riwo::coro::shared_unique_lock`，等待独占访问并写入 42。第二个协程等待 10 毫秒，获取共享锁并读取该值。示例摘录来自 [`examples/coro/shared_mutex.cpp`](../../../../examples/coro/shared_mutex.cpp)：

<!-- snippet:coro.shared-mutex.read-and-write -->
[`examples/coro/shared_mutex.cpp`](../../../../examples/coro/shared_mutex.cpp)
<!-- /snippet -->

`riwo.example.coro.shared_mutex` target 链接 `riwo.coro` 和 [Core](../modules/core-index.md)，不接受参数，输出 `Shared read: 42`，并以状态码 0 退出。

## 构建和运行 <a name="build-and-run"></a>

配置 Coroutine 示例并构建 shared-mutex target：

```sh
cmake -S . -B build-coro-shared-mutex -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-shared-mutex --config Release --target riwo.example.coro.shared_mutex --parallel
./build-coro-shared-mutex/output/examples/coro/shared_mutex
```

Windows 上运行 `build-coro-shared-mutex/output/examples/coro/shared_mutex.exe`。多配置生成器会将其放在 `output/examples/coro/Release/`。共享库构建时，将对应的 `output/bin` 加入 `PATH`。

读者会输出 `Shared read: 42`。读取协程调用 `riwo::exit()` 后，事件循环停止。

## 跟踪控制流程 <a name="control-flow"></a>

两个任务都由 Core 事件循环调度。写入任务等待独占 `lock()`，保存 42，并在协程返回时释放锁。读任务的延时让写入任务先运行，然后它等待 `lock_shared()`，输出该值并停止事件循环。示例演示两种加锁模式，不包含多个并发读者。

其他同步原语示例见 [Coroutine 模块概览](../modules/coroutine-index.md)。
