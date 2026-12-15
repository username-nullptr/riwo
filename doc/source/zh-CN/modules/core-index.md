Core 提供执行上下文和基础 C++ 功能，供应用程序直接使用，也供其他 Riwo 模块依赖。

## 概览 {#overview}

Core 组件始终构建。它提供基于 Asio 的共享执行层、任务调度操作、常用值类型和容器、URL 与百分号编码工具以及并发原语。[Coroutine]({{page:module.coro}})、[Crypto]({{page:module.crypto}})、[System]({{page:module.system}})、[Msgbus]({{page:module.msgbus}}) 和 [Toolkit]({{page:module.toolkit}}) 依赖 Core。[HTTP]({{page:module.http}}) 还依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})，[WebSocket]({{page:module.websocket}}) 则依赖 [HTTP]({{page:module.http}})。

## 使用 Core {#behavior}

为具体功能包含对应头文件，例如 `<riwo/core/execution.h>`。在源码树构建中链接 `riwo.core`，使用安装包时通过 `find_package(Riwo CONFIG REQUIRED COMPONENTS core)` 查找并链接 `Riwo::core`。该库要求 C++20。默认使用仓库内的 Asio。OpenSSL 集成和 Linux io_uring 支持均为可选项，默认关闭。

从兼容的执行上下文调用时，`riwo::dispatch()` 可能立即运行任务。`riwo::post()` 会将任务加入队列。定时重载返回取消函数。`riwo::exec()` 在调用线程上运行默认事件循环，直到 `riwo::exit()` 将其停止。[执行模型]({{page:core.execution-model}})、[安排任务教程]({{page:core.schedule-work}})、[第一个应用教程]({{page:core.first-application}})、[可运行的 execution 示例]({{page:core.execution}})和[事件循环 API 参考]({{page:api.core.execution}})逐层讲解了这条流程。

可以根据正在处理的任务选择参考页。

- 处理异步结果时，先选择[完成令牌]({{page:api.core.operation-tokens}})。用 [as_expected]({{page:api.core.as-expected}}) 接收错误或返回值，取值前先检查[结果对象]({{page:api.core.result-types}})。
- 需要工作线程配合停止时，启动 [jthread]({{page:api.core.jthread}})，在线程每完成一项工作后检查[停止令牌]({{page:api.core.stop-token}})。
- 交换二进制数据时，查阅[序列化]({{page:api.core.serialization}})和[字节序转换]({{page:api.core.endian}})。

Core 示例还包括算法、可执行文件路径、无锁队列和值转换。可在{{page:api.index.core}}中查找公开符号及其参考页。

[示例目录]({{page:examples.catalog}}) 将每个模块的示例映射到 CMake target 和源文件。

## 相关页面 {#related}

- {{page:getting-started.introduction}} 介绍 Riwo 模块和文档的阅读路径。
- {{page:getting-started.build-install}} 从空构建目录构建并安装 Core。
- {{page:getting-started.package-discovery}} 演示应用程序如何链接 `Riwo::core`。
- {{page:cmake.options}} 列出构建默认值和可选能力。
