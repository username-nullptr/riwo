This example builds the WebSocket echo server and client. The client negotiates a required subprotocol, sends one text message, reads the echoed frame, and closes the stream normally.

## What this example does <a name="what-it-does"></a>

The server accepts WebSocket connections at `/echo` and requires the `riwo.echo.v1` subprotocol. Its handler reads frames until the stream closes and echoes text and binary messages using the corresponding frame type. The client connects to `ws://127.0.0.1:8085/echo`, requests the subprotocol, writes `hello from websocket`, reads the response, and sends a normal close frame.

The runnable sources are [`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp) and [`examples/websocket/client.cpp`](../../../../examples/websocket/client.cpp). The excerpts below show subprotocol negotiation, the server's echo handler, and the client exchange.

<!-- snippet:websocket.server.subprotocol -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

<!-- snippet:websocket.server.echo-handler -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

<!-- snippet:websocket.client.text-roundtrip -->
[`examples/websocket/client.cpp`](../../../../examples/websocket/client.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

[WebSocket](../modules/websocket-index.md) requires [HTTP](../modules/http-index.md), [Crypto](../modules/crypto-index.md), and [System](../modules/system-index.md). These commands configure a cleartext HTTP/1.1 build and disable HTTP/2, TLS, and compression. Run them from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

Configure a fresh build directory and build the server and client targets:

```sh
cmake -S . -B build-websocket-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF -DRIWO_WEBSOCKET_ZLIB_SUPPORT=OFF
cmake --build build-websocket-example --config Release --target riwo.example.websocket.server riwo.example.websocket.client --parallel
```

Open one terminal and start the server on port 8085:

```sh
./build-websocket-example/output/examples/websocket/server 8085 http1
```

For a Visual Studio multi-configuration build on Windows, include the `Release` directory in the executable paths. Add the build output directory to `PATH` when running a shared-library build:

```powershell
$env:PATH = ".\build-websocket-example\output\bin\Release;.\build-websocket-example\output\bin;$env:PATH"
.\build-websocket-example\output\examples\websocket\Release\server.exe 8085 http1
```

In a second terminal, connect the client to the echo route:

```sh
./build-websocket-example/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
```

The Windows command for a Visual Studio Release build is:

```powershell
.\build-websocket-example\output\examples\websocket\Release\client.exe ws://127.0.0.1:8085/echo http1
```

Single-configuration generators omit the `Release` directory. The server accepts an optional port and protocol policy. The client accepts an optional endpoint and requires the `http1` or `http2` policy argument when supplied.

## Follow the control flow <a name="control-flow"></a>

1. The server constructs an HTTP acceptor and WebSocket service, binds the selected port, and registers `/echo` as its connection route.
2. The upgrade options advertise `riwo.echo.v1` and require that subprotocol. A client that does not negotiate it cannot use this echo route.
3. After the handshake, the server reads messages with an awaitable operation. It exits the loop when the read reports an error, and writes each received text or binary payload with the same message type.
4. The client selects its endpoint and HTTP protocol requirement, sends the requested subprotocol, writes one text frame, and reads one frame from the stream.
5. The client prints the negotiated protocol, subprotocol, and echoed body, then sends a normal close frame and reports whether the close was clean.

For the commands above, expect output similar to:

```text
Connected with HTTP/1.1 Upgrade
Subprotocol: riwo.echo.v1
Echo: hello from websocket
Clean close: true
```

`http2` is available only when the build enables HTTP/2 with a compatible nghttp2 package. `wss://` also requires a TLS-capable acceptor and certificate policy. Enabling OpenSSL alone does not configure the example server's plain TCP acceptor for TLS. See the [WebSocket tutorial](echo.md) for the protocol and optional dependency details.
