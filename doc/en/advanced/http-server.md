# HTTP server routing, middleware, and files

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/http-server.md)

## Route by shape and method

The matcher ranks paths first and considers the method only for the most specific matches. A literal `/items/recent` wins over `/items/{id}`. If the literal accepts GET only, POST `/items/recent` reaches the 405 path even if a less specific route accepts POST. An explicit HEAD registration wins over the GET fallback for the same path. The default handlers can report 404 for an unknown path and 405 with `Allow` for a wrong method.

~~~mermaid
flowchart TB
    Request["Request target and method"] --> Path["Pick the most specific path"]
    Path --> Method{"A path matched?"}
    Method -->|Yes| Pick{"Method or HEAD fallback?"}
    Method -->|No| Miss["404 path"]
    Pick -->|Yes| Run["Run middleware and handler"]
    Pick -->|No| Denied["405 path with Allow"]
~~~

Use `{name}` to capture one non-empty path segment. Use * and ? only where a broader path is expected. Read the route value with `exchange.path_parameter("id")` and repeated query values with `exchange.query_parameters().find_all("tag")`. Application validation can return 400 before body I/O. To see both kinds of parameters, run `server 8080 http1` and request `/hello/Riwo?tag=x&tag=y`. The body is `Hello, Riwo! (2 tags)`.

## Short-circuit an exchange in middleware

Run this program as `guarded_server` and link it to `Riwo::http`. The per-route checker requires the `X-Report-Format` header with the value `text`. Run the three requests below against the server to see the middleware and method behavior.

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

The three responses should be 400 with the format hint, 200 with `Report ready`, and 405 with an `Allow` header that includes GET. On Windows use `curl.exe` if your shell aliases `curl`.

Global hooks registered with `use` run before per-route hooks. A `before` hook returning true takes responsibility for the response and skips the remaining `before` hooks and handler. Entered hooks run `after` in reverse order on the normal path, including the hook that stopped dispatch. The `after` return value is ignored. If a standard exception unwinds the chain, the remaining entered hooks are offered `exception` in reverse order. Returning true there marks it handled. Begin a replacement response only while `response_started()` is false. A `controller` combines hooks and the `service` method in one object. Give registered controllers and middleware safe access to shared state when exchanges overlap.

## Reuse an application session across requests

Start `server_session 8082` and ask curl to save then resend the session cookie.

~~~sh
curl -c cookies.txt http://127.0.0.1:8082/session
curl -b cookies.txt http://127.0.0.1:8082/session
~~~

The same Session ID should show `Visits: 1` then `Visits: 2`. A separate request without the cookie starts its own count. The illustrative increment is a read followed by a write. Use application-level serialization for a counter accessed by overlapping requests. Use `find_session()` to look up an existing session, and `session()` when the handler wants to create one on demand. Configure `server_config.sessions` for lifetime, cookie name, path, Secure, HttpOnly, and SameSite. The default lifetime is 60 seconds. Enable the Secure flag when a deployment serves the cookie over HTTPS.

## Serve ranges and save uploads

Create a `sample.txt` with at least four bytes and start `server_file sample.txt 8083 received.txt http1`. The example assigns the download directory to `server_config.resource_root` and stores uploads into a separately configured file.

~~~sh
curl -i http://127.0.0.1:8083/download
curl -i -H "Range: bytes=0-3" http://127.0.0.1:8083/download
curl -i -H "If-None-Match: INSERT_ETAG" http://127.0.0.1:8083/download
curl -i --data-binary "@sample.txt" http://127.0.0.1:8083/upload
~~~

Use the exact `ETag` from the first response, including its quotes, as the value in the third request. Compare a full 200, a 206 with Content-Range and four body bytes, a bodyless 304, and a 201 with the byte count saved. `respond_file` evaluates request conditions and serves the selected range. `save_file` drains the request body into the chosen destination. In a real upload handler, write to a temporary file and publish the destination only after completion and validation. If a download path comes from a request, enforce the application's allowed directory and filenames before calling the file helper.

[HTTP server example](../../../examples/http/server.cpp) · [Controller example](../../../examples/http/server_aop.cpp) · [Session example](../../../examples/http/server_session.cpp) · [File example](../../../examples/http/server_file.cpp) · [HTTP design](../detail/http.md)
