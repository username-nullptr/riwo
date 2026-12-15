HTTP 模块提供客户端和服务端 API、协议引擎、消息体流式处理以及传输层集成。

## 概览 <a name="overview"></a>

HTTP 依赖 [Crypto](crypto-index.md) 和 [System](system-index.md)，默认关闭。设置 `RIWO_BUILD_HTTP=ON` 启用。它导出 `Riwo::http`，并提供聚合头文件 `<riwo/http.h>`。OpenSSL 可启用 TLS 集成，nghttp2 可启用 HTTP/2，zlib 支持由 `RIWO_HTTP_ZLIB_SUPPORT` 控制。

## 使用 HTTP <a name="behavior"></a>

配置 HTTP 前，需要通过 `RIWO_BUILD_CRYPTO=ON` 和 `RIWO_BUILD_SYSTEM=ON` 启用依赖模块。`RIWO_HTTP2_SUPPORT` 接受 `AUTO`、`ON` 或 `OFF`，默认值为 `AUTO`。设为 `ON` 时需要兼容的 nghttp2 安装。未启用 OpenSSL 时，HTTP/2 仅支持明文 prior knowledge。`RIWO_HTTP_ZLIB_SUPPORT` 默认关闭，启用时需要 zlib。更多信息见[CMake 选项参考](../cmake/options-reference.md)。

示例包括同步和 awaitable 客户端、Cookie、文件传输、代理连接、服务端路由和会话、自定义 acceptor 与 transport，以及无 socket 的协议引擎。可先阅读 [HTTP 客户端教程](../http/first-client.md)，再从[HTTP 示例源码](../../../../examples/http/)构建和运行示例。网络示例可能使用本地 socket，外部代理示例需要已配置的代理。

可以按一次请求的处理过程查阅相关接口。

- 在[客户端](../http/client-api.md)选择[请求方法](../http/method.md)、设置[头字段](../http/fields.md)，操作成功后检查[响应状态](../http/status.md)。流式传输时，留意[客户端交换对象](../http/client-exchange.md)和[消息体读写器](../http/body-streams.md)的生命周期。
- 在[服务端](../http/server-api.md)匹配[路由](../http/server-routing-details.md)，查找[应用会话](../http/app-sessions.md)，通过[服务端交换对象](../http/server-exchange.md)发送响应。
- 自定义 I/O 时，先熟悉[协议引擎](../http/protocol-engine.md)，再查阅 [HTTP/1](../http/http1-connection-engine.md) 或 [HTTP/2](../http/http2-connection-engine.md) 的连接处理流程。

打开[HTTP API 索引](../reference/api-index-http.md)查找公开符号，再到参考页核对各重载的完成令牌、执行器、错误传播和取消行为。

[同步客户端示例](../http/client-sync-example.md) 展示客户端及对应的服务端路由和预期响应。[示例目录](../examples/catalog.md) 列出全部 HTTP targets 和仅在启用 OpenSSL 时构建的 HTTPS 服务端。

## 相关页面 <a name="related"></a>

- [HTTP 协议版本、功能开关与错误](../http/protocol-api.md) 说明协议版本、构建能力和错误码。
- [构建并安装 Riwo](../getting-started/build-install.md) 介绍通用构建和安装流程。
- [CMake 选项和组件](../cmake/options-reference.md) 列出 HTTP 依赖和可选协议能力。
- [Crypto 模块](crypto-index.md) 介绍 Crypto 依赖。
- [System 模块](system-index.md) 介绍 System 依赖。
