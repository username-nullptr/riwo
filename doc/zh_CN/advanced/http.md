# HTTP 接入规则

[进阶手册](README.md) · [English](../../en/advanced/http.md)

## 发请求前选择承载方式

| 端点 | 自动策略 | 显式选择 |
| --- | --- | --- |
| 明文 TCP | 客户端默认用 HTTP/1.1，具备能力的服务端可探测 HTTP/2 前言。 | 在 `protocol_policy` 要求 `v1` 或 `v2`。明文 HTTP/2 使用 prior knowledge，两端选择相容策略。 |
| TLS | 可用时通过 ALPN 协商，客户端默认校验对端。 | 配置受信 CA 或服务端证书和私钥。TLS 上的 HTTP/2 需要 nghttp2 和 OpenSSL。 |
| 代理或自定义传输 | 默认读取代理环境。HTTP 正向代理、TLS CONNECT、SOCKS5 采用不同建连路径。 | 用 `client_config.proxy` 显式设置。受控本地接入可关闭 `use_environment`，或通过 `no_proxy` 指定直连端点。 |

应用负责创建连接时，使用传输及 acceptor 扩展接口。示例分别提供无套接字 connector 和自定义 TCP acceptor。 [接入自定义传输和接收器](http-transport.md) · [构建能力](build.md)

## 读流式响应直到消息边界

用 `server 8080 http1` 启动 [HTTP 服务端示例](../../../examples/http/server.cpp)，再将以下程序链接 `Riwo::http`。程序读取 `/stream` 的三行正文，随后输出 `Chunks: 3`。客户端选用直连，终端代理设置不会改动本地流程。

~~~cpp
#include <riwo/http.h>
#include <array>
#include <iostream>

int main(int argc, const char *argv[])
try {
    namespace http = riwo::http;

    http::client_config config;
    config.proxy.use_environment = false;
    config.reply_limits.max_body_size = 64 * 1024;
    http::client client(config);

    auto reply = client.get(argc > 1 ? argv[1] : "http://127.0.0.1:8080/stream");
    if (reply.status().code() != 200) {
        std::cerr << "HTTP " << reply.status().code() << '\n';
        reply.body().discard();
        return 1;
    }

    std::array<char, 1024> chunk {};
    for (;;) {
        auto result = reply.body().read_some(asio::buffer(chunk));
        std::cout.write(chunk.data(), static_cast<std::streamsize>(result.bytes));
        if (result.eof)
            break;
    }

    auto trailers = reply.body().trailers();
    if (auto count = trailers.find_first("X-Chunk-Count"))
        std::cout << "Chunks: " << *count << '\n';
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 2;
}
~~~

同一次读可能既有字节又有 EOF，先处理这些字节。响应头先于完整正文交付。I/O 成功也可能得到非成功 HTTP 状态，之后读正文仍可能失败。小正文可用 `read_all`，较大正文可用 `read_some` 或 `save_file`，无需处理的小响应可用 `discard`。丢弃有独立字节上限。无法在预算内排空时取消并等待清理。HTTP/1 排空后还要满足 framing 和连接策略才能复用。HTTP/2 可结束单流，其他流继续运行。

默认缓冲正文最多 8 MiB，丢弃最多 1 MiB，按需设置 `max_body_size` 限制入站正文。启用自动解压时也要检查展开后的预算。在途读取保留借用的缓冲区和响应对象，同一 reader 的操作按顺序发起。

## 选择上传与响应的 framing

- `request::set_body` 和 `set_borrowed_body` 都借用输入缓冲区，直到操作完成。大正文使用 `set_file` 或正文源。若自定义 source 声明可重放，rewind 后应复原位置和原始字节。
- Exchange 可通过 `respond` 发送有界正文，也可声明流式 `body_spec`，使用 writer 分块输出并调用 `finish`。响应头发出前声明 trailer 名，结束时交付实际值。用流能力查询判断协议支持情况。
- 文件接口提供条件请求和范围操作。请求派生路径应在应用控制的目录内解析并校验。分别用状态和字段识别全量、局部及未修改的资源。现有文件示例展示 `200`、`206` 和 `304`。

[消息限制](../../../riwo/http/protocol/limits.h) · [客户端文件示例](../../../examples/http/client_file.cpp) · [服务端文件示例](../../../examples/http/server_file.cpp)

## 选择客户端调用并逐段上传

| 操作 | 调用完成时可用 | 适用场景 |
| --- | --- | --- |
| `send(request)`、`get`、`post` | 响应头及仍可读的 reader | 请求正文已知，需要逐段读取或丢弃响应 |
| `fetch(request)` | 响应头及完整缓冲的正文 | 大小受限、可一次读完的响应 |
| `open(request, body_spec)` | 请求 writer 和响应 reader | 增量上传、显式指定正文定界或接管通道 |

~~~mermaid
sequenceDiagram
    participant C as 调用方
    participant E as 交换对象
    participant S as 服务端
    C->>E: 用正文规格 open
    E->>S: 发送请求头
    C->>E: request_body.write
    C->>E: request_body.finish
    E->>S: 结束请求正文
    C->>E: wait_reply
    S-->>E: 响应头和正文
    E-->>C: 状态及可读正文
~~~

继续运行 `server 8080 http1`，将下列程序链接 `Riwo::http`。程序向 `/echo` 分两段上传，检查 HTTP 201 后打印 `stream-body`。

~~~cpp
#include <riwo/http.h>
#include <array>
#include <iostream>
#include <string_view>

int main(int argc, const char *argv[])
try {
    namespace http = riwo::http;
    http::client_config config;
    config.proxy.use_environment = false;
    config.reply_limits.max_body_size = 4096;
    http::client client(config);

    auto exchange = client.open(http::method::post,
        argc > 1 ? argv[1] : "http://127.0.0.1:8080/echo",
        http::body_spec::streaming());
    auto &writer = exchange.request_body();
    (void)writer.write(riwo::buffer(std::string_view{"stream-"}));
    (void)writer.write(riwo::buffer(std::string_view{"body"}));
    writer.finish();

    const auto head = exchange.wait_reply();
    if (head.status != http::status::created) {
        std::cerr << "HTTP " << head.status.code() << '\n';
        exchange.reply_body().discard();
        return 1;
    }

    std::array<char, 256> bytes {};
    for (;;) {
        const auto part = exchange.reply_body().read_some(asio::buffer(bytes));
        std::cout.write(bytes.data(), static_cast<std::streamsize>(part.bytes));
        if (part.eof)
            break;
    }
    std::cout << '\n';
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 2;
}
~~~

使用 `open` 时，调用方负责生成正文并决定本次交换是否重试或跟随重定向。下文的自动重试和重定向由高层客户端在代为发送请求时执行。最后一次写入后调用 `finish`，已知长度的 writer 也遵循该顺序。如果服务端可能在上传还在生成时提前应答，需分别推进异步头部等待和写入循环。遇到提前拒绝时，按需取消剩余上传工作并观察两项操作的完成结果。

### 上传 multipart 正文并保留 Cookie

用 `multipart_form` 生成相互匹配的 boundary 和 Content-Type。下列片段使用同一个客户端，`/echo` 回显序列化后的表单。

~~~cpp
http::multipart_form form;
form.add_field("title", "report")
    .add_file("attachment", "summary.txt", "complete\n", "text/plain");

auto bytes = form.body();
http::request upload(http::method::post, "http://127.0.0.1:8080/echo");
upload.headers().set("Content-Type", form.content_type());
upload.set_body(riwo::buffer(std::string_view{bytes}));
auto reply = client.fetch(std::move(upload));
~~~

`bytes` 要保持有效直到 `fetch` 完成。实现表单接收处理器时，应先设置合适的正文上限，再缓冲并调用 `parse_multipart_form`。返回的各 part 持有自己的数据。若要把提交的文件名用于路径，先校验文件名。

后续请求需要沿用 Cookie 时，可复用同一客户端或共享其 Cookie jar。将本机回环地址加入 `NO_PROXY` 后运行 `client_cookies http://127.0.0.1:8080`。示例从 `/login` 跳转到 `/whoami`，打印最终状态、服务端的 Cookie 检查结果和保存的 Cookie 数量。

[Multipart API](../../../riwo/http/protocol/multipart.h) · [Cookie 示例](../../../examples/http/client_cookies.cpp) · [代理示例](../../../examples/http/proxy_client.cpp)

## 设定阶段时限、重试和重定向

| 控制项 | 约束对象 |
| --- | --- |
| `pool_wait` 和池上限 | 接纳等待时长及异步打开的排队量。默认最多四个会话、1024 个异步等待者，空闲保留 60 秒。分桶还区分协议、代理与 TLS 身份。 |
| `connect` 和 `header` | 建连与等待消息头。 |
| `body_idle` | 正文无进展的间隔。业务要求规定整笔操作的结束时间时，安排覆盖重试及文件处理的应用时限。 |
| 重试策略 | 默认两次尝试，要求幂等方法、有安全重试的交付证据，且正文源可重放。 |
| 重定向策略 | 默认五跳，HTTPS 降级 HTTP 禁用，跨源时移除特定凭据。保留方法和正文时，正文源须可重放。 |

分别检查传输错误、应用状态以及出站进展。可重试的传输失败有明确的交付条件。业务状态可能已经变化时，通过幂等约定或查询结果决定下一步。保留正文源和底层资源直到完成，包括允许的重试。 [交付状态和重试设计](../detail/http.md#客户端请求池和交付状态)

## 完成服务端工作并关闭

正式接收请求前注册路由、中间件和配置。校验路径及查询参数，显式响应并结束流式正文。处理器尚未开始响应时可进入默认响应路径。使用应用会话接口管理与 Cookie 关联的状态，它与传输连接有各自的寿命。

关闭时停止接纳新业务，为在途 exchange 和正文操作安排结束或取消。在所属执行器调用服务端 `stop`，驱动执行器直到接入和连接清理完成。有必须交付的业务响应时，在停止现有会话前由应用协调排空。 [路由、中间件、会话和文件](http-server.md) · [公共执行规则](io-model.md) · [HTTP 设计](../detail/http.md)
