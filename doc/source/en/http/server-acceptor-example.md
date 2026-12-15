This example replaces the HTTP server's default acceptor with an adapter that logs each accepted peer endpoint.

## What this example does <a name="what-it-does"></a>

`tracing_acceptor` owns a TCP acceptor, accepts a socket asynchronously, prints the remote endpoint, and passes the socket back through `basic_acceptor_wrap`. The HTTP handler responds to `GET /` with a short greeting. The CMake target is `riwo.example.http.server_acceptor`, built from `examples/http/server_acceptor.cpp` and linked to `riwo.http`.

<!-- snippet:http.server-acceptor.tracing -->
[`examples/http/server_acceptor.cpp`](../../../../examples/http/server_acceptor.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) requires the [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md) modules. The following profile selects HTTP/1.1 without optional HTTP/2, TLS, or compression support.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_acceptor --parallel
./build-http-example/output/examples/http/server_acceptor 8086
```

For Visual Studio, run `build-http-example/output/examples/http/Release/server_acceptor.exe` with the same arguments. For a shared build, add `build-http-example/output/bin/Release` to `PATH`.

The optional first argument sets the listening port and defaults to `8086`. In another terminal, request the root route with `curl http://127.0.0.1:8086/`.

## Follow the control flow <a name="control-flow"></a>

1. `tracing_acceptor` adapts the TCP accept operation to the type expected by `basic_acceptor_wrap`.
2. The HTTP server wraps the supplied acceptor and registers a handler for `GET /`.
3. The handler writes the greeting, while the custom acceptor logs the peer address for each new connection.

The server prints `Listening on http://127.0.0.1:8086`. A request prints an `Accepted` line with the client endpoint and returns `Hello from a custom acceptor`. Consult [HTTP Module](../modules/http-index.md) for the HTTP server and transport customization overview.

## Related pages <a name="related"></a>

- [Examples by module](../examples/catalog.md) lists all HTTP example targets.
- [HTTP Module](../modules/http-index.md) describes HTTP configuration and server abstractions.
- [Build your first HTTP client](first-client.md) demonstrates the standard server and client flow.
