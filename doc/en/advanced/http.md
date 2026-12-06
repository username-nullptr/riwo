# HTTP integration rules

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/http.md)

## Choose the carrier before sending

| Endpoint | Automatic policy | Explicit selection |
| --- | --- | --- |
| Plain TCP | Clients use HTTP/1.1. A capable server can detect the HTTP/2 connection preface. | Require `v1` or `v2` in `protocol_policy`. Plain HTTP/2 uses prior knowledge. Select compatible policies at both ends. |
| TLS | Client and server use ALPN where available. The client verifies peers by default. | Configure CA trust or server credentials. HTTP/2 over TLS needs nghttp2 and OpenSSL. |
| Proxy or custom transport | Proxy environment lookup is enabled by default. HTTP forward proxy, CONNECT for TLS, and SOCKS5 have different connection paths. | Set `client_config.proxy` for explicit routing. Disable `use_environment` for controlled local integration or set `no_proxy` for direct endpoints. |

Use the transport and acceptor extension interfaces when the application owns connection creation. The examples show a socket-free connector and a custom TCP acceptor. [Custom transport and acceptor setup](http-transport.md) · [Build capabilities](build.md)

## Read a streamed reply to its boundary

Start the [HTTP server example](../../../examples/http/server.cpp) with `server 8080 http1`. Compile this program against `Riwo::http`. It streams the `/stream` route and prints three lines of body followed by `Chunks: 3`. The client selects a direct connection so shell proxy variables cannot change the local workflow.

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

Process the bytes returned in the same read as EOF. Headers arrive before all body bytes. A successful I/O operation can deliver a non-success HTTP status, and the body's later reads can still fail. Use `read_all` for bounded small payloads, `read_some` or `save_file` for larger streams, and `discard` for an unwanted small reply. Discard has its own byte limit. If the body cannot be drained in scope, cancel and let the stream finish cleanup. A drained HTTP/1 exchange can be reused when framing and connection policy allow it. HTTP/2 can close one stream while unrelated streams continue.

Default message limits allow up to 8 MiB for a buffered body and 1 MiB to discard. Set `max_body_size` for an incoming body limit where appropriate. With auto decompression, check the expanded size budget too. Keep each borrowed read buffer and reply alive through completion. Serialize operations on a reader.

## Choose upload and response framing

- `request::set_body` and `set_borrowed_body` borrow the buffer through the operation. Use `set_file` or a body source for larger data. A custom source must restore its position and exact bytes on rewind if marked replayable.
- An exchange can send a bounded body with `respond`, or declare a streaming `body_spec`, write with the body writer, then `finish`. Declare trailer names before headers and supply the actual trailer values at finish. Check the stream capabilities for your protocol.
- File download helpers handle conditional/range workflows. When adapting file routes to paths from requests, resolve and validate under an application-controlled directory. Use the response status and headers to distinguish full data, partial data, and an unmodified resource. The shipped file pair demonstrates `200`, `206`, and `304`.

[Body limits](../../../riwo/http/protocol/limits.h) · [Client file example](../../../examples/http/client_file.cpp) · [Server file example](../../../examples/http/server_file.cpp)

## Choose a client operation and stream an upload

| Operation | Ready on completion | Use it for |
| --- | --- | --- |
| `send(request)`, `get`, `post` | Response head and live reader | A known request body with a response you might stream or discard |
| `fetch(request)` | Response head and buffered body | A small response within the configured limit |
| `open(request, body_spec)` | Request writer and reply reader | Incremental upload, explicit framing, or channel adoption |

~~~mermaid
sequenceDiagram
    participant C as Caller
    participant E as Exchange
    participant S as Server
    C->>E: open with body specification
    E->>S: Send request head
    C->>E: request_body.write
    C->>E: request_body.finish
    E->>S: End request body
    C->>E: wait_reply
    S-->>E: Reply head and body
    E-->>C: Status and readable body
~~~

Keep `server 8080 http1` running. Link this program to `Riwo::http`. It sends two upload parts to `/echo`, expects HTTP 201, and prints `stream-body`.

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

With `open`, the caller owns body production and any retry or redirect decisions for the exchange. The retry and redirect loop described below applies when the higher-level client drives the request. Always `finish` after the last write, including for a known-length writer. If your endpoint can reply while the upload is still being generated, coordinate an async wait for the head with the write loop. On an early rejection, cancel remaining upload work as needed and observe both completions.

### Send multipart data and carry cookies

Use `multipart_form` to generate a matching boundary and Content-Type. The following fragment uses the same client and receives the serialized form back from `/echo`.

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

Keep `bytes` valid through the `fetch` completion. When implementing a receiving handler, select an appropriate body limit before buffering and calling `parse_multipart_form`. The returned parts own their data. Validate submitted filenames before using them in paths.

Reuse the client or share its cookie jar if a later request should use the same cookies. Run `client_cookies http://127.0.0.1:8080` with `NO_PROXY` set for loopback. The example follows `/login` to `/whoami` and prints the final status, the server's cookie check, and the cookie count.

[Multipart API](../../../riwo/http/protocol/multipart.h) · [Cookie example](../../../examples/http/client_cookies.cpp) · [Proxy example](../../../examples/http/proxy_client.cpp)

## Budget phase timing, retry, and redirect

| Control | What it constrains |
| --- | --- |
| `pool_wait` and pool bounds | Admission time and, for async opens, pending waiters. Defaults are four sessions, 1024 async waiters, and 60 seconds of idle retention. Buckets also distinguish protocol, proxy, and TLS identities. |
| `connect` and `header` | Connection setup and waiting for the head. |
| `body_idle` | Gaps in body progress. Use application deadlines when the whole business operation has a hard end time, including retries and file handling. |
| Retry policy | Default two attempts, idempotent methods, evidence the request was safely retryable, and replayability for any source. |
| Redirect policy | Default five hops, no automatic HTTPS-to-HTTP downgrade. An origin change removes selected credentials. If the method and body are preserved, the source must be replayable. |

Inspect transport errors separately from application status and partial send state. A retryable transport error can arrive before a request was processed. Use application idempotency or a status query when the business outcome may already have changed. Keep the body source and its backing resources through completion, including a permitted retry. [Delivery state and retry design](../detail/http.md#client-request-session-pool-and-delivery-state)

## Finish server work and shut down

Register routes, middleware, and settings before serving. Validate path/query input, respond deliberately, and finish streamed bodies. A handler leaving its response unstarted can reach the default response path. Use application-session methods to manage cookie-associated state. A request's application session has a different lifetime from its transport connection.

For shutdown, stop admitting new work and arrange completion or cancellation for in-flight exchanges and body operations. Call server `stop` on its ownership path and keep the executors running while accept and connection cleanup settle. Where the service must deliver queued business responses, coordinate that drain before stopping the listener's existing sessions. [Routes, middleware, sessions, and files](http-server.md) · [Public execution rules](io-model.md) · [HTTP design](../detail/http.md)
