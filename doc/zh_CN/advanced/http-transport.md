# HTTP 自定义传输与离线协议引擎

[进阶手册](README.md) · [English](../../en/advanced/http-transport.md)

## 选择接入点

| 应用现有组件 | Riwo 接入点 | Riwo 负责的工作 |
| --- | --- | --- |
| 自有拨号器、内存连接或隧道字节流 | 向 `basic_client` 注入 `basic_transport_connector` | 会话、请求和响应流、客户端连接池 |
| 自有监听器或已接收的连接 | 将 `basic_acceptor_wrap` 传给 `basic_server` | 会话选择、交换对象、路由和正文处理 |
| 自己驱动所有 I/O 及协议字节 | 使用协议层 `connection_engine` | 解析、定界、动作和协议事件 |

## 为客户端接入字节流

~~~mermaid
sequenceDiagram
    participant C as HTTP 客户端
    participant D as 自定义连接器
    participant B as 字节流
    C->>D: 按目标和策略建立连接
    D-->>C: 字节流、协议和保留的输入
    C->>B: 写入请求字节
    C->>B: 读取响应字节
    B-->>C: 字节或终止错误
~~~

1. 实现 `get_executor`、`read_some`、`write`、`close`、`cancel` 和 `is_open`。`concepts::byte_stream_model` 会检查必需的异步签名。写入缓冲区应一直有效到操作完成。回传底层处理的字节数和错误，关闭或取消时让每项已有操作的处理器恰好完成一次。
2. 用 `make_byte_stream(stream)` 包装字节流，并放入连接器的协商结果。设置载体选中的协议，按需附上元数据和已读取的输入。预读字节只移交一次，待完成回调所需的缓冲区和连接状态都要保持有效。
3. 运行 `transport` 示例程序。它在内存载体上发送一条 GET，输出 `served without a socket` 和 `Captured request`。捕获内容应包含请求行及 `memory.example` 的 Host。示例使用异步客户端接口。支持同步客户端需要连接器和字节流同时实现对应的同步操作。

`connect_request` 携带目标、代理、协议、TLS、绑定地址及超时配置。使用自定义连接器时，由连接器执行实际协商。返回的协议和元数据要与实际连接一致，并按应用需求处理传入策略。例如内存测试可选 HTTP/1.1，TLS 载体要反映实际 TLS 和 ALPN 结果。

[字节流契约](../../../riwo/http/transport/byte_stream.h) · [连接器契约](../../../riwo/http/transport/connector.h) · [协商结果](../../../riwo/http/transport/negotiated_transport.h) · [传输示例](../../../examples/http/transport.cpp)

## 提供自定义接收器

服务端通过 `basic_acceptor_wrap` 接入监听器。`accept` 的处理器可收到已接收的套接字或协商完成的传输对象。传输对象可以附带已读取的字节。将 `cancel` 传递到监听器，使服务停止时释放待处理的接收操作。接收器所在执行器要运行到这些操作完成。

运行 `server_acceptor 8086`，然后请求 `http://127.0.0.1:8086/`。监听器会记录 Accepted 和对端地址，客户端会收到 `Hello from a custom acceptor`。接入自己的监听器时可从该示例开始修改。HTTP 处理器可以继续使用，由外围服务提供套接字或字节流。

[接收器包装](../../../riwo/http/server/acceptor_wrap.h) · [接收器示例](../../../examples/http/server_acceptor.cpp)

## 检查 TLS 和代理选择

用 `RIWO_OPENSSL_SUPPORT=ON` 构建，并为 `localhost` 准备 PEM 证书和私钥。运行 `https_server server.pem server-key.pem 8443 http1`，再使用签发该证书的测试 CA 运行下列命令。正文应为 `Hello over TLS`。

~~~sh
curl --noproxy "*" --cacert ca.pem https://localhost:8443/
~~~

Riwo 客户端需要显式提供 CA 时，设置 `client_config.tls.certificate_authority_file`。保持对端校验开启，使用证书上的主机名。两端都启用 HTTP/2 和 ALPN 时，服务端可用 `auto` 协商。应用要求 HTTP/2 时，两端可以显式要求 `v2`，并在响应或交换对象上检查 `selected_protocol()`。

| 代理配置 | 操作方式 |
| --- | --- |
| 环境变量选代理 | 保持 `use_environment` 开启。用 `NO_PROXY` 指定直连主机，按目标协议选择相应的代理环境变量。 |
| 为单次请求显式选代理 | 用 `request.set_proxy` 传入包含 `proxy_policy.forward_proxy` 的配置。需要绕过显式代理时设置 `proxy_policy.no_proxy`。环境变量 `NO_PROXY` 仅用于从环境选择的代理。 |
| HTTP 或 SOCKS5 承载 | 准备测试代理后运行 `proxy_client TARGET_URL PROXY_URL`。明文 HTTP 可使用绝对形式的请求目标。HTTPS 经 HTTP 代理时先用 CONNECT 建隧道，再协商 TLS。使用 `socks5://` 或显式指定代理类型可选择 SOCKS5。 |

在本地测试正向代理时，HTTP 目标可使用服务端示例的 `/hello/Proxy`。代理客户端打印最终状态和正文。无法建立连接或证书验证失败会通过操作错误返回。已连通的 HTTP 代理也可能返回非成功的 HTTP 状态。

[TLS 服务端示例](../../../examples/http/https_server.cpp) · [代理客户端示例](../../../examples/http/proxy_client.cpp) · [TLS 与代理策略](../../../riwo/http/transport/connect_options.h) · [构建能力](build.md)

## 按字节驱动离线引擎

运行 `protocol` 示例，客户端和服务端引擎直接交换输出字节。HTTP/1.1 会打印传输字节数和 200 状态。启用 HTTP/2 的构建还会打印一次对应协议的结果。

| 驱动步骤 | 要做的事 |
| --- | --- |
| 提交动作 | 构造带逻辑流标识的 `open_request_action` 或 `send_response_action`，检查 `submit` 的结果。 |
| 投递输入 | 用 `ingest` 投递已有字节，只移除 `ingest_result` 报告已消费的部分。保留暂停或分段输入后剩余的字节。正文事件可以借用输入缓冲区，需要带出事件回调时先复制。 |
| 拉取输出 | 引擎有输出时调用 `produce`，只转交报告生成的字节并保留对端尚未接收的部分。下一次读取、提交或输出处理后重新判断进度。 |
| 结束输入 | 底层读到 EOF 时调用 `finish_input`，处理返回的事件及剩余输出。一次操作暂时返回零字节时，驱动需要等其他输入或状态变化。 |

应用的缓冲区有容量上限时，可以在无法继续接收事件时返回 `event_flow::pause`。恢复时，从报告的消费长度之后继续投递。排查协议定界时，可改变同一输入的切分点，比较头部、正文字节和流结束事件是否一致。

[离线示例](../../../examples/http/protocol.cpp) · [引擎 API](../../../riwo/http/protocol/engine.h) · [事件与动作](../../../riwo/http/protocol/event.h) · [HTTP 分层设计](../detail/http.md)
