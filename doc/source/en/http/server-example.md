This example runs a small HTTP server with routes for greetings, request-body echo, cookies, and streamed responses.

## What this example does {#what-it-does}

The server binds IPv4 loopback on port `8080` by default. It registers `GET /hello/{name}`, `POST /echo`, `GET /login`, `GET /whoami`, and `GET /stream`. The hello route reads a path parameter and repeated `tag` query parameters. The echo route returns the request body with status 201. The stream route writes three chunks and finishes with the `X-Chunk-Count` trailer.

The runnable source is [`examples/http/server.cpp`]({{repo:examples/http/server.cpp}}). The route excerpt is extracted from that source.

{{snippet:http.server.hello-route}}

## Build and run {#build-and-run}

The CMake target is `riwo.example.http.server` and it links `riwo.http`. [HTTP]({{page:module.http}}) requires the [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}) modules. This profile uses HTTP/1.1 and disables HTTP/2, TLS, and compression. Run the commands from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server --parallel
./build-http-example/output/examples/http/server 8080 http1
```

On Windows with Visual Studio, run `build-http-example\output\examples\http\Release\server.exe 8080 http1` and add the build's `output\bin\Release` directory to `PATH` when using shared libraries. The port is the first optional argument and the protocol policy is the second. `auto`, `http1`, and, when HTTP/2 support is enabled, `http2` are accepted.

## Follow the control flow {#control-flow}

1. The program parses the port and protocol policy, creates `server_config`, and binds the server to IPv4.
2. The route table matches method and path, then each coroutine reads request data from `server_exchange` and sends a response.
3. The server starts listening and enters Riwo's global event loop with `riwo::exec()`.

The startup message is `Listening on http://127.0.0.1:8080 (http1)`. Send a request with `curl "http://127.0.0.1:8080/hello/Riwo?tag=one&tag=two"` to receive `Hello, Riwo! (2 tags)`. A POST to `/echo` returns the submitted body with status 201. A GET to `/stream` returns `first`, `second`, and `third` lines and the trailer `X-Chunk-Count: 3`.

The route registration and request exchange APIs are described by the {{page:module.http}} page and the {{page:http.first-client}} tutorial.

## Related pages {#related}

- {{page:examples.catalog}} lists all HTTP examples and their build targets.
- {{page:module.http}} explains HTTP module options and protocol support.
- {{page:http.first-client}} walks through a local client and server request.
