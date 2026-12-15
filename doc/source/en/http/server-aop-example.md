This example combines route middleware with a controller object to show where cross-cutting request handling and endpoint behavior fit into a server.

## What this example does <a name="what-it-does"></a>

The target `riwo.example.http.server_aop` is built from `examples/http/server_aop.cpp` and links `riwo.http`. The `/hello` route uses `request_log`, whose `before()` and `after()` hooks print the request target. The `/controller` route delegates to a `greeting_controller` object that sends a text response.

<!-- snippet:http.server-aop.middleware -->
[`examples/http/server_aop.cpp`](../../../../examples/http/server_aop.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) requires the [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md) modules. Configure the example with optional HTTP/2, TLS, and compression disabled, then start the server on port `8081`.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_aop --parallel
./build-http-example/output/examples/http/server_aop 8081
```

For Visual Studio, run `build-http-example/output/examples/http/Release/server_aop.exe` with the same arguments. For a shared build, add `build-http-example/output/bin/Release` to `PATH`.

The first optional argument overrides the port. Try both handlers from another terminal.

```sh
curl http://127.0.0.1:8081/hello
curl http://127.0.0.1:8081/controller
```

## Follow the control flow <a name="control-flow"></a>

1. The server registers `/hello` with a middleware instance and `/controller` with a controller instance.
2. For `/hello`, the middleware prints `before: /hello`, the route sends `Hello through middleware`, then the middleware prints `after: /hello`.
3. For `/controller`, Riwo calls `greeting_controller::service()`, which sends `Hello from a controller`.

The process prints `Listening on http://127.0.0.1:8081` at startup. Both middleware hooks return `false`, allowing normal route processing to continue. The extension points are `riwo::http::middleware`, `riwo::http::controller`, and `server::on_request`, described in [HTTP Module](../modules/http-index.md).

## Related pages <a name="related"></a>

- [Examples by module](../examples/catalog.md) lists all HTTP example targets.
- [HTTP Module](../modules/http-index.md) covers the HTTP server API and module requirements.
- [Build your first HTTP client](first-client.md) shows a client request against a Riwo server.
