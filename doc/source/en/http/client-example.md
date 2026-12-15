This example runs buffered and streaming HTTP requests against the local Riwo HTTP server. It demonstrates response bodies and HTTP trailers with HTTP/1.1, and also sends a compression example when HTTP zlib support is enabled.

## What this example does <a name="what-it-does"></a>

`riwo.example.http.client` is built from `examples/http/client.cpp`. It sends a buffered `POST /echo`, then reads a streaming `GET /stream` response and prints the `X-Chunk-Count` trailer. When `RIWO_HTTP_ZLIB_SUPPORT` is enabled, it also requests `/large` and reports the decoded body size.

The example uses `riwo::http::client::fetch()` for the buffered exchange, `send()` and `read_all()` for the streamed response, and `body().trailers()` to read trailing fields. Its source excerpt is extracted from the runnable program.

<!-- snippet:http.client.buffered-and-streaming -->
[`examples/http/client.cpp`](../../../../examples/http/client.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

The target links `riwo.http`, which requires the [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md) modules. Configure from the repository root with CMake 3.23 or newer and a supported C++20 compiler. The following profile uses cleartext HTTP/1.1 and disables optional HTTP/2, TLS, and compression dependencies.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client --parallel
```

Start the server in one terminal. It serves `/echo` and `/stream` on port 8080.

```sh
./build-http-example/output/examples/http/server 8080 http1
```

Run the client in another terminal. Its arguments are `[base-url] [auto|http1|http2]`. The default base URL is `http://127.0.0.1:8080`.

```sh
./build-http-example/output/examples/http/client http://127.0.0.1:8080 http1
```

For a Visual Studio Release build, prepend the matching Riwo runtime directory to `PATH` when using shared libraries, then run `build-http-example\output\examples\http\Release\client.exe http://127.0.0.1:8080 http1`. Add `--config Release` to the build command. Single-configuration generators omit `Release` from the executable path.

## Follow the control flow <a name="control-flow"></a>

The server returns the POST body with status 201. For the sample payload, the first lines are:

```text
POST /echo [HTTP/1.1] -> 201
hello from http
GET /stream [HTTP/1.1] -> 200
first
second
third
Trailer X-Chunk-Count: 3
```

1. The first request adds a text content type and an example header, then buffers the echoed response.
2. The second request obtains a streaming response, reads it to EOF, and then accesses its trailer field.
3. If HTTP zlib support was enabled at configure time, the client also prints the status and byte count for the automatically decoded `/large` response.

The byte count and protocol labels depend on the response and negotiated protocol. The tutorial at [Build your first HTTP client](first-client.md) explains the HTTP build switches and server configuration.

## Related pages <a name="related"></a>

- [HTTP Module](../modules/http-index.md) describes HTTP module dependencies and optional features.
- [Examples by module](../examples/catalog.md) indexes the other HTTP targets.
