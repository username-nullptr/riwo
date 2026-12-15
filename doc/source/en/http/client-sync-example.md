This example builds the synchronous HTTP client and sends a GET request to the local Riwo HTTP server. The server and client are separate programs so you can inspect the request and response workflow.

## What this example does <a name="what-it-does"></a>

The client uses `riwo::http::client::get()` to request `/hello/Riwo`, checks the error code, reads the complete response body, and prints the HTTP status and body. The server route reads the `{name}` path parameter and counts `tag` query parameters.

The runnable source files are [`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp) and [`examples/http/server.cpp`](../../../../examples/http/server.cpp). The request and route code below is extracted from those files.

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

<!-- snippet:http.server.hello-route -->
[`examples/http/server.cpp`](../../../../examples/http/server.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

This example requires the [HTTP](../modules/http-index.md), [Crypto](../modules/crypto-index.md), and [System](../modules/system-index.md) modules. The commands below use cleartext HTTP/1.1 and turn off HTTP/2, TLS, and compression so the local run does not need nghttp2, OpenSSL, or zlib. Run them from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

Configure a fresh build directory and build both programs:

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client_sync --parallel
```

Open one terminal and start the server on port 8080:

```sh
./build-http-example/output/examples/http/server 8080 http1
```

On Windows with a Visual Studio multi-configuration generator, add the configuration directory to the paths and add the output directory to `PATH` when using shared libraries:

```powershell
$env:PATH = ".\build-http-example\output\bin\Release;.\build-http-example\output\bin;$env:PATH"
.\build-http-example\output\examples\http\Release\server.exe 8080 http1
```

In a second terminal, run the client. Its optional first argument overrides the default URL `http://127.0.0.1:8080/hello/Riwo`:

```sh
./build-http-example/output/examples/http/client_sync
./build-http-example/output/examples/http/client_sync "http://127.0.0.1:8080/hello/Riwo?tag=one&tag=two"
```

The corresponding Windows command for the default URL is:

```powershell
.\build-http-example\output\examples\http\Release\client_sync.exe
```

Single-configuration generators omit the `Release` directory. Add `--config Release` to the build command for Visual Studio and omit it when invoking a single-configuration generator if desired.

## Follow the control flow <a name="control-flow"></a>

1. `client_sync.cpp` selects its default URL unless an argument is supplied, creates an HTTP client, and passes an error-code object to `get()`.
2. The client returns immediately with an error message and status 1 if the request fails. It performs the same check after reading the response body.
3. On success, it prints the status code and response text. The default request reaches the server's `GET /hello/{name}` route with `name` equal to `Riwo` and no `tag` query values.
4. The server responds with status 200 and a text body. A request with two `tag` values reports `(2 tags)`.

For the default URL, expect output similar to:

```text
HTTP status: 200
Hello, Riwo! (0 tags)
```

If the client cannot connect, start the server first and check that both programs use the same port. When local requests are routed through a proxy, add `127.0.0.1` to `NO_PROXY` or `no_proxy`. The HTTP tutorial explains HTTP/2, TLS, and compression options in more detail at [Build your first HTTP client](first-client.md).
