Core 提供执行上下文和基础 C++ 功能，供应用程序直接使用，也供其他 Riwo 模块依赖。

## 概览 <a name="overview"></a>

Core 组件始终构建。它提供基于 Asio 的共享执行层、任务调度操作、常用值类型和容器、URL 与百分号编码工具以及并发原语。[Coroutine](coroutine-index.md)、[Crypto](crypto-index.md)、[System](system-index.md)、[Msgbus](msgbus-index.md) 和 [Toolkit](toolkit-index.md) 依赖 Core。[HTTP](http-index.md) 还依赖 [Crypto](crypto-index.md) 和 [System](system-index.md)，[WebSocket](websocket-index.md) 则依赖 [HTTP](http-index.md)。

## 使用 Core <a name="behavior"></a>

为具体功能包含对应头文件，例如 `<riwo/core/execution.h>`。在源码树构建中链接 `riwo.core`，使用安装包时通过 `find_package(Riwo CONFIG REQUIRED COMPONENTS core)` 查找并链接 `Riwo::core`。该库要求 C++20。默认使用仓库内的 Asio。OpenSSL 集成和 Linux io_uring 支持均为可选项，默认关闭。

从兼容的执行上下文调用时，`riwo::dispatch()` 可能立即运行任务。`riwo::post()` 会将任务加入队列。定时重载返回取消函数。`riwo::exec()` 在调用线程上运行默认事件循环，直到 `riwo::exit()` 将其停止。[执行模型](../core/execution-model.md)、[安排任务教程](../core/schedule-work.md)、[第一个应用教程](../getting-started/first-core-application.md)、[可运行的 execution 示例](../core/execution.md)和[事件循环 API 参考](../core/execution-api.md)逐层讲解了这条流程。

可以根据正在处理的任务选择参考页。

- 处理异步结果时，先选择[完成令牌](../core/operation-tokens-api.md)。用 [as_expected](../core/as-expected.md) 接收错误或返回值，取值前先检查[结果对象](../core/result-types-api.md)。
- 需要工作线程配合停止时，启动 [jthread](../core/jthread.md)，在线程每完成一项工作后检查[停止令牌](../core/stop-token.md)。
- 交换二进制数据时，查阅[序列化](../core/serialization.md)和[字节序转换](../core/endian.md)。

Core 示例还包括算法、可执行文件路径、无锁队列和值转换。可在[Core API 索引](../reference/api-index-core.md)中查找公开符号及其参考页。

[示例目录](../examples/catalog.md) 将每个模块的示例映射到 CMake target 和源文件。

## 相关页面 <a name="related"></a>

- [Riwo 简介](../getting-started/introduction.md) 介绍 Riwo 模块和文档的阅读路径。
- [构建并安装 Riwo](../getting-started/build-install.md) 从空构建目录构建并安装 Core。
- [在 CMake 中查找 Riwo](../getting-started/package-discovery.md) 演示应用程序如何链接 `Riwo::core`。
- [CMake 选项和组件](../cmake/options-reference.md) 列出构建默认值和可选能力。
