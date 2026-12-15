WebSocket 模块提供基于 WebSocket 流的客户端和服务端通信，并集成 Riwo [HTTP](http-index.md) 传输层。

## 概览 <a name="overview"></a>

WebSocket 默认关闭。它依赖 [HTTP](http-index.md)，后者又依赖 [Crypto](crypto-index.md) 和 [System](system-index.md)。设置 `RIWO_BUILD_HTTP=ON` 和 `RIWO_BUILD_WEBSOCKET=ON` 启用。它导出 `Riwo::websocket` 并提供 `<riwo/websocket.h>`。可通过 `RIWO_WEBSOCKET_ZLIB_SUPPORT` 和 zlib 启用可选的逐消息压缩；如果 [HTTP](http-index.md) zlib 支持已启用，WebSocket 会继承该设置。

## 使用 WebSocket <a name="behavior"></a>

可以跟随 [WebSocket echo 教程](../websocket/echo.md)构建并运行 HTTP/1 Upgrade echo 服务端和客户端。客户端演示子协议选择、文本消息和正常关闭。[客户端 walkthrough](../websocket/echo-example.md) 和[服务端 walkthrough](../websocket/server-example.md) 分别说明各自的 target 和源码片段。构建时启用 HTTP/2 后，还可以使用 HTTP/2 Extended CONNECT。可查看[WebSocket 示例源码](../../../../examples/websocket/)。若要选择 HTTP/2 握手，请先按[CMake 选项参考](../cmake/options-reference.md)配置 `RIWO_HTTP2_SUPPORT` 及其 nghttp2 依赖。[示例目录](../examples/catalog.md) 列出所有 WebSocket targets。

握手方式、帧所有权、执行器绑定、取消和关闭握手行为由相应客户端、服务端和流 API 契约规定。可查阅[WebSocket 客户端握手与消息](../websocket/client-api.md)和[WebSocket 服务端路由与握手](../websocket/server-api.md)了解声明及用法。在[WebSocket API 索引](../reference/api-index-websocket.md)中可查找公开符号及其参考页。

## 相关页面 <a name="related"></a>

- [HTTP 模块](http-index.md) 介绍 HTTP 传输依赖和协议选项。
- [构建并安装 Riwo](../getting-started/build-install.md) 介绍通用构建和安装流程。
- [CMake 选项和组件](../cmake/options-reference.md) 列出 WebSocket 和 HTTP/2 构建选项。
