本指南从 Riwo 源码目录配置项目、构建选定的库，并安装供应用程序使用的 CMake 包。

## 概览 <a name="overview"></a>

需要 CMake 3.23 或更新版本，以及支持 C++20 的编译器。项目会检查 GCC 13 或更新版本、Clang 17 或更新版本，以及 MSVC 19.30 或更新版本。MSVC 要求对应 Visual Studio 2022。受支持的工具链可在 Windows、Linux 和 macOS 上构建同一份源码。

默认配置会构建 [Core](../modules/core-index.md)、[Coroutine](../modules/coroutine-index.md)、[Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。[HTTP](../modules/http-index.md)、[WebSocket](../modules/websocket-index.md)、[Msgbus](../modules/msgbus-index.md) 和 [Toolkit](../modules/toolkit-index.md) 默认关闭，需要显式启用。默认使用仓库内的 standalone Asio。启用可选组件前，请查看[模块索引](introduction.md#overview)和[CMake 参考](../cmake/options-reference.md)。

## 配置、构建和安装 <a name="behavior"></a>

在 Riwo 仓库根目录运行以下命令。`BUILD_TESTING=OFF` 会让此构建只生成选定的库。如果还要构建和运行测试，请去掉该选项。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --config Release --parallel
cmake --install build --prefix build/install --config Release
```

对于 Visual Studio 等多配置生成器，构建和安装时的 `--config Release` 用于选择配置。单配置生成器使用配置阶段设置的 `CMAKE_BUILD_TYPE`。默认情况下，CMake 将构建产物写入 `build/output/`。`cmake --install` 会将头文件、已启用的库和 `RiwoConfig.cmake` 包安装到 `build/install/`。

默认情况下，Asio 和 spdlog 使用仓库内的实现。如果选择外部提供方，或启用 OpenSSL、zlib、nghttp2、liburing、D-Bus 等可选支持，请先为目标编译器和平台安装相应开发包。提供方选择和 CMake 选项见[CMake 参考](../cmake/options-reference.md)。

## 构建示例 <a name="examples"></a>

要从空构建目录构建 [Core execution 示例](../core/execution.md)，请启用示例并指定目标：

```sh
cmake -S . -B build-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-example --config Release --target riwo.example.core.execution --parallel
```

在单配置生成器中，可执行文件位于 `build-example/output/examples/core/execution`。多配置生成器会额外加入配置子目录。在 Windows 上，请使用 `.exe` 文件名。运行共享库构建的程序时，将 `build-example/output/bin` 或其配置子目录加入 `PATH`。

## 相关页面 <a name="related"></a>

- [构建第一个 Core 应用](first-core-application.md) 讲解 Core 示例的任务调度和事件循环流程。
- [在 CMake 中查找 Riwo](package-discovery.md) 演示应用程序如何使用已安装的 CMake 包。
- [CMake 选项和组件](../cmake/options-reference.md) 列出模块开关、依赖和默认值。
- [Core 模块](../modules/core-index.md) 介绍 Core 库目标和公共头文件。
