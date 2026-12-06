# HTTP

[入门手册](README.md) · [English](../en/http.md)

HTTP 提供客户端、服务端和流式交换。构建时设 `RIWO_BUILD_HTTP=ON` 并启用 System 与 Crypto，应用引入 `<riwo/http.h>` 并链接 `Riwo::http`。以下流程使用明文 HTTP/1.1 和[示例构建](build.md#为教程开启需要的模块)。

## 先启动服务端，再发请求

~~~sh
cmake --build build --config Release --target riwo.example.http.server riwo.example.http.client_sync
./build/output/examples/http/server 8080 http1
~~~

保持服务端运行，再开一个终端进入仓库根目录：

~~~sh
./build/output/examples/http/client_sync 'http://127.0.0.1:8080/hello/Riwo?tag=guide'
~~~

客户端打印 `HTTP status: 200` 和 `Hello, Riwo! (1 tags)`。修改 `Riwo` 可更改路由的名称参数，去掉查询部分可以看到 tag 计数变化。运行结束后用 Ctrl+C 停止服务端。 [服务端源码](../../examples/http/server.cpp) · [客户端源码](../../examples/http/client_sync.cpp)

~~~mermaid
sequenceDiagram
    participant A as 客户端
    participant B as HTTP 服务端
    A->>B: GET /hello/Riwo?tag=guide
    B->>B: 匹配路由并读取 name 和 tag
    B-->>A: 响应头和状态 200
    B-->>A: 响应正文
    A->>A: 读正文到消息结束
~~~

## 在自己的程序里使用客户端

将以下程序链接 `Riwo::http`，仍使用刚才的服务端。程序直连本地，终端代理不会影响本例。运行仓库自带客户端时，如果终端设置了代理，将 `127.0.0.1` 加入 `NO_PROXY` 或 `no_proxy`。

~~~cpp
#include <riwo/http.h>
#include <iostream>

int main()
{
    riwo::http::client_config config;
    config.proxy.use_environment = false;
    riwo::http::client client(config);

    riwo::error_code error;
    auto reply = client.get("http://127.0.0.1:8080/hello/Riwo", error);
    if (error) {
        std::cerr << "Request: " << error.message() << '\n';
        return 1;
    }

    std::cout << "HTTP status: " << reply.status().code() << '\n';
    const auto body = reply.read_all(error);
    if (error) {
        std::cerr << "Body: " << error.message() << '\n';
        return 2;
    }
    if (!body.empty())
        std::cout.write(reinterpret_cast<const char *>(body.data()),
            static_cast<std::streamsize>(body.size()));
    return reply.status().code() == 200 ? 0 : 3;
}
~~~

`get` 先取得响应头，错误码反映请求操作是否失败。客户端可成功取得状态为 404 的响应。再单独运行 `read_all` 并检查结果。读正文时保留响应对象及其 reader。正文较大时，按进阶示例分块读取或保存到文件。

## 阅读服务端处理器并排查问题

仓库里的服务端用 `on_request` 为 `/hello/{name}` 注册 GET 处理器。处理器收到 server exchange，从中取出 `path_parameter("name")` 和查询参数，再发送响应。将路径改成 `/missing` 可看到默认 404 路径。

| 现象 | 优先检查 |
| --- | --- |
| 连接被拒绝 | 服务端是否仍运行，端口是否和 URL 一致。 |
| 服务端启动时绑定失败 | 改用空闲端口，同时更新客户端 URL。 |
| 请求成功，但读取失败或正文太大 | 头部与正文分别完成。查看正文错误，大正文切换到流式读取。 |

[协程 HTTP 客户端](../../examples/http/client_awaitable.cpp) · [流式正文与重试](advanced/http.md) · [服务端路由和中间件](advanced/http-server.md)
