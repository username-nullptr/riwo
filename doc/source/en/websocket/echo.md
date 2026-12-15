This tutorial builds the WebSocket echo example pair. The client performs an HTTP/1.1 Upgrade, negotiates the `riwo.echo.v1` subprotocol, sends one text message, and closes the stream cleanly.

## Before you start {#before-you-start}

Use a C++20 compiler supported by Riwo and CMake 3.23 or newer. Start in the repository root. [WebSocket]({{page:module.websocket}}) depends on [HTTP]({{page:module.http}}), which in turn depends on [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}).

The commands below select cleartext HTTP/1.1 and turn off optional compression. `RIWO_HTTP2_SUPPORT=OFF` avoids nghttp2. `RIWO_OPENSSL_SUPPORT=OFF` keeps this example on `ws://`; enabling OpenSSL alone does not turn the example server into a TLS listener. `RIWO_WEBSOCKET_ZLIB_SUPPORT=OFF` avoids zlib. [WebSocket]({{page:module.websocket}}) compression is enabled when this option is on, or inherited when [HTTP]({{page:module.http}}) zlib support is on.

## Steps {#steps}

### 1. Configure the WebSocket examples {#configure-build}

Use a new build directory so that cached [HTTP]({{page:module.http}}) and [WebSocket]({{page:module.websocket}}) options do not affect this run.

```sh
cmake -S . -B build-websocket -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF -DRIWO_WEBSOCKET_ZLIB_SUPPORT=OFF
```

### 2. Build the echo pair {#build-examples}

Build the two targets provided by `examples/CMakeLists.txt`.

```sh
cmake --build build-websocket --config Release --target riwo.example.websocket.server riwo.example.websocket.client --parallel
```

### 3. Start the echo server {#start-server}

Open a terminal in the repository root and bind the server to port 8085. Passing `http1` selects the HTTP/1.1 Upgrade handshake.

```sh
./build-websocket/output/examples/websocket/server 8085 http1
```

On Windows with a multi-configuration generator such as Visual Studio, the `Release` configuration appears in the output path. Single-configuration generators omit that directory. Add the shared-library directory to `PATH` when the build is shared.

```powershell
$env:PATH = ".\build-websocket\output\bin\Release;.\build-websocket\output\bin;$env:PATH"
.\build-websocket\output\examples\websocket\Release\server.exe 8085 http1
```

Keep this terminal running. The server accepts only `/echo` and requires the `riwo.echo.v1` subprotocol.

### 4. Connect and exchange a message {#run-client}

In a second terminal, pass the endpoint and the same `http1` policy to the client.

```sh
./build-websocket/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
```

For the Visual Studio Release build in PowerShell, run the client from its configuration-specific directory.

```powershell
.\build-websocket\output\examples\websocket\Release\client.exe ws://127.0.0.1:8085/echo http1
```

The client requests `riwo.echo.v1`, writes `hello from websocket`, reads one text frame, and then sends a normal close frame.

### Negotiate a subprotocol {#negotiate-subprotocol}

The server requires the subprotocol before accepting the `/echo` connection. The [upgrade options]({{api:riwo.websocket.upgrade-options}}) specify the required subprotocol.

{{snippet:websocket.server.subprotocol}}

### Read and echo messages {#echo-messages}

The connection handler gets the [stream]({{api:riwo.websocket.stream}}) from its [accept result]({{api:riwo.websocket.accept-result}}) and reads messages until the stream reports an error. It sends text and binary messages back with the matching frame type.

{{snippet:websocket.server.echo-handler}}

### Send a text message {#send-message}

The client sets the subprotocol in its [connect request]({{api:riwo.websocket.connect-request}}), calls [open()]({{api:riwo.websocket.client.open}}), writes one text frame, and reads the server's response. The excerpt comes from `examples/websocket/client.cpp`.

{{snippet:websocket.client.text-roundtrip}}

## Verify the result {#verify}

The server prints a listening message similar to `WebSocket echo server: ws://127.0.0.1:8085/echo (protocol policy: http1)`. The client reports `Connected with HTTP/1.1 Upgrade`, `Subprotocol: riwo.echo.v1`, `Echo: hello from websocket`, and `Clean close: true`. The runnable sources are [the WebSocket server]({{repo:examples/websocket/server.cpp}}) and [the WebSocket client]({{repo:examples/websocket/client.cpp}}).

When HTTP/2 support is available, the same pair can use Extended CONNECT. Reconfigure with a compatible nghttp2 package and `RIWO_HTTP2_SUPPORT=ON`, then pass `http2` to both programs.

```sh
./build-websocket/output/examples/websocket/server 8085 http2
./build-websocket/output/examples/websocket/client ws://127.0.0.1:8085/echo http2
```

Without OpenSSL, this HTTP/2 mode is cleartext prior knowledge. A `wss://` endpoint needs a TLS-capable transport and certificate policy. The example server shown here binds a plain TCP acceptor, so enabling `RIWO_OPENSSL_SUPPORT=ON` is a build prerequisite for TLS integration but is not by itself a complete WSS configuration.

## Troubleshooting {#troubleshooting}

- If CMake rejects [WebSocket]({{page:module.websocket}}), confirm `RIWO_BUILD_HTTP=ON`, `RIWO_BUILD_CRYPTO=ON`, and `RIWO_BUILD_SYSTEM=ON`. WebSocket cannot be enabled without [HTTP]({{page:module.http}}).
- If the targets are missing, configure with `RIWO_BUILD_EXAMPLES=ON`. The targets are `riwo.example.websocket.server` and `riwo.example.websocket.client`.
- If the client cannot connect, start the server first and make sure both commands use port 8085 and the `/echo` path. Choose another free port and pass it to both programs when needed.
- If the client reports a subprotocol or handshake error, use the endpoint and `http1` policy exactly as shown. The server requires `riwo.echo.v1` and the example client sends it automatically.
- If local connections go through a proxy, add `127.0.0.1` to `NO_PROXY` or `no_proxy`.
- If Windows cannot load a Riwo DLL, prepend `build-websocket/output/bin` or its configuration-specific equivalent to `PATH`.
- The `http2` policy is compiled only when `RIWO_HTTP2_SUPPORT` resolves to enabled. `RIWO_HTTP2_SUPPORT=ON` requires a compatible nghttp2 package. `AUTO` enables HTTP/2 only when that package is detected, so inspect the CMake configure output before using `http2`.
- Compression requires zlib. Set `RIWO_WEBSOCKET_ZLIB_SUPPORT=ON` for per-message deflate, or enable `RIWO_HTTP_ZLIB_SUPPORT` and let WebSocket inherit it. Keep both options off for the dependency-free commands in this tutorial.

## Related pages {#related}

- {{page:module.websocket}} describes WebSocket handshakes, compression, and the HTTP dependency.
- {{page:module.http}} documents HTTP/2, TLS, and transport options shared by WebSocket.
- {{page:cmake.options}} lists the CMake switches used by this tutorial.
