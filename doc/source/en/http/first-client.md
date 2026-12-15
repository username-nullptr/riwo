This tutorial builds the HTTP example pair and sends a synchronous GET request to a local Riwo server. It keeps HTTP/2, TLS, and compression disabled so the first run has no optional protocol dependencies.

## Before you start <a name="before-you-start"></a>

Use a C++20 compiler supported by Riwo and CMake 3.23 or newer. Start in the repository root. The [build guide](../getting-started/build-install.md) explains the general build layout. [HTTP](../modules/http-index.md) depends on the [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md) modules, so this tutorial enables both explicitly.

The commands build cleartext HTTP/1.1. `RIWO_HTTP2_SUPPORT=OFF` avoids an nghttp2 dependency. `RIWO_OPENSSL_SUPPORT=OFF` keeps TLS out of this local example. `RIWO_HTTP_ZLIB_SUPPORT=OFF` avoids a zlib dependency. See the [HTTP module](../modules/http-index.md) and [CMake options](../cmake/options-reference.md) pages before changing these choices.

## Steps <a name="steps"></a>

### 1. Configure the HTTP examples <a name="configure-build"></a>

Use a new build directory. The explicit module switches make the dependency chain visible and prevent values cached by an earlier configure from being reused.

```sh
cmake -S . -B build-http -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
```

### 2. Build the server and synchronous client <a name="build-examples"></a>

Example targets use the `riwo.example.<module>.<name>` naming convention. Build only the two programs needed for this tutorial.

```sh
cmake --build build-http --config Release --target riwo.example.http.server riwo.example.http.client_sync --parallel
```

### 3. Start the local server <a name="start-server"></a>

Open a terminal in the repository root and run the server on port 8080. The `http1` policy makes the wire protocol explicit.

```sh
./build-http/output/examples/http/server 8080 http1
```

On Windows with a multi-configuration generator such as Visual Studio, the `Release` configuration appears in the output path. Single-configuration generators omit that directory. Add the shared-library directory to `PATH` when the build is shared.

```powershell
$env:PATH = ".\build-http\output\bin\Release;.\build-http\output\bin;$env:PATH"
.\build-http\output\examples\http\Release\server.exe 8080 http1
```

Keep this terminal running. The server registers `GET /hello/{name}`, so a request for `/hello/Riwo` returns a greeting.

### 4. Run the synchronous client <a name="run-client"></a>

In a second terminal, run the client with its default URL, or pass the URL explicitly.

```sh
./build-http/output/examples/http/client_sync
./build-http/output/examples/http/client_sync http://127.0.0.1:8080/hello/Riwo
```

For the Visual Studio Release build in PowerShell, use the configuration-specific path.

```powershell
.\build-http\output\examples\http\Release\client_sync.exe http://127.0.0.1:8080/hello/Riwo
```

The [HTTP client](basic-client.md#client) calls `get()` and checks the error code. It reads the body from the returned [reply](basic-reply.md#reply) and prints the status and text.

### The client request <a name="client-request"></a>

This excerpt comes directly from `examples/http/client_sync.cpp`. The client passes an error code to the synchronous request and body read so both failure points can be reported before using the response.

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

### The matching server route <a name="server-route"></a>

The server registers the route with [on_request()](server-api.md#server-on-request), binds a name in `/hello/{name}` to a path parameter and builds the response body from that parameter and the number of `tag` query values.

<!-- snippet:http.server.hello-route -->
[`examples/http/server.cpp`](../../../../examples/http/server.cpp)
<!-- /snippet -->

## Verify the result <a name="verify"></a>

The server prints a listening message containing `http://127.0.0.1:8080`. The client prints status `200` followed by a greeting similar to `Hello, Riwo! (0 tags)`. The exact line ending depends on the platform. The runnable sources are [`examples/http/server.cpp`](../../../../examples/http/server.cpp) and [`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp).

After this first request, try the other routes with the `client` example. It sends `POST /echo` and reads the streaming `GET /stream` response.

```sh
cmake --build build-http --config Release --target riwo.example.http.client --parallel
./build-http/output/examples/http/client http://127.0.0.1:8080 http1
```

`client` is built by adding `riwo.example.http.client` to the build target list. Its `/large` request is compiled only when HTTP zlib support is enabled.

## Troubleshooting <a name="troubleshooting"></a>

- If CMake reports that HTTP cannot be built, confirm `RIWO_BUILD_CRYPTO=ON`, `RIWO_BUILD_SYSTEM=ON`, and `RIWO_BUILD_HTTP=ON`. Configure a fresh directory when changing cached options.
- If the target is unknown, configure with `RIWO_BUILD_EXAMPLES=ON` and rebuild. The target is `riwo.example.http.client_sync`, not the executable file name alone.
- If the client reports a connection error, start the server first and check that both commands use port 8080. Choose another free port and pass the same value to both programs when needed.
- If local requests are sent to a proxy, add `127.0.0.1` to `NO_PROXY` or `no_proxy` before running the client.
- If Windows cannot load a Riwo DLL, prepend `build-http/output/bin` or its configuration-specific equivalent to `PATH`.
- The `http2` argument is unavailable in this build because `RIWO_HTTP2_SUPPORT=OFF`. To test cleartext HTTP/2, configure with `RIWO_HTTP2_SUPPORT=ON` and a compatible nghttp2 package, then pass `http2` to both server and client. Without OpenSSL, HTTP/2 is limited to cleartext prior knowledge. HTTPS requires `RIWO_OPENSSL_SUPPORT=ON` and TLS configuration; the local server in this tutorial is cleartext.

## Related pages <a name="related"></a>

- [HTTP Module](../modules/http-index.md) describes HTTP dependencies, protocol selection, and optional compression.
- [CMake options and components](../cmake/options-reference.md) lists the CMake switches used by this tutorial.
- [Build and install Riwo](../getting-started/build-install.md) covers installation and shared-library runtime paths.
