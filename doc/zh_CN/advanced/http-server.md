# HTTP 服务端路由、中间件与文件

[进阶手册](README.md) · [English](../../en/advanced/http-server.md)

## 按路径和方法选择处理器

路由先比较路径的具体程度，再在最具体的路径候选中匹配方法。字面路径 `/items/recent` 优先于 `/items/{id}`。即使后者接受 POST，如果字面路径只接受 GET，POST `/items/recent` 仍走 405 分支。同一路径显式注册的 HEAD 优先于 GET 回退。默认处理流程可对未知路径返回 404，对不支持的方法返回带 `Allow` 的 405。

~~~mermaid
flowchart TB
    Request["请求目标和方法"] --> Path["选择最具体的路径"]
    Path --> Method{"路径匹配？"}
    Method -->|是| Pick{"方法匹配或 HEAD 回退？"}
    Method -->|否| Miss["404 分支"]
    Pick -->|是| Run["运行中间件和处理器"]
    Pick -->|否| Denied["405 分支，带 Allow"]
~~~

用 `{name}` 捕获一个非空路径段。需要匹配较宽的路径范围时，再使用 * 和 ?。用 `exchange.path_parameter("id")` 取路径参数，用 `exchange.query_parameters().find_all("tag")` 取重复的查询参数。处理器可在读取正文前校验参数并返回 400。运行 `server 8080 http1`，然后请求 `/hello/Riwo?tag=x&tag=y`，正文会显示 `Hello, Riwo! (2 tags)`。

## 由中间件提前完成请求

将下列程序编译为 `guarded_server` 并链接 `Riwo::http`。路由中间件要求 `X-Report-Format` 请求头值为 `text`。启动后发送下列三条请求，分别观察中间件和方法匹配的结果。

~~~cpp
#include <riwo/http.h>
#include <iostream>
#include <memory>

namespace http = riwo::http;

class require_format final : public http::middleware {
public:
    riwo::awaitable<bool> before(http::server_exchange &exchange) override
    {
        if (exchange.request().headers.find_first("X-Report-Format").value_or("") == "text")
            co_return false;

        co_await exchange.respond({http::status::bad_request},
            "Supply X-Report-Format: text\n", riwo::use_awaitable);
        co_return true;
    }
};

int main(int argc, const char *argv[])
try {
    const auto port = static_cast<std::uint16_t>(argc > 1 ? std::stoul(argv[1]) : 8081);
    riwo::io_context_t io;
    http::server service(io);
    service.bind({riwo::ip_type::v4, port})
        .on_request<http::method::get>("/report",
            [](http::server_exchange &exchange) -> riwo::awaitable<void> {
                co_await exchange.respond("Report ready\n", riwo::use_awaitable);
            },
            std::make_shared<require_format>())
        .start();
    io.run();
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
~~~

~~~sh
curl -i http://127.0.0.1:8081/report
curl -i -H "X-Report-Format: text" http://127.0.0.1:8081/report
curl -i -X POST http://127.0.0.1:8081/report
~~~

三条请求依次返回带格式提示的 400、正文为 `Report ready` 的 200，以及 `Allow` 包含 GET 的 405。若 Windows Shell 设置了同名别名，可用 curl.exe。

通过 use 注册的全局中间件先于路由中间件执行。`before` 返回 true 表示该钩子负责完成响应，后续 `before` 和处理器会跳过。正常完成时，已经进入的钩子按逆序运行 `after`，包括提前结束处理的那个。`after` 的返回值会被忽略。标准异常导致调用链退出时，尚未退出的中间件按逆序收到 `exception`，返回 true 表示已处理该异常。只在 `response_started()` 为 false 时开始一份替代响应。`controller` 将钩子和 `service` 方法放在同一个对象中。多个请求重叠时，确保注册的中间件和控制器安全访问共享状态。

## 在多个请求中复用应用会话

启动 `server_session 8082`。用 curl 保存一次会话 Cookie，然后在下一条请求中带回。

~~~sh
curl -c cookies.txt http://127.0.0.1:8082/session
curl -b cookies.txt http://127.0.0.1:8082/session
~~~

两次应得到相同的 Session ID，访问次数依次为 `Visits: 1` 和 `Visits: 2`。另一次不带 Cookie 的请求会独立计数。示例递增分读写两步，如果多条请求并发访问同一计数，应由应用串行化更新。已有会话可用 `find_session()` 查找，需要按需创建时用 `session()`。`server_config.sessions` 管理有效期和 Cookie 名称、路径、Secure、HttpOnly、SameSite。默认有效期为 60 秒。部署通过 HTTPS 发送会话 Cookie 时启用 Secure。

## 提供范围下载和保存上传

准备至少 4 字节的 `sample.txt`，启动 `server_file sample.txt 8083 received.txt http1`。示例将下载目录设为 `server_config.resource_root`，上传写入单独配置的目标文件。

~~~sh
curl -i http://127.0.0.1:8083/download
curl -i -H "Range: bytes=0-3" http://127.0.0.1:8083/download
curl -i -H "If-None-Match: INSERT_ETAG" http://127.0.0.1:8083/download
curl -i --data-binary "@sample.txt" http://127.0.0.1:8083/upload
~~~

第三条请求填入第一次响应的完整 `ETag`，包括引号。依次观察完整的 200、带 Content-Range 和 4 字节正文的 206、无正文的 304，以及返回已保存字节数的 201。`respond_file` 检查请求条件并发送选定范围。`save_file` 将请求正文读入指定的文件。实际上传可先写临时文件，在读完并校验后发布到正式位置。如果下载路径来自请求，调用文件接口前需要校验应用允许的目录和文件名。

[HTTP 服务端示例](../../../examples/http/server.cpp) · [控制器示例](../../../examples/http/server_aop.cpp) · [会话示例](../../../examples/http/server_session.cpp) · [文件示例](../../../examples/http/server_file.cpp) · [HTTP 设计](../detail/http.md)
