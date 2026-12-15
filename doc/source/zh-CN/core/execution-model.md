Core execution 让应用程序能够在执行上下文中运行回调，并控制事件循环的启动和停止。本文介绍默认上下文、任务调度函数与事件循环之间的关系。

## 概览 {#overview}

`riwo::io_context()` 提供默认上下文。`riwo::dispatch()` 按 dispatch 语义提交任务，`riwo::post()` 则将任务放入队列等待执行。定时重载会在指定时长后安排任务。执行器决定任务的运行位置。全局事件循环入口参见 {{api:riwo.core.exec}}。

## 调度行为 {#behavior}

如果调用者已经运行在兼容上下文中，dispatch 可能会立即调用回调。post 会将回调放入队列，即使调用者使用的正是该上下文。两种操作都可以显式指定执行器。定时 `post()` 会返回一个用于取消已安排回调的函数。

`riwo::exec()` 在调用线程上运行默认事件循环，并阻塞到循环停止。处理函数可以调用 {{api:riwo.core.exit}} 停止循环。[安排任务教程]({{page:core.schedule-work}}) 会逐步搭建这段调用流程。

## 相关主题 {#related}

- {{page:core.schedule-work}} 演示如何安排回调并停止事件循环。
- {{page:core.execution}} 展示完整的可执行示例。
- {{page:api.core.execution}} 说明事件循环函数。
