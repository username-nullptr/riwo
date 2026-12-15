Coroutine 模块提供适用于 C++20 协程工作流的同步原语。

## 概览 <a name="overview"></a>

Coroutine 包含协程互斥锁、读写锁、信号量、条件变量和协程工具。它依赖 [Core](core-index.md)，默认通过 `RIWO_BUILD_CORO=ON` 启用。聚合头文件为 `<riwo/coro.h>`，组件名为 `coro`，导出目标为 `Riwo::coro`。

## 使用 Coroutine <a name="behavior"></a>

配置源码树时设置 `-DRIWO_BUILD_CORO=ON`，然后构建库或其中一个示例。仓库示例展示协程启动与等待、独占和共享加锁、使用信号量限制并发，以及基于谓词等待条件变量。请参阅[Coroutine 示例源码](../../../../examples/coro/)和[构建选项](../cmake/options-reference.md)。

这些同步类型面向协程任务。互斥锁、共享锁、信号量和条件变量的参考页分别说明等待、取消与锁的所有权。[Core](core-index.md) 调度概念见[执行模型](../core/execution-model.md)。[启动和协调协程教程](../coro/start-and-coordinate.md)演示如何构建并运行 basics 示例。详见[Coroutine API 索引](../reference/api-index-coro.md)。

[条件变量示例](../coro/condition-variable-example.md) 跟踪带谓词的等待和通知。[示例目录](../examples/catalog.md) 列出了全部 Coroutine 构建目标。

## 相关页面 <a name="related"></a>

- [构建并安装 Riwo](../getting-started/build-install.md) 介绍通用构建和安装流程。
- [CMake 选项和组件](../cmake/options-reference.md) 记录 `RIWO_BUILD_CORO` 默认值和组件选项。
- [Core 模块](core-index.md) 介绍 Coroutine 所依赖的执行层。
