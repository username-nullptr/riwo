此示例使用 `riwo.example.coro.condition_variable`，通过带谓词的条件变量等待协调消费者协程和延迟执行的生产者。

## 示例的行为 <a name="what-it-does"></a>

消费者锁定 `riwo::coro::mutex`，并等待共享谓词 `ready` 变为 true。生产者等待 20 毫秒后获取同一把互斥锁，更新谓词、解锁并调用 `notify_one()`。消费者恢复后输出观察到的状态，并停止 Core 事件循环。

示例实现在 [`examples/coro/condition_variable.cpp`](../../../../examples/coro/condition_variable.cpp)。目标链接 `riwo.coro`，该组件依赖 [Core](../modules/core-index.md)。程序不接受命令行参数，会向标准输出写入一行确认消息。

下面的代码片段展示消费者的谓词等待和生产者的通知：

<!-- snippet:coro.condition-variable.wait-and-notify -->
[`examples/coro/condition_variable.cpp`](../../../../examples/coro/condition_variable.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

配置 Coroutine 和示例，然后构建指定目标：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.coro.condition_variable
./build/output/examples/coro/condition_variable
```

Windows 上运行 `build/output/examples/coro/condition_variable.exe`。使用多配置生成器时，可执行文件位于 `build/output/examples/coro/Release/`。如果 Riwo 构建为共享库，请将对应的 `build/output/bin` 目录加入 `PATH`。

程序会输出 `consumer observed ready = true`，并以状态码 0 退出。条件变量通知本身不能证明谓词已经满足，因此示例使用 `wait()` 的谓词重载在唤醒后重新检查状态。

## 跟踪控制流 <a name="control-flow"></a>

1. `riwo::dispatch()` 将两个协程 lambda 都安排到默认执行上下文。
2. 消费者获取协程互斥锁，并在 `changed.wait(lock, predicate)` 中挂起，直到 `ready` 为 true。
3. 生产者挂起 20 毫秒，获取同一把互斥锁，更新 `ready`，释放锁并通知一个等待者。
4. 消费者重新获取锁，确认谓词成立后输出结果并调用 `riwo::exit()`。随后 `riwo::exec()` 返回到 `main()`。

## 相关页面 <a name="related"></a>

- [Coroutine 模块](../modules/coroutine-index.md) 介绍 Coroutine 对 [Core](../modules/core-index.md) 的依赖及同步设施。
- [启动并协调协程](start-and-coordinate.md) 介绍协程启动、挂起和切换到工作线程。
- [按模块浏览示例](../examples/catalog.md) 列出 Coroutine 示例 target。
