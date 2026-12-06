# HTTP

[User guide](README.md) · [简体中文](../zh_CN/http.md)

HTTP builds clients, servers, and streaming exchanges. Configure `RIWO_BUILD_HTTP=ON`, keep System and Crypto enabled, and link `Riwo::http` in applications that include `<riwo/http.h>`. The following workflow uses plain HTTP/1.1 and the [example build](build.md#enable-the-module-you-want-to-try).

## Start a server, then make a request

~~~sh
cmake --build build --config Release --target riwo.example.http.server riwo.example.http.client_sync
./build/output/examples/http/server 8080 http1
~~~

Leave the server running. In a second terminal at the repository root, run:

~~~sh
./build/output/examples/http/client_sync 'http://127.0.0.1:8080/hello/Riwo?tag=guide'
~~~

The client prints `HTTP status: 200` and `Hello, Riwo! (1 tags)`. Replace `Riwo` to change the route's name parameter, and remove the query to see the tag count change. When finished with the examples, stop the server with Ctrl+C. [Server source](../../examples/http/server.cpp) · [Client source](../../examples/http/client_sync.cpp)

~~~mermaid
sequenceDiagram
    participant A as Client
    participant B as HTTP server
    A->>B: GET /hello/Riwo?tag=guide
    B->>B: Match route and read name and tag
    B-->>A: Response head with status 200
    B-->>A: Response body
    A->>A: Read body through end of message
~~~

## Use the client in your own program

Link this example with `Riwo::http` and run it against the same server. Direct connections in this example make the result independent of terminal proxy settings. For the shipped client, add `127.0.0.1` to `NO_PROXY` or `no_proxy` when your shell configures proxies.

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

`get` obtains a reply head. Its error indicates transport or operation failure. A reply may carry status 404 with no I/O error. Run `read_all` separately and check its result. Keeping the reply alive while reading keeps the body reader available. For a large body, use the advanced streaming example to read in chunks or save to a file.

## Read a server handler and troubleshoot

The shipped server registers a GET handler for `/hello/{name}` with `on_request`. A handler receives a server exchange. It reads `path_parameter("name")` and query parameters from that exchange, then sends a response. Change the URL to `/missing` to observe the default 404 path.

| Symptom | First check |
| --- | --- |
| Connection refused | The server is still running on the same port as the client URL. |
| Server cannot bind | Use a free port in the server command and update the client URL. |
| Request works but reads fail or the reply is too large | The head and body complete separately. Check the body error and choose streaming for large bodies. |

[Coroutine HTTP client](../../examples/http/client_awaitable.cpp) · [Streaming and retry](advanced/http.md) · [Server routing and middleware](advanced/http-server.md)
