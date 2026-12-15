## 概述 <a name="overview"></a>

HTTP transport 和 session 接口将协议处理连接到 socket 或自定义传输层。大多数应用直接使用 `basic_client` 和 `basic_server`；需要接入自定义连接层时再实现这些抽象。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/transport/connector.h>` 使用连接器和已协商传输。会话抽象声明在 `<riwo/http/session.h>` 中。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 行为 <a name="behavior"></a>

## 声明 <a name="declarations"></a>

以下条目说明连接策略、传输连接器、协商传输对象和会话声明。

## 客户端传输层 <a name="client-transport"></a>

### `riwo::http::connect_request` <a name="connect-request"></a>

<!-- signature:riwo.http.connect-request -->

描述一次连接，包括 scheme、主机、端口、协议策略、代理和 TLS 策略、deadline 及可选的本地绑定地址。默认连接 deadline 为 30 秒。自定义连接器按值接收该对象，因此可以在异步连接期间保留它。

### 代理和 TLS 策略 <a name="connection-policies"></a>

### `riwo::http::proxy_type` <a name="proxy-type"></a>

<!-- signature:riwo.http.proxy-type -->

选择 `automatic`、`http` 或 `socks5` 作为转发代理类型。`automatic` 让连接器根据代理 URL 推断协议。

### `riwo::http::proxy_policy` <a name="proxy-policy"></a>

<!-- signature:riwo.http.proxy-policy -->

配置显式转发代理、环境变量代理发现、排除规则和可选凭据。默认启用环境变量代理发现。此策略会复制到连接请求。

### `riwo::http::tls_policy` <a name="tls-policy"></a>

<!-- signature:riwo.http.tls-policy -->

指定可选的证书颁发机构文件并控制对端验证。验证默认开启，关闭后不会认证对端证书。

### `riwo::http::basic_transport_connector` <a name="transport-connector"></a>

<!-- signature:riwo.http.transport-connector -->

实现此接口以向 `basic_client` 提供自定义传输层。`connect()` 完成时返回 `basic_negotiated_transport`。可选的同步路径 `connect_sync()` 在不支持时可以返回错误。`cancel()` 取消待处理的连接操作。连接器具有自己的执行器关联，返回的流必须使用客户端要求的执行器特化。

### `basic_transport_connector::connect()` <a name="connector-connect"></a>

<!-- signature:riwo.http.transport-connector.connect -->

接收一个连接请求和完成处理器。成功时处理器会收到 stream、选定的 HTTP 协议、元数据以及传输层握手读取到的后续字节。失败时应先检查错误，再访问结果。

### `basic_negotiated_transport` <a name="negotiated-transport"></a>

<!-- signature:riwo.http.negotiated-transport -->

将字节流和选定的 HTTP 协议与传输元数据、预读输入放在一起。将连接交给协议 session 时必须保留 `initial_input`，其中可能已经包含第一个 HTTP 字节。

### `transport_connector` <a name="transport-connector-alias"></a>

<!-- signature:riwo.http.transport-connector.alias -->

`basic_transport_connector` 的默认执行器特化。

## 会话 <a name="sessions"></a>

### `riwo::http::client_session` <a name="client-session"></a>

<!-- signature:riwo.http.client-session -->

表示可打开请求 stream 的客户端协议 session。HTTP/1 通常只能同时处理一个 exchange，多路复用协议则可能提供更多容量。`try_reserve_stream()` 在打开 stream 前预留容量，响应边界确定后通过 `release_stream(reusable)` 归还。`graceful_shutdown()` 开始排空 session。

### `riwo::http::client_session::open()` <a name="client-session-open"></a>

<!-- signature:riwo.http.client-session.open -->

根据请求头和消息体 framing 打开 stream。成功时完成处理器会收到 `session_stream`。`basic_client` 会管理 session，并在 exchange 生命周期中调用容量预留和释放钩子，因此应用代码通常不直接调用此方法。

### `riwo::http::session_stream` <a name="session-stream"></a>

<!-- signature:riwo.http.session-stream -->

表示协议 session 上的单次 exchange。它提供解析后的请求、入站和出站消息体状态、响应操作、信息响应以及可选的双向升级。`reusable()` 和 `delivery()` 分别报告协议是否可以复用 stream 以及请求的发送状态。调用 `cancel()` 取消此 exchange。

### `basic_client_exchange` <a name="client-exchange"></a>

<!-- signature:riwo.http.client-exchange -->

应用需要直接流式发送或升级为双向协议时，`basic_client::open()` 会返回 exchange。通过 `request_body()` 写请求，使用 `wait_reply()` 获取响应头，再从 `reply_body()` 读取响应体。升级成功后，`release_duplex()` 将协议无关的双向 channel 转移给调用方。使用 `cancel()` 取消未完成的 exchange。

## 错误 <a name="errors"></a>

连接和会话操作会通过完成令牌报告解析、代理、TLS、传输层、协议协商及取消错误。

## 相关页面 <a name="related"></a>

- [HTTP 请求与响应](client-api.md)
- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 自定义传输示例](transport-example.md)
- [WebSocket 服务端路由与握手](../websocket/server-api.md)
