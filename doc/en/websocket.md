# WebSocket

[User guide](README.md) · [简体中文](../zh_CN/websocket.md)

Configure both `RIWO_BUILD_HTTP=ON` and `RIWO_BUILD_WEBSOCKET=ON`. Include `<riwo/websocket.h>` and link `Riwo::websocket`. Start with a local HTTP/1.1 echo connection.

## Run the echo pair

~~~sh
cmake --build build --config Release --target riwo.example.websocket.server riwo.example.websocket.client
./build/output/examples/websocket/server 8085 http1
~~~

In a second terminal, run the client:

~~~sh
./build/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
~~~

It prints `Connected with HTTP/1.1 Upgrade`, `Subprotocol: riwo.echo.v1`, `Echo: hello from websocket`, and `Clean close: true`. If the client terminal has proxy variables, include `127.0.0.1` in `NO_PROXY` or `no_proxy`.

~~~mermaid
sequenceDiagram
    participant C as Client
    participant S as Echo server
    C->>S: Open at /echo and offer riwo.echo.v1
    S-->>C: Accept and select the subprotocol
    C->>S: Send one text message
    S-->>C: Echo the message
    C->>S: Close frame
    S-->>C: Close reply
~~~

## Open, send, receive, and close

This program uses the same server, bypasses environment proxies for the local workflow, and prints `first echo` after reading the response. The client offers the subprotocol required by the example server.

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

`open` performs the handshake and returns the stream. `write_text` sends a text message, and `read<std::string>` returns a complete message. Keep one receive operation active at a time. When closing, wait for the close result before destroying the stream. A long-running asynchronous service should continue reading while it expects control traffic or messages.

| Symptom | First check |
| --- | --- |
| Open fails before the handshake | Endpoint, port, and local proxy bypass. |
| Handshake is rejected | Check the route and subprotocol offer. The example expects `riwo.echo.v1`. |
| The session ends after connection | Inspect the read/close error and `close_info`. Use the advanced guide to configure keepalive and retry. |

[Echo client](../../examples/websocket/client.cpp) · [Echo server](../../examples/websocket/server.cpp) · [Advanced session lifecycle](advanced/websocket.md)
