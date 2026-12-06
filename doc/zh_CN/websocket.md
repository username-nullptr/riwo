# WebSocket

[入门手册](README.md) · [English](../en/websocket.md)

同时配置 `RIWO_BUILD_HTTP=ON` 和 `RIWO_BUILD_WEBSOCKET=ON`。引入 `<riwo/websocket.h>` 并链接 `Riwo::websocket`。从通过 HTTP/1.1 打开的本地回显开始。

## 运行回显配对示例

~~~sh
cmake --build build --config Release --target riwo.example.websocket.server riwo.example.websocket.client
./build/output/examples/websocket/server 8085 http1
~~~

在另一个终端运行客户端：

~~~sh
./build/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
~~~

输出依次包含 `Connected with HTTP/1.1 Upgrade`、`Subprotocol: riwo.echo.v1`、`Echo: hello from websocket` 和 `Clean close: true`。客户端终端如果设置了代理变量，将 `127.0.0.1` 加入 `NO_PROXY` 或 `no_proxy`。

~~~mermaid
sequenceDiagram
    participant C as 客户端
    participant S as 回显服务端
    C->>S: 打开 /echo 并提议 riwo.echo.v1
    S-->>C: 接受连接并选择子协议
    C->>S: 发送一条文本消息
    S-->>C: 回显消息
    C->>S: 关闭帧
    S-->>C: 关闭应答
~~~

## 打开、发送、接收与关闭

以下程序复用同一个服务端，关闭本地示例的代理环境读取，收到回显后打印 `first echo`。客户端提议示例服务端要求的子协议。

~~~cpp
#include <riwo/websocket.h>
#include <iostream>
#include <string>

int main()
try {
    namespace ws = riwo::websocket;
    ws::client_config config;
    config.http.proxy.use_environment = false;
    ws::client client(config);

    ws::connect_request request;
    request.endpoint = "ws://127.0.0.1:8085/echo";
    request.subprotocols = {"riwo.echo.v1"};

    auto stream = client.open(std::move(request));
    stream.write_text("first echo");
    auto echoed = stream.read<std::string>();
    std::cout << echoed.body << '\n';
    return stream.close().clean ? 0 : 1;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 2;
}
~~~

`open` 完成握手并返回流，`write_text` 发送文本消息，`read<std::string>` 取得完整消息。同一时刻只保持一个读操作。关闭时，先等待关闭结果再销毁流。长期运行的异步服务若需要处理控制帧或消息，应持续推进读循环。

| 现象 | 优先检查 |
| --- | --- |
| 握手前打开失败 | 端点、端口及回环地址是否直连。 |
| 握手被拒绝 | 检查路由及子协议提议。示例要求 `riwo.echo.v1`。 |
| 已连接后会话结束 | 查看读或关闭操作的错误和 `close_info`，按进阶手册配置心跳和重试。 |

[回显客户端](../../examples/websocket/client.cpp) · [回显服务端](../../examples/websocket/server.cpp) · [会话生命周期进阶](advanced/websocket.md)
