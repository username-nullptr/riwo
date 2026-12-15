Riwo 使用 CMake 组件选择库，并通过缓存选项控制可选能力。本参考记录当前项目配置中定义的默认值。

## 概览 <a name="overview"></a>

使用 CMake 3.23 或更新版本及 C++20 编译器，从仓库根目录配置项目。[Core](../modules/core-index.md) 始终构建。[Coroutine](../modules/coroutine-index.md)、[Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md) 默认启用。[HTTP](../modules/http-index.md)、[WebSocket](../modules/websocket-index.md)、[Msgbus](../modules/msgbus-index.md)、[Toolkit](../modules/toolkit-index.md)、[示例](../examples/catalog.md)和[文档（英文构建指南）](../../../README.md)默认关闭。[构建指南](../getting-started/build-install.md)提供完整的起始命令。

## 组件和选项 <a name="behavior"></a>

### 构建目标 <a name="build-targets"></a>

- `RIWO_BUILD_CORO`、`RIWO_BUILD_CRYPTO` 和 `RIWO_BUILD_SYSTEM` 默认值为 `ON`。
- `RIWO_BUILD_HTTP`、`RIWO_BUILD_WEBSOCKET`、`RIWO_BUILD_MSGBUS` 和 `RIWO_BUILD_TOOLKIT` 默认值为 `OFF`。[HTTP](../modules/http-index.md) 依赖 [System](../modules/system-index.md) 和 [Crypto](../modules/crypto-index.md)。[WebSocket](../modules/websocket-index.md) 依赖 [HTTP](../modules/http-index.md)。
- `RIWO_BUILD_EXAMPLES` 和 `RIWO_BUILD_DOCS` 默认值为 `OFF`。文档构建使用仓库内的 CMake 和 C++20 工具链，详见[文档构建指南（英文）](../../../README.md)。
- `RIWO_BUILD_STATIC` 用于选择静态库。默认值取决于平台和 GNU 运行时是否可用。在 Windows MinGW 环境中，如果没有共享 GNU 运行时，Riwo 默认选择静态库；如果显式要求不可用的共享运行时，配置会失败。

### 协议与压缩 <a name="protocols"></a>

- `RIWO_OPENSSL_SUPPORT` 默认值为 `OFF`，用于启用 OpenSSL 集成。`RIWO_OPENSSL_INSTALL_PREFIX` 可指定非默认安装前缀。
- `RIWO_HTTP2_SUPPORT` 接受 `AUTO`、`ON` 或 `OFF`，默认值为 `AUTO`。设为 `ON` 时需要可用的 nghttp2 包。未启用 OpenSSL 时，HTTP/2 仅支持明文 prior knowledge 模式。
- `RIWO_HTTP_ZLIB_SUPPORT` 默认值为 `OFF`。`RIWO_WEBSOCKET_ZLIB_SUPPORT` 默认值为 `OFF`；如果启用了 [HTTP](../modules/http-index.md) zlib 支持，[WebSocket](../modules/websocket-index.md) 会继承 [HTTP](../modules/http-index.md) 压缩能力。

### 系统后端 <a name="system-backends"></a>

- `RIWO_MSGBUS_DBUS_SUPPORT` 接受 `AUTO`、`ON` 或 `OFF`，默认值为 `AUTO`。支持的 Unix 系统在存在 pkg-config 和 D-Bus 1.10 或更新版本时可以自动检测。
- `RIWO_IO_URING_SUPPORT` 默认值为 `OFF`，仅适用于 Linux。启用时需要 liburing 头文件和库。

### 第三方库 <a name="dependencies"></a>

- `RIWO_USE_BUNDLED_SPDLOG` 默认值为 `ON`。`RIWO_ASIO_PROVIDER` 默认值为 `BUNDLED`，也接受 `EXTERNAL` 或 `BOOST`。

在配置构建目录时设置选项，例如 `-DRIWO_BUILD_HTTP=ON`。CMake 会缓存配置值。比较依赖或工具链差异较大的配置时，请使用新的构建目录。精确的包组件名和导入目标见[包发现指南](../getting-started/package-discovery.md)。

## 相关页面 <a name="related"></a>

- [构建并安装 Riwo](../getting-started/build-install.md) 介绍如何构建并安装选定组件。
- [在 CMake 中查找 Riwo](../getting-started/package-discovery.md) 演示如何查找安装组件并链接 `Riwo::<component>` 目标。
- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 组件依赖和可选协议能力。
- [WebSocket 模块](../modules/websocket-index.md) 介绍 WebSocket 依赖和压缩选项。
- [Msgbus 模块](../modules/msgbus-index.md) 介绍消息总线支持的后端。
