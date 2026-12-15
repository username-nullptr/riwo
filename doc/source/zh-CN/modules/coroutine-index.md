Coroutine 模块提供适用于 C++20 协程工作流的同步原语。

## 概览 {#overview}

Coroutine 包含协程互斥锁、读写锁、信号量、条件变量和协程工具。它依赖 [Core]({{page:module.core}})，默认通过 `RIWO_BUILD_CORO=ON` 启用。聚合头文件为 `<riwo/coro.h>`，组件名为 `coro`，导出目标为 `Riwo::coro`。

## 使用 Coroutine {#behavior}

配置源码树时设置 `-DRIWO_BUILD_CORO=ON`，然后构建库或其中一个示例。仓库示例展示协程启动与等待、独占和共享加锁、使用信号量限制并发，以及基于谓词等待条件变量。请参阅[Coroutine 示例源码]({{repo:examples/coro/}})和[构建选项]({{page:cmake.options}})。

这些同步类型面向协程任务。互斥锁、共享锁、信号量和条件变量的参考页分别说明等待、取消与锁的所有权。[Core]({{page:module.core}}) 调度概念见[执行模型]({{page:core.execution-model}})。[启动和协调协程教程]({{page:coro.start-and-coordinate}})演示如何构建并运行 basics 示例。详见{{page:api.index.coro}}。

[条件变量示例]({{page:coro.example.condition-variable}}) 跟踪带谓词的等待和通知。[示例目录]({{page:examples.catalog}}) 列出了全部 Coroutine 构建目标。

## 相关页面 {#related}

- {{page:getting-started.build-install}} 介绍通用构建和安装流程。
- {{page:cmake.options}} 记录 `RIWO_BUILD_CORO` 默认值和组件选项。
- {{page:module.core}} 介绍 Coroutine 所依赖的执行层。
