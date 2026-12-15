This example serves a local file and accepts an uploaded request body, using the HTTP server's file helpers and range support.

## What this example does <a name="what-it-does"></a>

The CMake target `riwo.example.http.server_file` builds `examples/http/server_file.cpp` and links `riwo.http`. The first argument is a required download file. The server sets its parent directory as the resource root, maps `GET /download` to that file, and maps `POST /upload` to a destination file. It prints the absolute paths it will use. Static-file responses include ETag and byte-range support.

<!-- snippet:http.server-file.routes -->
[`examples/http/server_file.cpp`](../../../../examples/http/server_file.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) requires [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md). Create a simple file in the repository root, build the target with optional HTTP/2, TLS, and compression disabled, then start the server.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_file --parallel
./build-http-example/output/examples/http/server_file README.md 8083 build-http-uploaded.bin http1
```

For Visual Studio, run `build-http-example/output/examples/http/Release/server_file.exe` with the same arguments. For a shared build, add `build-http-example/output/bin/Release` to `PATH`.

Arguments are `<download-file> [port] [upload-file] [auto|http1|http2]`. The download path is required. The defaults are port `8083`, upload path `riwo-http-exp-uploaded.bin`, and protocol `auto`. In this profile use `http1` as shown. The server reads the chosen download file and writes bytes posted to `/upload` into the chosen upload path.

In another terminal, download the file or upload a small payload.

```sh
curl http://127.0.0.1:8083/download -o downloaded.md
curl -X POST --data-binary @README.md http://127.0.0.1:8083/upload
curl -H "Range: bytes=0-15" http://127.0.0.1:8083/download
```

## Follow the control flow <a name="control-flow"></a>

1. The program resolves the download and upload paths to absolute paths and sets the download file's parent directory as `resource_root`.
2. `GET /download` calls `server_exchange::respond_file()`. `POST /upload` calls `save_file()` and responds with the number of bytes written and status 201.
3. The server starts listening and enters the global event loop. Requests to other paths receive `404 not found`.

The startup output reports the listening URL, download file, and upload destination. A successful upload responds with text such as `uploaded 123 bytes`; the number depends on the input file. The related APIs are `server_exchange::respond_file()` and `server_exchange::save_file()`, introduced in [HTTP Module](../modules/http-index.md).

## Related pages <a name="related"></a>

- [Examples by module](../examples/catalog.md) lists HTTP examples and target names.
- [HTTP Module](../modules/http-index.md) describes HTTP server options and file responses.
- [Build your first HTTP client](first-client.md) shows a smaller local server/client round trip.
