# WebSocket 会话规则

[进阶手册](README.md) · [English](../../en/advanced/websocket.md)

## 打开与协商

| 选择 | 应用配置 |
| --- | --- |
| HTTP/1.1 Upgrade | 用默认 WebSocket 承载连接 `ws://` 或 `wss://`。通过 `connect_request` 提供子协议和扩展。 |
| HTTP/2 Extended CONNECT | 两端都编入 HTTP/2，客户端显式要求 `v2`，对端须宣告 Extended CONNECT。独立 WebSocket 服务端会在 HTTP/2 上启用它。共享监听器时在 HTTP/2 服务设置中启用。 |
| TLS 与代理 | 通过 HTTP 客户端策略设置受信证书。终端配置了代理时，将回环地址加入 `no_proxy` 或关闭客户端读取代理环境。 |
| 独立或共享监听器 | 独立服务端选显式 `accept` 或注册处理器。HTTP 混合路由对 exchange 调用 `websocket::upgrade`。协程校验器和选择器使用异步升级。 |

需要压缩时在构建中启用 permessage-deflate，并由双方在握手中协商。接管后可从流读取已协商参数。`open_diagnostics` 保存端点及可用的握手响应和协议。提议被拒绝或代理故障可体现为 HTTP 响应，HTTP 协商前的失败则查看操作错误。

[客户端选项](../../../riwo/websocket/client.h) · [服务端选项](../../../riwo/websocket/server.h) · [回显示例](../../../examples/README.md#websocket)

## 读、写与关闭配合推进

| 操作 | 所有权与推进规则 |
| --- | --- |
| `read`、`read_frame`、`consume` | 共用一个在途读槽，分别取得完整消息、帧或分块 view。交付作用域外使用字节时先复制。 |
| `write_text`、`write_binary`、`write` | 串行推进帧写入，在配置限额内排队。借用数据保留到操作完成，遇到 `write_queue_full` 按背压处理。一读一写可以重叠。 |
| `write_frame` | 自行安排首帧 opcode 及续帧。让其他应用写入避开该序列。 |
| `wait_written` | 异步等待观察发起时已提交的写入前缀，结果与对端业务处理分别确认。 |
| `ping`、`pong` | 自动保活时保留在途读，以处理匹配 Pong 及控制回调。手动控制帧时将 `ping_interval` 设为零。控制载荷最多 125 字节。 |
| `close`、`wait_closed`、`shutdown` | Close 开始握手，`wait_closed` 观察终态，shutdown 拆除传输。检查 `close_info::clean`，驱动执行器直到清理完成。 |

默认单帧和完整消息各限 16 MiB，队列最多 64 个写操作和 64 MiB 待写载荷，Ping 间隔和关闭时限均为五秒。按实际消息大小、队列排空速度与解压后大小配置。满队列时减缓生产或暂停发起，观察已有写入完成后再继续。多个线程驱动同一上下文时，在同一个 strand 上发起和完成涉及同一流的操作。

接收循环与关闭同时进行时，用异步关闭并等待在途读和关闭分别完成。同步关闭可拒绝正在读写的流。各项操作完成前保留其流状态和捕获的输入缓冲区。

[流配置](../../../riwo/websocket/types.h) · [写入与关闭实现](../detail/websocket.md) · [执行器规则](io-model.md)

## 运行带有限打开重试的回显

先启动当前示例的 `server 8085 http1`，将以下程序链接 `Riwo::websocket`。客户端提议服务端的 `riwo.echo.v1` 子协议，最多打开两次。服务就绪时打印 `echo with retry` 并完成关闭。传入一个未监听的回环端口作为端点，可观察失败结果。

~~~cpp
#include <riwo/websocket.h>
#include <chrono>
#include <iostream>
#include <string>

using namespace std::chrono_literals;

riwo::awaitable<int> run_echo(asio::io_context &io, std::string endpoint)
{
    namespace ws = riwo::websocket;
    ws::client_config config;
    config.http.proxy.use_environment = false;
    config.handshake_timeout = 2s;
    ws::client client(io, config);

    ws::connect_request request;
    request.endpoint = endpoint;
    request.subprotocols = {"riwo.echo.v1"};

    ws::retry_open_options policy;
    policy.max_attempts = 2;
    policy.initial_delay = 50ms;
    policy.jitter = 0.0;
    auto [error, opened] = co_await ws::retry_open(
        client, std::move(request), policy, asio::as_tuple(riwo::use_awaitable)
    );
    if (error) {
        std::cerr << "Open failed after " << opened.attempts
                  << " attempt(s): " << error.message() << '\n';
        co_return 1;
    }

    co_await opened.stream.write_text("echo with retry", riwo::use_awaitable);
    auto message = co_await opened.stream.read<std::string>(riwo::use_awaitable);
    std::cout << message.body << '\n';

    const auto closed = co_await opened.stream.close(riwo::use_awaitable);
    co_return closed.clean ? 0 : 2;
}

int main(int argc, const char *argv[])
try {
    asio::io_context io;
    auto done = asio::co_spawn(io,
        run_echo(io, argc > 1 ? argv[1] : "ws://127.0.0.1:8085/echo"),
        riwo::use_future
    );
    io.run();
    return done.get();
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 3;
}
~~~

`retry_open` 的默认初始延时为 500 毫秒，后续按指数增长并受上限和抖动约束。默认决策会重试部分网络错误以及 HTTP 408、429 和 5xx，其余策略或校验错误交给调用方。次数为零表示无限尝试。有限次数与握手超时可共同约束打开的预算。需要刷新提议或请求凭据时使用工厂重载，用观察器记录尝试和等待。

成功打开后再断开时，由应用在收到终态后建立新流、恢复认证或订阅，并按业务回执决定哪些消息可以重发。

[重试选项](../../../riwo/websocket/retry.h) · [打开恢复用例](../../../test/functional/websocket/reliability.cpp)

## 共用 HTTP 监听器

同一个 HTTP 路由可以同时提供普通响应及 WebSocket 接入。用 `is_upgrade_request` 判断请求类型，用 `upgrade` 执行握手校验和通道接管。握手成功后，协程持有 WebSocket 流并用该流继续通信。

~~~mermaid
sequenceDiagram
    participant C as 客户端
    participant H as HTTP 路由
    participant W as WebSocket 流
    C->>H: 普通 GET
    H-->>C: 200 ready
    C->>H: 带 Upgrade 的 GET
    H->>W: 校验并接管通道
    W-->>C: 切换协议并交换消息
~~~

将下列程序编译为 `shared_listener` 并链接 `Riwo::websocket`。用它替换独立 echo 服务端。普通请求访问 `http://127.0.0.1:8085/echo` 可看到 `ready`。上文带重试的客户端可在同一个监听器打开 `ws://127.0.0.1:8085/echo`，仍会收到 `echo with retry`。从客户端提议中移除 `riwo.echo.v1` 可观察握手拒绝。

~~~cpp
#include <riwo/websocket.h>
#include <iostream>
#include <string>

namespace http = riwo::http;
namespace ws = riwo::websocket;

riwo::awaitable<void> handle(http::server_exchange &exchange)
{
    if (!ws::is_upgrade_request(exchange)) {
        co_await exchange.respond("ready\n", riwo::use_awaitable);
        co_return;
    }

    ws::upgrade_options options;
    options.supported_subprotocols = {"riwo.echo.v1"};
    options.require_subprotocol = true;
    auto [failure, accepted] = co_await ws::upgrade(exchange, std::move(options),
        asio::as_tuple(riwo::use_awaitable));
    if (failure) {
        std::cerr << "Upgrade: " << failure.message() << '\n';
        co_return;
    }

    for (;;) {
        auto [error, message] = co_await accepted.stream.read<std::string>(
            asio::as_tuple(riwo::use_awaitable));
        if (error)
            co_return;
        if (message.type == ws::message_type::text)
            co_await accepted.stream.write_text(message.body, riwo::use_awaitable);
        else
            co_await accepted.stream.write_binary(riwo::buffer(message.body), riwo::use_awaitable);
    }
}

int main(int argc, const char *argv[])
try {
    const auto port = static_cast<std::uint16_t>(argc > 1 ? std::stoul(argv[1]) : 8085);
    riwo::io_context_t io;
    http::server_config config;
    config.protocols.requirement = http::protocol_requirement::v1;
    http::server service(io, config);
    service.bind({riwo::ip_type::v4, port})
        .on_request<http::method::get>("/echo", handle)
        .start();
    io.run();
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
~~~

可用 `request_validator` 或 `origin_validator` 接入部署需要的校验策略。如果校验本身会挂起，将异步校验器和异步 `upgrade` 搭配使用。共用 HTTP/2 监听器时，在 HTTP 服务端配置中启用 `config.v2.enable_extended_connect`，为 WebSocket 路径注册 `CONNECT` 处理器，客户端显式选择 HTTP/2。只启用 HTTP/1 的构建可完整运行上面的例子。

## 分块处理大消息并限制待写量

如果不希望一次将整个消息保存在消息对象中，可用 `consume`。回调接收 `message_chunk`，包含借用的缓冲区、偏移量、首块和末块标记。读完一条消息后，操作返回完整的 `message_info`。需要交给异步下游时，先将分块复制到自有存储。尽量缩短回调中的解析或复制工作，因为回调也在推进本次读取。

有发送任务时保持读取操作运行。一起设置 `max_queued_write_bytes` 和 `max_queued_write_operations`，分别约束大消息和短消息突发。写队列满时暂停上游生产，等已有写入完成。异步 `wait_written` 可等待调用时已提交的写入。若要确认对端处理过消息，需要应用层应答。

使用 permessage-deflate 时，两端构建都需启用 zlib，客户端提议扩展，服务端将其加入支持列表。打开后查看协商结果，再决定是否要求压缩写入。自动模式还取决于 `stream_config.compression` 的消息大小阈值和文本/二进制开关。即使传输使用压缩，也要设定符合业务大小的接收消息上限。

[升级和校验 API](../../../riwo/websocket/server.h) · [流式接口](../../../riwo/websocket/stream.h) · [共用监听器及协商测试](../../../test/functional/websocket/client_server.cpp) · [压缩构建选项](build.md)
