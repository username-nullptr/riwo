This example connects two HTTP protocol engines in memory. No listening socket or external server is needed.

## What this example does <a name="what-it-does"></a>

The CMake target `riwo.example.http.protocol` builds `examples/http/protocol.cpp`. It creates client-side and server-side protocol engines, passes produced bytes directly to the peer, submits a GET request and an empty 200 response, and reports transferred byte counts. HTTP/1.1 is always demonstrated. An HTTP/2 round trip is also compiled when the HTTP/2 support macro is enabled.

The `pump()` helper repeatedly calls `produce()` and `ingest()` until the source engine has no more bytes to write. The excerpt shows how the two protocol versions are exercised.

<!-- snippet:http.protocol.engine-round-trip -->
[`examples/http/protocol.cpp`](../../../../examples/http/protocol.cpp)
<!-- /snippet -->

The transfer loop passes each produced byte range into the peer engine and stops when the peer pauses or cannot consume input.

<!-- snippet:http.protocol.engine-pump -->
[`examples/http/protocol.cpp`](../../../../examples/http/protocol.cpp)
<!-- /snippet -->

The client submits a request head, the server observes a request event and stores its stream ID, and the server then submits the response head.

<!-- snippet:http.protocol.request-response-events -->
[`examples/http/protocol.cpp`](../../../../examples/http/protocol.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

The example target links `riwo.http`, which depends on [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md). Configure from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.protocol --parallel
```

Run the executable directly. It does not need the `http.server` example or a network listener.

```sh
./build-http-example/output/examples/http/protocol
```

For Visual Studio, add `--config Release` and use `build-http-example\output\examples\http\Release\protocol.exe`. Shared-library builds may need `build-http-example\output\bin\Release` on `PATH`. Single-configuration generators omit the `Release` directory.

## Follow the control flow <a name="control-flow"></a>

For each protocol version, the client submits a GET request. The pump transfers request bytes into the server engine, which emits a request-head event and remembers its stream identifier. The server submits an empty status-200 response, then the pump transfers response bytes back to the client until its response-head event arrives.

The output has one line for HTTP/1.1. With HTTP/2 support enabled, it has another line for HTTP/2:

```text
HTTP/1.1: <request byte count> request bytes, <response byte count> response bytes, status 200
```

Byte counts are produced at runtime by the configured protocol implementation. If a protocol engine pauses unexpectedly or fails to ingest data, the program reports `HTTP protocol example failed` and exits with status 1. See [HTTP Module](../modules/http-index.md) for the HTTP module and its optional protocol dependencies.

## Related pages <a name="related"></a>

- [HTTP Module](../modules/http-index.md) describes HTTP protocol support and module dependencies.
- [Examples by module](../examples/catalog.md) lists the networked HTTP client and server examples.
