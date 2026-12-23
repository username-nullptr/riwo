本目录列出 `examples/CMakeLists.txt` 中所有可执行示例的 CMake 目标、源文件和模块依赖。可用的目标取决于 `RIWO_BUILD_*` 选项。

## 概览 <a name="overview"></a>

设置 `RIWO_BUILD_EXAMPLES=ON` 可构建已启用模块的全部示例。若要单独构建某个示例，请指定对应的 `riwo.example.<module>.<name>` 目标。点击示例名称可查看构建步骤和源码讲解。[示例说明（英文）](../../../../examples/README.md)提供其他构建配置。

## 浏览示例 <a name="behavior"></a>

### [Core](../modules/core-index.md) <a name="core"></a>

- [算法](../core/algorithms-example.md) — `riwo.example.core.algorithms`，`examples/core/algorithms.cpp`，百分号编码和通配符匹配。
- [可执行文件路径](../core/executable-paths-example.md) — `riwo.example.core.executable_paths`，`examples/core/executable_paths.cpp`，可执行文件及应用路径。
- [任务调度](../core/execution.md) — `riwo.example.core.execution`，`examples/core/execution.cpp`，立即执行与排队执行、定时器和事件循环退出。
- [无锁队列](../core/lock-free-queue-example.md) — `riwo.example.core.lock_free_queue`，`examples/core/lock_free_queue.cpp`，并发生产者和消费者。
- [值类型](../core/value-example.md) — `riwo.example.core.value`，`examples/core/value.cpp`，值转换和格式化。

### [Coroutine](../modules/coroutine-index.md) <a name="coro"></a>

需要启用 `RIWO_BUILD_CORO=ON`。

- [基础用法](../coro/basics-example.md) — `riwo.example.coro.basics`，`examples/coro/basics.cpp`，启动协程、等待异步结果、延时和切换工作线程。
- [互斥锁](../coro/mutex-example.md) — `riwo.example.coro.mutex`，`examples/coro/mutex.cpp`，协程互斥锁和独占锁。
- [读写锁](../coro/shared-mutex-example.md) — `riwo.example.coro.shared_mutex`，`examples/coro/shared_mutex.cpp`，共享读者和独占写者。
- [信号量](../coro/semaphore-example.md) — `riwo.example.coro.semaphore`，`examples/coro/semaphore.cpp`，限制并发任务数量。
- [条件变量](../coro/condition-variable-example.md) — `riwo.example.coro.condition_variable`，`examples/coro/condition_variable.cpp`，谓词等待和通知。

### [Crypto](../modules/crypto-index.md) <a name="crypto"></a>

需要启用 `RIWO_BUILD_CRYPTO=ON`。

- [密码算法](../crypto/algorithms-example.md) — `riwo.example.crypto.algorithms`，`examples/crypto/algorithms.cpp`，摘要、Base64、HMAC 验证和 UUID 生成。

### [System](../modules/system-index.md) <a name="system"></a>

需要启用 `RIWO_BUILD_SYSTEM=ON`。

- [文件系统监视器](../system/filesystem-watcher-example.md) — `riwo.example.system.filesystem_watcher`，`examples/system/filesystem_watcher.cpp`，同步和异步目录通知。
- [动态库](../system/dynamic-library-example.md) — `riwo.example.system.dynamic_library`，`examples/system/dynamic_library.cpp`，加载插件并解析符号。CMake 还会从 `examples/system/dynamic_library_plugin.cpp` 构建示例插件 `riwo.example.system.dynamic_library_plugin`。
- [环境变量](../system/environment-example.md) — `riwo.example.system.environment`，`examples/system/environment.cpp`，环境变量、当前用户和主目录。
- [文件操作](../system/files-example.md) — `riwo.example.system.files`，`examples/system/files.cpp`，应用路径、临时文件和文件锁。
- [子进程](../system/process-example.md) — `riwo.example.system.process`，`examples/system/process.cpp`，启动子进程、读取输出、等待退出并获取退出码。
- [捕获子进程输出](../system/process-capture-example.md) — `riwo.example.system.process_capture`，`examples/system/process_capture.cpp`，限制捕获的标准输出和标准错误的大小。
- [子进程标准输入输出](../system/process-stdio-example.md) — `riwo.example.system.process_stdio`，`examples/system/process_stdio.cpp`，向子进程写入标准输入、发送 EOF 并重定向标准输出。

### [HTTP](../modules/http-index.md) <a name="http"></a>

HTTP 示例需要启用 `RIWO_BUILD_HTTP=ON`，并启用 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。启用 OpenSSL 支持后才会添加 `https_server`。

- [缓冲与流式客户端](../http/client-example.md) — `riwo.example.http.client`，`examples/http/client.cpp`，缓冲与流式请求。
- [同步 HTTP 客户端](../http/client-sync-example.md) — `riwo.example.http.client_sync`，`examples/http/client_sync.cpp`，向本地服务端发送并检查 GET 请求。
- [协程客户端](../http/client-awaitable-example.md) — `riwo.example.http.client_awaitable`，`examples/http/client_awaitable.cpp`，协程 GET 请求。
- [Cookie 客户端](../http/client-cookies-example.md) — `riwo.example.http.client_cookies`，`examples/http/client_cookies.cpp`，捕获 Cookie 并跟随重定向。
- [文件客户端](../http/client-file-example.md) — `riwo.example.http.client_file`，`examples/http/client_file.cpp`，文件传输、进度、条件请求和范围请求。
- [代理客户端](../http/proxy-client-example.md) — `riwo.example.http.proxy_client`，`examples/http/proxy_client.cpp`，HTTP 和 SOCKS5 代理连接。
- [协议引擎](../http/protocol-example.md) — `riwo.example.http.protocol`，`examples/http/protocol.cpp`，不依赖套接字的 HTTP 协议引擎。
- [服务端](../http/server-example.md) — `riwo.example.http.server`，`examples/http/server.cpp`，路由、Cookie、流式消息体和尾部字段。
- [自定义接收器](../http/server-acceptor-example.md) — `riwo.example.http.server_acceptor`，`examples/http/server_acceptor.cpp`，自定义服务端连接接收器。
- [中间件与控制器](../http/server-aop-example.md) — `riwo.example.http.server_aop`，`examples/http/server_aop.cpp`，路由中间件和控制器对象。
- [服务端文件](../http/server-file-example.md) — `riwo.example.http.server_file`，`examples/http/server_file.cpp`，文件响应、范围处理和上传。
- [会话](../http/server-session-example.md) — `riwo.example.http.server_session`，`examples/http/server_session.cpp`，应用会话和 Cookie。
- [自定义传输](../http/transport-example.md) — `riwo.example.http.transport`，`examples/http/transport.cpp`，不创建套接字的自定义字节流和连接器。
- [TLS 服务端](../http/https-server-example.md) — `riwo.example.http.https_server`，`examples/http/https_server.cpp`，基于 ALPN 的 TLS 服务端。仅在启用 OpenSSL 支持时提供。

### [WebSocket](../modules/websocket-index.md) <a name="websocket"></a>

需要启用 `RIWO_BUILD_WEBSOCKET=ON` 和 [HTTP](../modules/http-index.md)。

- [WebSocket 客户端](../websocket/echo-example.md) — `riwo.example.websocket.client`，`examples/websocket/client.cpp`，演示子协议协商、文本回显和正常关闭。
- [WebSocket 服务端](../websocket/server-example.md) — `riwo.example.websocket.server`，`examples/websocket/server.cpp`，演示必需子协议协商和文本/二进制回显处理。

### [Msgbus](../modules/msgbus-index.md) <a name="msgbus"></a>

需要启用 `RIWO_BUILD_MSGBUS=ON`。

- [本地发布订阅](../msgbus/simple.md) — `riwo.example.msgbus.simple`，`examples/msgbus/simple.cpp`，默认域和具名域。
- [本地消息总线](../msgbus/local-example.md) — `riwo.example.msgbus.local`，`examples/msgbus/local.cpp` 和 `examples/msgbus/local/`，风扇控制命令、状态更新、仪表盘和审计订阅者。
- [后端](../msgbus/backends-example.md) — `riwo.example.msgbus.backends`，`examples/msgbus/backends.cpp` 和 `examples/msgbus/backends/`，使用本地或 UDP 后端传递遥测数据和告警状态。
- [主题状态](../msgbus/topic-state-example.md) — `riwo.example.msgbus.topic_state`，`examples/msgbus/topic_state.cpp` 和 `examples/msgbus/topic_state/`，复制状态、编辑冲突和新加入的客户端。

### [Toolkit](../modules/toolkit-index.md) <a name="toolkit"></a>

需要启用 `RIWO_BUILD_TOOLKIT=ON`。`config` 示例还需要 [System](../modules/system-index.md)。

- [参数解析](../toolkit/args-parser.md) — `riwo.example.toolkit.args_parser`，`examples/toolkit/args_parser.cpp`，全局选项和子命令。
- [INI 配置](../toolkit/ini-example.md) — `riwo.example.toolkit.ini`，`examples/toolkit/ini.cpp`，读取、更新和保存 INI 设置。
- [日志](../toolkit/logger-example.md) — `riwo.example.toolkit.logger`，`examples/toolkit/logger.cpp`，默认和具名日志记录器。
- [结构化日志](../toolkit/structured-logger-example.md) — `riwo.example.toolkit.structured_logger`，`examples/toolkit/structured_logger.cpp`，结构化 JSON Lines 日志和请求上下文。
- [观察者](../toolkit/observer-example.md) — `riwo.example.toolkit.observer`，`examples/toolkit/observer.cpp`，由 ID 标识的回调生命周期。
- [信号与槽](../toolkit/signal-slot-example.md) — `riwo.example.toolkit.signal_slot`，`examples/toolkit/signal_slot.cpp`，使用函数和 lambda 表达式作为槽。
- [模块生命周期](../toolkit/modules-example.md) — `riwo.example.toolkit.modules`，`examples/toolkit/modules/`，按依赖顺序启动模块、逆序关闭并处理回滚。
- [配置](../toolkit/config-example.md) — `riwo.example.toolkit.config`，`examples/toolkit/config.cpp`，从默认值、INI、环境变量和命令行读取分层配置。启用 [System](../modules/system-index.md) 后提供。

## 相关页面 <a name="related"></a>

- [构建并安装 Riwo](../getting-started/build-install.md) 介绍模块选项和构建配置。
- [Core 模块](../modules/core-index.md) 提供 Core 概念、教程、示例和 API 参考入口。
- [示例说明（英文）](../../../../examples/README.md)列出运行参数、默认端口和副作用。
