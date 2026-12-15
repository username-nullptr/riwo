WebSocket 模块提供基于 WebSocket 流的客户端和服务端通信，并集成 Riwo [HTTP]({{page:module.http}}) 传输层。

## 概览 {#overview}

WebSocket 默认关闭。它依赖 [HTTP]({{page:module.http}})，后者又依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})。设置 `RIWO_BUILD_HTTP=ON` 和 `RIWO_BUILD_WEBSOCKET=ON` 启用。它导出 `Riwo::websocket` 并提供 `<riwo/websocket.h>`。可通过 `RIWO_WEBSOCKET_ZLIB_SUPPORT` 和 zlib 启用可选的逐消息压缩；如果 [HTTP]({{page:module.http}}) zlib 支持已启用，WebSocket 会继承该设置。

## 使用 WebSocket {#behavior}

可以跟随 [WebSocket echo 教程]({{page:websocket.echo}})构建并运行 HTTP/1 Upgrade echo 服务端和客户端。客户端演示子协议选择、文本消息和正常关闭。[客户端 walkthrough]({{page:websocket.example.echo}}) 和[服务端 walkthrough]({{page:websocket.example.server}}) 分别说明各自的 target 和源码片段。构建时启用 HTTP/2 后，还可以使用 HTTP/2 Extended CONNECT。可查看[WebSocket 示例源码]({{repo:examples/websocket/}})。若要选择 HTTP/2 握手，请先按[CMake 选项参考]({{page:cmake.options}})配置 `RIWO_HTTP2_SUPPORT` 及其 nghttp2 依赖。[示例目录]({{page:examples.catalog}}) 列出所有 WebSocket targets。

握手方式、帧所有权、执行器绑定、取消和关闭握手行为由相应客户端、服务端和流 API 契约规定。可查阅{{page:api.websocket.client}}和{{page:api.websocket.server}}了解声明及用法。在{{page:api.index.websocket}}中可查找公开符号及其参考页。

## 相关页面 {#related}

- {{page:module.http}} 介绍 HTTP 传输依赖和协议选项。
- {{page:getting-started.build-install}} 介绍通用构建和安装流程。
- {{page:cmake.options}} 列出 WebSocket 和 HTTP/2 构建选项。
