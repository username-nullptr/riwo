HTTP 模块提供客户端和服务端 API、协议引擎、消息体流式处理以及传输层集成。

## 概览 {#overview}

HTTP 依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})，默认关闭。设置 `RIWO_BUILD_HTTP=ON` 启用。它导出 `Riwo::http`，并提供聚合头文件 `<riwo/http.h>`。OpenSSL 可启用 TLS 集成，nghttp2 可启用 HTTP/2，zlib 支持由 `RIWO_HTTP_ZLIB_SUPPORT` 控制。

## 使用 HTTP {#behavior}

配置 HTTP 前，需要通过 `RIWO_BUILD_CRYPTO=ON` 和 `RIWO_BUILD_SYSTEM=ON` 启用依赖模块。`RIWO_HTTP2_SUPPORT` 接受 `AUTO`、`ON` 或 `OFF`，默认值为 `AUTO`。设为 `ON` 时需要兼容的 nghttp2 安装。未启用 OpenSSL 时，HTTP/2 仅支持明文 prior knowledge。`RIWO_HTTP_ZLIB_SUPPORT` 默认关闭，启用时需要 zlib。更多信息见[CMake 选项参考]({{page:cmake.options}})。

示例包括同步和 awaitable 客户端、Cookie、文件传输、代理连接、服务端路由和会话、自定义 acceptor 与 transport，以及无 socket 的协议引擎。可先阅读 [HTTP 客户端教程]({{page:http.first-client}})，再从[HTTP 示例源码]({{repo:examples/http/}})构建和运行示例。网络示例可能使用本地 socket，外部代理示例需要已配置的代理。

可以按一次请求的处理过程查阅相关接口。

- 在[客户端]({{page:api.http.client}})选择[请求方法]({{page:api.http.method}})、设置[头字段]({{page:api.http.fields}})，操作成功后检查[响应状态]({{page:api.http.status}})。流式传输时，留意[客户端交换对象]({{page:api.http.client-exchange}})和[消息体读写器]({{page:api.http.body-streams}})的生命周期。
- 在[服务端]({{page:api.http.server}})匹配[路由]({{page:api.http.server-routing-details}})，查找[应用会话]({{page:api.http.app-sessions}})，通过[服务端交换对象]({{page:api.http.server-exchange}})发送响应。
- 自定义 I/O 时，先熟悉[协议引擎]({{page:api.http.protocol-engine}})，再查阅 [HTTP/1]({{page:api.http.http1-connection-engine}}) 或 [HTTP/2]({{page:api.http.http2-connection-engine}}) 的连接处理流程。

打开{{page:api.index.http}}查找公开符号，再到参考页核对各重载的完成令牌、执行器、错误传播和取消行为。

[同步客户端示例]({{page:http.example.client-sync}}) 展示客户端及对应的服务端路由和预期响应。[示例目录]({{page:examples.catalog}}) 列出全部 HTTP targets 和仅在启用 OpenSSL 时构建的 HTTPS 服务端。

## 相关页面 {#related}

- {{page:api.http.protocol}} 说明协议版本、构建能力和错误码。
- {{page:getting-started.build-install}} 介绍通用构建和安装流程。
- {{page:cmake.options}} 列出 HTTP 依赖和可选协议能力。
- {{page:module.crypto}} 介绍 Crypto 依赖。
- {{page:module.system}} 介绍 System 依赖。
