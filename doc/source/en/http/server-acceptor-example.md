This example replaces the HTTP server's default acceptor with an adapter that logs each accepted peer endpoint.

## What this example does {#what-it-does}

`tracing_acceptor` owns a TCP acceptor, accepts a socket asynchronously, prints the remote endpoint, and passes the socket back through `basic_acceptor_wrap`. The HTTP handler responds to `GET /` with a short greeting. The CMake target is `riwo.example.http.server_acceptor`, built from `examples/http/server_acceptor.cpp` and linked to `riwo.http`.

{{snippet:http.server-acceptor.tracing}}

## Build and run {#build-and-run}

[HTTP]({{page:module.http}}) requires the [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}) modules. The following profile selects HTTP/1.1 without optional HTTP/2, TLS, or compression support.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_acceptor --parallel
./build-http-example/output/examples/http/server_acceptor 8086
```

For Visual Studio, run `build-http-example/output/examples/http/Release/server_acceptor.exe` with the same arguments. For a shared build, add `build-http-example/output/bin/Release` to `PATH`.

The optional first argument sets the listening port and defaults to `8086`. In another terminal, request the root route with `curl http://127.0.0.1:8086/`.

## Follow the control flow {#control-flow}

1. `tracing_acceptor` adapts the TCP accept operation to the type expected by `basic_acceptor_wrap`.
2. The HTTP server wraps the supplied acceptor and registers a handler for `GET /`.
3. The handler writes the greeting, while the custom acceptor logs the peer address for each new connection.

The server prints `Listening on http://127.0.0.1:8086`. A request prints an `Accepted` line with the client endpoint and returns `Hello from a custom acceptor`. Consult {{page:module.http}} for the HTTP server and transport customization overview.

## Related pages {#related}

- {{page:examples.catalog}} lists all HTTP example targets.
- {{page:module.http}} describes HTTP configuration and server abstractions.
- {{page:http.first-client}} demonstrates the standard server and client flow.
