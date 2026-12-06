# 执行器、操作完成与关闭

[进阶手册](README.md) · [English](../../en/advanced/io-model.md)

## 按状态归属选择执行器

| 状态归属 | 适用场景 | 操作规则 |
| --- | --- | --- |
| Riwo 默认上下文 | 简单程序需要一个进程级循环 | 通过 `riwo::post` 或 `dispatch` 调度，用 `exec()` 驱动，业务收尾后调用 `exit(code)`。 |
| 应用自有 `io_context` | 服务需要管理线程或隔离工作 | 有操作或完成待处理时继续驱动上下文。需要跨空闲期保持循环运行时，持有 work guard。 |
| 多线程上下文的 strand | 多个处理器访问同一份状态 | 在所属 strand 构造并发起有状态 I/O，让回调、取消和关闭也经同一路径完成。 |
| 工作线程池 | 文件、外部调用或计算可能阻塞 | 将拥有的数据移入任务，结果投回后再修改 I/O 执行器独占的状态。 |

绑定最终处理器的关联执行器，只约束该处理器的执行位置。来自其他线程的调用也要投递到状态归属的 strand。使用多个上下文时要持续驱动相关上下文，并为跨上下文依赖保留完成路径。

## 按错误处理方式选择 token

| 调用方式 | 调用方得到 | 错误处理 |
| --- | --- | --- |
| 同步重载 | 返回前取得结果或完成 | 检查传入的错误码或捕获约定异常。避免在 strand 内同步等待依赖同一 strand 的工作。 |
| `use_awaitable` 或 `use_future` | 协程结果或 future | 完成错误通常转换为异常。支持时可用 `as_tuple` 或 `as_expected` 显式处理。在允许阻塞的位置读取 future。 |
| 回调 | 公开完成签名中的结果 | 保留回调所用状态直到交付，核对执行器、分配器和取消槽的关联方式。 |
| `deferred` 或 `detached` | 延迟发起或忽略结果 | 借用对象须从实际发起一直有效到完成。使用 detached 时按需通过应用状态跟踪任务寿命和结果。 |

从各操作的重载判断超时适配和关联取消槽是否可用。取消请求会与成功 I/O 或已发生的副作用竞争。关闭期间也要检查实际完成结果，并结合对应层的语义解释，例如 HTTP 响应或 Msgbus 发布回执。 [Core 操作实现](../detail/core.md)

## 为多步等待共用时限

支持 `redirect_time` 的操作可以把超时与完成 token 一起传入。目录监视示例在运行中的上下文使用 `watcher.wait(riwo::redirect_time(riwo::use_future, 2s))`。一项业务分多步执行时，可由调用方维护同一个截止时间，每步开始前重新计算剩余时长。预算用完可直接返回超时。目录监视的相对时长为零表示无限等待。每步都套用原始时长，会让总等待可能超过预期。

API 支持单项操作的取消槽时，可以给该操作绑定取消槽。例如异步 INI 加载支持 `asio::bind_cancellation_slot`，目录监视器则提供 `watcher.cancel()`。超时或取消可与正常完成竞争。复用对象或公布业务结果前，先观察实际完成结果。

[目录监视示例](../../../examples/system/directory_watcher.cpp) · [异步 INI 流程](toolkit.md#重新加载与保存-ini)

## 在所属执行器取消并处理完成

以下程序使用 `Riwo::core`。两个线程可以驱动同一个上下文，定时器设置、取消和完成都在所属 strand 执行。函数结束前会打印 `cancelled`。

~~~cpp
#include <riwo/core/execution.h>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    using namespace std::chrono_literals;

    asio::io_context loop;
    auto owner = asio::make_strand(loop);
    asio::steady_timer timer(owner);

    asio::post(owner, [&] {
        timer.expires_after(1h);
        timer.async_wait(asio::bind_executor(owner, [](riwo::error_code error) {
            if (error == asio::error::operation_aborted)
                std::cout << "cancelled\n";
        }));
        asio::post(owner, [&] { timer.cancel(); });
    });

    std::jthread worker([&] { loop.run(); });
    loop.run();
    worker.join();
}
~~~

服务通常同时维护多个在途操作，可以按以下顺序统一收尾。

1. 将关闭投递到所属执行器，停止接纳新工作。
2. 取消定时器和等待，按需执行协议关闭。先阻止接入新连接，再关闭已有会话。
3. 等待结果处理器执行。此期间保留缓冲区、协议对象、工作任务状态及相关执行器。
4. 最后一个必需的完成交付后，释放依赖对象和 work guard，等待上下文退出并 join 线程。只有应用能放弃尚在排队的工作时，才使用强制停止。

~~~mermaid
sequenceDiagram
    participant A as 服务所有者
    participant S as 状态 strand
    participant I as 在途 I/O
    A->>S: 开始关闭
    S->>I: 取消并继续驱动
    I-->>S: 操作最终完成
    S-->>A: 释放资源并停止
~~~

## 定位卡住的操作

| 现象 | 优先检查 |
| --- | --- |
| 已经发起操作但未收到完成 | I/O 和完成执行器是否都在运行，跨空闲期所需的 work guard 是否仍在。 |
| 关闭卡在回调中 | 是否同步等待了同一个 strand 上的工作，或等待了已经停止的工作线程。 |
| 完成处理器访问已销毁数据 | 单独追踪所有权。捕获的 view、引用和指针在取消期间仍可能被借用。 |
| 有操作在途时新的操作失败 | 对照对象可重叠的操作。WebSocket 的读操作共用一个槽位。HTTP 正文和 Msgbus 回调各有完成边界。 |

[Core 执行示例](../../../examples/core/execution.cpp) · [协程所有权](coroutines.md) · [HTTP 正文寿命](http.md) · [WebSocket 生命周期](websocket.md) · [Msgbus 端点生命周期](msgbus.md)
