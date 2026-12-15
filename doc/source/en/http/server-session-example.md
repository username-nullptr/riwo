This example uses an HTTP session to retain a visit counter across requests that carry the same session cookie.

## What this example does <a name="what-it-does"></a>

The target `riwo.example.http.server_session` builds `examples/http/server_session.cpp` and links `riwo.http`. The `GET /session` handler obtains the request session, increments its `visits` attribute, and adds an `example` attribute. The response includes the session ID and visit count. The session cookie lets a browser or cookie-aware client send the same session back on the next request.

<!-- snippet:http.server-session.visit-counter -->
[`examples/http/server_session.cpp`](../../../../examples/http/server_session.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) requires [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md). Configure with optional HTTP/2, TLS, and compression disabled, build the target, and start it on port `8082`.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_session --parallel
./build-http-example/output/examples/http/server_session 8082
```

For Visual Studio, run `build-http-example/output/examples/http/Release/server_session.exe` with the same arguments. For a shared build, add `build-http-example/output/bin/Release` to `PATH`.

The optional first argument is the port and defaults to `8082`. Use curl's cookie jar to preserve the server-issued cookie and observe the counter increment.

```sh
curl -c cookies.txt -b cookies.txt http://127.0.0.1:8082/session
curl -c cookies.txt -b cookies.txt http://127.0.0.1:8082/session
```

## Follow the control flow <a name="control-flow"></a>

1. The server binds to IPv4 and registers `GET /session`.
2. The request handler calls `exchange.session()`, reads `visits` or starts at zero, increments it, then stores both session attributes.
3. The response prints the session's ID and incremented visit count. A request with the same cookie retrieves the same session state.

The server prints `Listening on http://127.0.0.1:8082/session`. Each response contains a generated session identifier and `Visits: 1`, then `Visits: 2` when the client reuses its cookie jar. The related API is `server_exchange::session()` and the session attribute accessors, covered by [HTTP Module](../modules/http-index.md).

## Related pages <a name="related"></a>

- [Examples by module](../examples/catalog.md) lists HTTP examples and target names.
- [HTTP Module](../modules/http-index.md) describes the HTTP server and session facilities.
- [Build your first HTTP client](first-client.md) introduces a local HTTP request and response.
