# 执行与 I/O

[入门手册](README.md) · [English](../en/io-model.md)

## 跟踪一次操作从发起到完成

执行器决定任务在哪里执行。线程调用 `io_context::run()` 时，上下文才处理排队工作。小示例可以用 Riwo 的进程级默认上下文，应用需要控制服务和线程时也可以运行自己的上下文。`<riwo/core/execution.h>` 提供 `post`、`dispatch`、`exec` 和 `exit`。

~~~mermaid
sequenceDiagram
    participant App as 应用
    participant Owner as 运行中的执行器
    participant IO as I/O 对象
    App->>Owner: 提交任务
    Owner->>IO: 带 token 发起操作
    IO-->>Owner: 报告结果或错误
    Owner-->>App: 恢复协程或调用处理器
~~~

操作的 token 选择接收结果的方式。一次性命令行客户端可先选模块提供的同步重载，检查返回错误或捕获约定异常。在协程中传 `riwo::use_awaitable` 并 `co_await`，上下文持续运行直到任务结束。也可通过 future 在允许阻塞的位置等待完成，或使用回调接收声明的结果参数。

## 选择同步或异步方式

| 初次遇到的任务 | 做法 |
| --- | --- |
| 命令行工具读取一次 HTTP 响应 | 从同步客户端示例开始，分别检查 I/O 结果和 HTTP 状态。 |
| 服务中等待定时器或套接字 | 持续驱动上下文并在协程中挂起等待，其他处理器在等待期间仍可运行。 |
| 使用同步 Msgbus API | 在其他线程驱动域执行器。已在域 strand 内时，对会等待的操作使用异步 token。 |
| 多个事件循环线程操作同一对象 | 为对象选择归属 strand，经同一 strand 发起、取消和关闭。 |

[HTTP 客户端示例](http.md) · [协程示例](coroutines.md) · [Msgbus 生命周期](msgbus.md)

## 保留从发起到完成所用的状态

传入 `use_awaitable` 或关联完成处理器会改变结果的交付方式。缓冲区、字符串 view 和 I/O 对象是否被借用，仍由具体 API 决定。借用缓冲区保留到操作完成，延迟操作所需的状态还要保留到真正发起。取消请求会启动清理，也可能与成功完成竞争。在结果交付前仍要保留缓冲区。

关闭时先停止接纳新工作，请求在途操作结束或取消，再等待结果交付，之后销毁状态与停止执行器。套接字关闭、WebSocket 关闭握手和上下文停止各有自己的完成点。

[定时与任务调度示例](../../examples/core/execution.cpp) · [进阶执行与关闭](advanced/io-model.md)
