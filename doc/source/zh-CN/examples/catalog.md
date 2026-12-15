本目录将 `examples/CMakeLists.txt` 声明的所有可执行示例映射到 CMake target、源文件和模块要求。target 是否可用取决于对应的 `RIWO_BUILD_*` 选项；可选条目会单独说明。

## 概览 {#overview}

设置 `RIWO_BUILD_EXAMPLES=ON` 可构建已启用模块的全部示例，也可以按 `riwo.example.<module>.<name>` 规则构建单个 target。[示例 README]({{repo:examples/README.md}}) 提供构建配置和其他运行说明。带链接的示例有完整的双语 walkthrough。

## 浏览示例 {#behavior}

### [Core]({{page:module.core}}) {#core}

- [算法 walkthrough]({{page:core.example.algorithms}}) — `riwo.example.core.algorithms`，`examples/core/algorithms.cpp`，百分号编码和通配符匹配。
- [可执行文件路径 walkthrough]({{page:core.example.executable-paths}}) — `riwo.example.core.executable_paths`，`examples/core/executable_paths.cpp`，可执行文件及应用路径。
- [Execution loop walkthrough]({{page:core.execution}}) — `riwo.example.core.execution`，`examples/core/execution.cpp`，dispatch、投递任务、定时器和事件循环退出。
- [无锁队列 walkthrough]({{page:core.example.lock-free-queue}}) — `riwo.example.core.lock_free_queue`，`examples/core/lock_free_queue.cpp`，并发生产者和消费者。
- [值类型 walkthrough]({{page:core.example.value}}) — `riwo.example.core.value`，`examples/core/value.cpp`，值转换和格式化。

### [Coroutine]({{page:module.coro}}) {#coro}

需要启用 `RIWO_BUILD_CORO=ON`。

- [基础用法 walkthrough]({{page:coro.example.basics}}) — `riwo.example.coro.basics`，`examples/coro/basics.cpp`，启动 awaitable、等待 future、延时和切换工作线程。
- [互斥锁 walkthrough]({{page:coro.example.mutex}}) — `riwo.example.coro.mutex`，`examples/coro/mutex.cpp`，协程互斥锁和 unique lock。
- [读写锁 walkthrough]({{page:coro.example.shared-mutex}}) — `riwo.example.coro.shared_mutex`，`examples/coro/shared_mutex.cpp`，共享读者和独占写者。
- [信号量 walkthrough]({{page:coro.example.semaphore}}) — `riwo.example.coro.semaphore`，`examples/coro/semaphore.cpp`，限制并发任务数量。
- [条件变量 walkthrough]({{page:coro.example.condition-variable}}) — `riwo.example.coro.condition_variable`，`examples/coro/condition_variable.cpp`，谓词等待和通知。

### [Crypto]({{page:module.crypto}}) {#crypto}

需要启用 `RIWO_BUILD_CRYPTO=ON`。

- [Crypto algorithms walkthrough]({{page:crypto.example.algorithms}}) — `riwo.example.crypto.algorithms`，`examples/crypto/algorithms.cpp`，摘要、Base64、HMAC 验证和 UUID 生成。

### [System]({{page:module.system}}) {#system}

需要启用 `RIWO_BUILD_SYSTEM=ON`。

- [目录监视器 walkthrough]({{page:system.example.directory-watcher}}) — `riwo.example.system.directory_watcher`，`examples/system/directory_watcher.cpp`，同步和异步目录通知。
- [动态库 walkthrough]({{page:system.example.dynamic-library}}) — `riwo.example.system.dynamic_library`，`examples/system/dynamic_library.cpp`，加载插件并解析符号。CMake 还会从 `examples/system/dynamic_library_plugin.cpp` 构建共享库 fixture `riwo.example.system.dynamic_library_plugin`。
- [环境变量 walkthrough]({{page:system.example.environment}}) — `riwo.example.system.environment`，`examples/system/environment.cpp`，环境变量、当前用户和主目录。
- [文件操作 walkthrough]({{page:system.example.files}}) — `riwo.example.system.files`，`examples/system/files.cpp`，应用路径、临时文件和文件锁。
- [子进程 walkthrough]({{page:system.example.process}}) — `riwo.example.system.process`，`examples/system/process.cpp`，启动子进程、读取输出、等待退出并获取退出码。
- [子进程捕获 walkthrough]({{page:system.example.process-capture}}) — `riwo.example.system.process_capture`，`examples/system/process_capture.cpp`，限制大小的 stdout 和 stderr 捕获。
- [子进程标准输入输出 walkthrough]({{page:system.example.process-stdio}}) — `riwo.example.system.process_stdio`，`examples/system/process_stdio.cpp`，子进程 stdin、EOF 和 stdout 重定向。

### [HTTP]({{page:module.http}}) {#http}

HTTP 示例需要启用 `RIWO_BUILD_HTTP=ON`，并启用 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})。启用 OpenSSL 支持后才会添加 `https_server`。

- [缓冲与流式客户端 walkthrough]({{page:http.example.client}}) — `riwo.example.http.client`，`examples/http/client.cpp`，缓冲与流式请求。
- [同步 HTTP 客户端 walkthrough]({{page:http.example.client-sync}}) — `riwo.example.http.client_sync`，`examples/http/client_sync.cpp`，向本地服务端发送并检查 GET 请求。
- [Awaitable 客户端 walkthrough]({{page:http.example.client-awaitable}}) — `riwo.example.http.client_awaitable`，`examples/http/client_awaitable.cpp`，协程 GET 请求。
- [Cookie 客户端 walkthrough]({{page:http.example.client-cookies}}) — `riwo.example.http.client_cookies`，`examples/http/client_cookies.cpp`，捕获 cookie 并跟随重定向。
- [文件客户端 walkthrough]({{page:http.example.client-file}}) — `riwo.example.http.client_file`，`examples/http/client_file.cpp`，文件传输、进度、条件请求和范围请求。
- [代理客户端 walkthrough]({{page:http.example.proxy-client}}) — `riwo.example.http.proxy_client`，`examples/http/proxy_client.cpp`，HTTP 和 SOCKS5 代理连接。
- [协议引擎 walkthrough]({{page:http.example.protocol}}) — `riwo.example.http.protocol`，`examples/http/protocol.cpp`，无 socket 的 HTTP 协议引擎。
- [服务端 walkthrough]({{page:http.example.server}}) — `riwo.example.http.server`，`examples/http/server.cpp`，路由、cookie、流式消息体和 trailers。
- [自定义 acceptor walkthrough]({{page:http.example.server-acceptor}}) — `riwo.example.http.server_acceptor`，`examples/http/server_acceptor.cpp`，自定义服务端 acceptor。
- [中间件和 controller walkthrough]({{page:http.example.server-aop}}) — `riwo.example.http.server_aop`，`examples/http/server_aop.cpp`，路由中间件和 controller 对象。
- [服务端文件 walkthrough]({{page:http.example.server-file}}) — `riwo.example.http.server_file`，`examples/http/server_file.cpp`，文件响应、范围处理和上传。
- [会话 walkthrough]({{page:http.example.server-session}}) — `riwo.example.http.server_session`，`examples/http/server_session.cpp`，应用会话和 cookie。
- [自定义传输 walkthrough]({{page:http.example.transport}}) — `riwo.example.http.transport`，`examples/http/transport.cpp`，不创建 socket 的自定义字节流和 connector。
- [TLS 服务端 walkthrough]({{page:http.example.https-server}}) — `riwo.example.http.https_server`，`examples/http/https_server.cpp`，基于 ALPN 的 TLS 服务端。仅在启用 OpenSSL 支持时提供。

### [WebSocket]({{page:module.websocket}}) {#websocket}

需要启用 `RIWO_BUILD_WEBSOCKET=ON` 和 [HTTP]({{page:module.http}})。

- [WebSocket 客户端 walkthrough]({{page:websocket.example.echo}}) — `riwo.example.websocket.client`，`examples/websocket/client.cpp`，演示子协议协商、文本回显和正常关闭。
- [WebSocket 服务端 walkthrough]({{page:websocket.example.server}}) — `riwo.example.websocket.server`，`examples/websocket/server.cpp`，演示必需子协议协商和文本/二进制回显处理。

### [Msgbus]({{page:module.msgbus}}) {#msgbus}

需要启用 `RIWO_BUILD_MSGBUS=ON`。

- [本地发布订阅 walkthrough]({{page:msgbus.simple}}) — `riwo.example.msgbus.simple`，`examples/msgbus/simple.cpp`，默认及具名 domain。
- [本地 bus walkthrough]({{page:msgbus.local}}) — `riwo.example.msgbus.local`，`examples/msgbus/local.cpp` 和 `examples/msgbus/local/`，本地风扇命令、状态更新、dashboard 和 audit subscriber。
- [后端 walkthrough]({{page:msgbus.backends}}) — `riwo.example.msgbus.backends`，`examples/msgbus/backends.cpp` 和 `examples/msgbus/backends/`，使用本地或 UDP 后端传递遥测数据和告警状态。
- [主题状态 walkthrough]({{page:msgbus.topic-state}}) — `riwo.example.msgbus.topic_state`，`examples/msgbus/topic_state.cpp` 和 `examples/msgbus/topic_state/`，复制状态、编辑冲突和新加入的客户端。

### [Toolkit]({{page:module.toolkit}}) {#toolkit}

需要启用 `RIWO_BUILD_TOOLKIT=ON`。`config` 示例还需要 [System]({{page:module.system}})。

- [参数解析 walkthrough]({{page:toolkit.example.args-parser}}) — `riwo.example.toolkit.args_parser`，`examples/toolkit/args_parser.cpp`，全局选项和子命令。
- [INI walkthrough]({{page:toolkit.example.ini}}) — `riwo.example.toolkit.ini`，`examples/toolkit/ini.cpp`，读取、更新和保存 INI 设置。
- [日志 walkthrough]({{page:toolkit.example.logger}}) — `riwo.example.toolkit.logger`，`examples/toolkit/logger.cpp`，默认和具名 logger。
- [结构化日志 walkthrough]({{page:toolkit.example.structured-logger}}) — `riwo.example.toolkit.structured_logger`，`examples/toolkit/structured_logger.cpp`，结构化 JSON Lines 日志和请求上下文。
- [观察者 walkthrough]({{page:toolkit.example.observer}}) — `riwo.example.toolkit.observer`，`examples/toolkit/observer.cpp`，由 ID 标识的回调生命周期。
- [信号与槽 walkthrough]({{page:toolkit.example.signal-slot}}) — `riwo.example.toolkit.signal_slot`，`examples/toolkit/signal_slot.cpp`，函数和 lambda slot。
- [模块生命周期 walkthrough]({{page:toolkit.example.modules}}) — `riwo.example.toolkit.modules`，`examples/toolkit/modules/`，按依赖顺序启动模块、逆序关闭并处理回滚。
- [配置 walkthrough]({{page:toolkit.example.config}}) — `riwo.example.toolkit.config`，`examples/toolkit/config.cpp`，从默认值、INI、环境变量和命令行读取分层配置。启用 [System]({{page:module.system}}) 后提供。

## 相关页面 {#related}

- {{page:getting-started.build-install}} 介绍模块选项和构建配置。
- {{page:module.core}} 提供 Core 概念、教程、示例和 API 参考入口。
- 源码目录中的[示例 README]({{repo:examples/README.md}}) 说明运行参数、默认端口和副作用。
