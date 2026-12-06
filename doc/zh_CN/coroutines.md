# 协程

[入门手册](README.md) · [English](../en/coroutines.md)

协程模块默认开启。引入 `<riwo/coro.h>` 并链接 `Riwo::coro`。`riwo::awaitable<T>` 将结果交给等待它的协程，或交给启动时选定的完成方式。

## 启动、挂起与取得结果

~~~mermaid
sequenceDiagram
    participant M as 应用
    participant E as io_context
    participant T as 协程
    M->>E: co_spawn 配合 use_future
    M->>E: run 驱动事件循环
    E->>T: 执行 compute
    T-->>E: 等定时器并挂起
    E->>T: 定时器就绪后恢复
    T-->>M: future 接收 42
~~~

以下程序打印 `42`。`co_spawn` 安排协程运行，`context.run()` 推进定时器和完成交付，`done.get()` 取得最终值或异常。

~~~cpp
#include <riwo/coro.h>
#include <iostream>

riwo::awaitable<int> compute()
{
    using namespace riwo::coro::literals;
    co_await 10_ms;
    co_return 42;
}

int main()
{
    asio::io_context context;
    auto done = asio::co_spawn(context, compute(), riwo::use_future);
    context.run();
    std::cout << done.get() << '\n';
}
~~~

使用 Riwo 默认运行时时，可用 `riwo::post` 提交 awaitable，通过 `riwo::exec()` 驱动，工作完成后调用 `riwo::exit()`。两种方式都要先安排协程并驱动执行器，再等待结果。

## 运行仓库里的基础示例

~~~sh
cmake --build build --config Release --target riwo.example.coro.basics
./build/output/examples/coro/basics
~~~

需要在[构建时启用示例](build.md)。程序演示延时，并输出 `Future result: 42` 和 `Moved to worker thread`。线程 ID 能看出后续代码在哪个线程恢复。 [示例源码](../../examples/coro/basics.cpp)

## 选择第一个同步原语

| 需求 | 从哪个接口开始 | 使用要点 |
| --- | --- | --- |
| 一次只有一个任务访问 | `coro::mutex` 和 `coro::unique_lock` | 等待 `lock.lock()`，由作用域释放已取得的锁。 |
| 多个读者或一个写者 | `coro::shared_mutex` | 读者使用共享操作，写者用独占操作。 |
| 固定数量的并发任务 | `coro::semaphore` | 成功获取许可后做工作，工作完成时归还。 |
| 等待共享状态变化 | `coro::condition_variable` | 持有谓词的互斥锁进入 `wait`，更新状态时也使用同一把锁。 |

保留同步对象和共享数据，直到等待者及已恢复的任务都完成。将异步接口接入协程时，先找到对应的 token 重载，支持时传入 `riwo::use_awaitable`。 [同步示例](../../examples/README.md#coroutines) · [进阶等待与超时](advanced/coroutines.md)
