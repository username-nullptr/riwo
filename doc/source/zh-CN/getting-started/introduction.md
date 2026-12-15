Riwo 是一个模块化的 C++20 库，为应用程序提供异步执行、操作系统服务、密码学原语、网络通信、消息传递和常用应用工具。各模块共享同一个 CMake 包，可以按需选择。

## 概览 <a name="overview"></a>

[Core](../modules/core-index.md) 提供执行层和基础类型。[Coroutine](../modules/coroutine-index.md)、[Crypto](../modules/crypto-index.md)、[System](../modules/system-index.md)、[Msgbus](../modules/msgbus-index.md) 和 [Toolkit](../modules/toolkit-index.md) 依赖 [Core](../modules/core-index.md)。[HTTP](../modules/http-index.md) 依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)，[WebSocket](../modules/websocket-index.md) 依赖 [HTTP](../modules/http-index.md)。

Riwo 使用 CMake 和 C++20 编译器构建。默认使用仓库内的 standalone Asio，因此基础构建不需要先通过包管理器安装它。[构建和安装指南](build-install.md)从一个空构建目录开始说明。应用程序可以通过 CMake 的 `find_package()` 和导入目标使用安装包，具体见[包发现指南](package-discovery.md)。

## 如何使用文档 <a name="behavior"></a>

从[第一个 Core 应用](first-core-application.md)开始，按步骤配置、构建并运行真实示例。使用模块页面选择组件，使用教程完成特定任务，使用示例了解可运行程序，并通过 API 参考查找精确签名和行为。[CMake 选项参考](../cmake/options-reference.md)列出模块开关和可选能力。

仓库中的中英文源稿使用共享的页面标识和代码片段。按[文档构建指南（英文）](../../../README.md)生成 Markdown 手册后，从 `output/doc/browse/zh-CN/README.md` 进入中文目录。文章标题下的语言链接可打开对应译文。

需要离线搜索时，在配置 Riwo 时启用 `-DRIWO_BUILD_DOCS=ON`，构建项目后用浏览器打开 `<build>/output/doc/site/index.html`。安装后的默认入口是 `<prefix>/share/doc/Riwo/index.html`。页眉提供语言和主题切换。

## 相关页面 <a name="related"></a>

- [按模块查阅 API](../reference/api-index.md) 按模块列出公开的顶层符号。点击符号可查阅其参考页中的成员与重载。
- [构建并安装 Riwo](build-install.md) 说明编译器要求、配置、构建和安装。
- [在 CMake 中查找 Riwo](package-discovery.md) 演示应用程序如何查找已安装的 Riwo 组件。
- [构建第一个 Core 应用](first-core-application.md) 逐步演示如何安排任务并停止 Core 事件循环。
- [CMake 选项和组件](../cmake/options-reference.md) 记录组件开关和可选依赖。
- [Core 模块](../modules/core-index.md) 提供 Core 概念、示例和现有 API 参考的入口。
