This example combines route middleware with a controller object to show where cross-cutting request handling and endpoint behavior fit into a server.

## What this example does {#what-it-does}

The target `riwo.example.http.server_aop` is built from `examples/http/server_aop.cpp` and links `riwo.http`. The `/hello` route uses `request_log`, whose `before()` and `after()` hooks print the request target. The `/controller` route delegates to a `greeting_controller` object that sends a text response.

{{snippet:http.server-aop.middleware}}

## Build and run {#build-and-run}

[HTTP]({{page:module.http}}) requires the [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}) modules. Configure the example with optional HTTP/2, TLS, and compression disabled, then start the server on port `8081`.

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

## Follow the control flow {#control-flow}

1. The server registers `/hello` with a middleware instance and `/controller` with a controller instance.
2. For `/hello`, the middleware prints `before: /hello`, the route sends `Hello through middleware`, then the middleware prints `after: /hello`.
3. For `/controller`, Riwo calls `greeting_controller::service()`, which sends `Hello from a controller`.

The process prints `Listening on http://127.0.0.1:8081` at startup. Both middleware hooks return `false`, allowing normal route processing to continue. The extension points are `riwo::http::middleware`, `riwo::http::controller`, and `server::on_request`, described in {{page:module.http}}.

## Related pages {#related}

- {{page:examples.catalog}} lists all HTTP example targets.
- {{page:module.http}} covers the HTTP server API and module requirements.
- {{page:http.first-client}} shows a client request against a Riwo server.
