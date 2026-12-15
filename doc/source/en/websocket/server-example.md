This example runs the server side of the WebSocket echo pair. It accepts connections at `/echo`, requires the `riwo.echo.v1` subprotocol, and echoes text and binary frames.

## What this example does <a name="what-it-does"></a>

The CMake target `riwo.example.websocket.server` builds `examples/websocket/server.cpp` and links `riwo.websocket`. The service binds IPv4 loopback, registers an asynchronous connection handler, and reports server errors to standard error. Its default port is `8085` and its default HTTP protocol policy is `auto`.

The upgrade options require the `riwo.echo.v1` subprotocol. The handler reads messages until the peer closes and writes each message back using its original text or binary type:

<!-- snippet:websocket.server.subprotocol -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

<!-- snippet:websocket.server.echo-handler -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

[WebSocket](../modules/websocket-index.md) requires [HTTP](../modules/http-index.md), [Crypto](../modules/crypto-index.md), and [System](../modules/system-index.md). Configure cleartext HTTP/1.1 and disable optional HTTP/2, TLS, and compression dependencies:

```sh
cmake -S . -B build-websocket-server -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF -DRIWO_WEBSOCKET_ZLIB_SUPPORT=OFF
cmake --build build-websocket-server --config Release --target riwo.example.websocket.server --parallel
./build-websocket-server/output/examples/websocket/server 8085 http1
```

The arguments are `[port] [auto|http1|http2]`. With the profile above, use `auto` or `http1`. `http2` is accepted only when HTTP/2 support was configured with a compatible nghttp2 package. On Windows with Visual Studio, add `--config Release` and run `build-websocket-server\output\examples\websocket\Release\server.exe 8085 http1`. Add the matching `output\bin\Release` directory to `PATH` for shared-library builds.

The server prints a listening line similar to `WebSocket echo server: ws://127.0.0.1:8085/echo (protocol policy: http1)` and continues until interrupted. Run the [client example](echo-example.md) in another terminal to exercise the echo handler.

## Follow the control flow <a name="control-flow"></a>

1. The program parses the optional port and protocol requirement, then creates an IPv4 TCP acceptor and WebSocket server.
2. It registers `/echo` with upgrade options that require `riwo.echo.v1`. Connections without that subprotocol are rejected during negotiation.
3. The coroutine reads frames. Text frames are written with `write_text()`, and binary frames are written with `write_binary()`. A read error ends the handler.
4. The default route closes unknown WebSocket paths with a policy-violation close frame. The server starts listening and runs the I/O context.

The related client sends `hello from websocket` and receives the same text. Closing the client stream normally ends its server-side read loop. HTTP/2 Extended CONNECT requires a build with HTTP/2 support. This example uses a plain TCP acceptor, so its `ws://` endpoint does not provide TLS.

## Related pages <a name="related"></a>

- [WebSocket echo example](echo-example.md) builds the client and runs a complete echo round trip.
- [WebSocket Module](../modules/websocket-index.md) describes WebSocket setup and its HTTP dependency.
- [Examples by module](../examples/catalog.md) indexes every example target.
