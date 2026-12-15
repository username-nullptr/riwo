This example uploads a local file, downloads a server file, and exercises conditional and range requests.

## What this example does <a name="what-it-does"></a>

The target `riwo.example.http.client_file` builds `examples/http/client_file.cpp`. It uploads a file with `request::set_file()`, reports upload progress, saves a download response to disk, and reports download progress. If the server returns an ETag, the client sends an `If-None-Match` request. For a non-empty downloaded file, it also requests the first byte range.

The paired server target is `riwo.example.http.server_file`, built from `examples/http/server_file.cpp`. The client and server take separate upload and download paths. The code below comes from the client source.

<!-- snippet:http.client.file-transfer -->
[`examples/http/client_file.cpp`](../../../../examples/http/client_file.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Both targets link `riwo.http`, which requires [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md). Configure from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_file riwo.example.http.client_file --parallel
```

Create a demo directory and two files. The server downloads `source.bin` and saves uploads to `received.bin`. The client uploads `upload.bin` and writes the downloaded response to `downloaded.bin`.

```sh
mkdir -p build-http-example/file-demo
printf 'download from Riwo\n0123456789abcdef\n' > build-http-example/file-demo/source.bin
printf 'upload to Riwo\n' > build-http-example/file-demo/upload.bin
```

In one terminal, start the file server. Its arguments are `<download-file> [port] [upload-file] [auto|http1|http2]`.

```sh
./build-http-example/output/examples/http/server_file build-http-example/file-demo/source.bin 8083 build-http-example/file-demo/received.bin http1
```

In a second terminal, run the client with `<upload-file> [download-file] [base-url] [auto|http1|http2]`.

```sh
./build-http-example/output/examples/http/client_file build-http-example/file-demo/upload.bin build-http-example/file-demo/downloaded.bin http://127.0.0.1:8083 http1
```

For Visual Studio, add `--config Release`, use the `output\examples\http\Release` executable paths, and add `output\bin\Release` to `PATH` for shared builds. The single-configuration output omits the `Release` directory. Paths are resolved relative to each process's working directory, so run both commands from the repository root as shown.

## Follow the control flow <a name="control-flow"></a>

The upload endpoint stores the request body and responds with status 201 plus the number of bytes written. The download endpoint serves `source.bin` with ETag and range support. The client saves the full response first, then sends the conditional request and the byte-range request.

Output contains the negotiated protocol, status codes, transferred-byte progress, and the absolute destination path. For example, the successful upload reports status `201`, the conditional request normally reports `304`, and the range request reports `206` with up to 16 bytes. The exact byte counts depend on the input files. A zero-byte file skips the range request.

The server must be given an existing download file. Ensure the output directory is writable, and use a download file with at least 16 bytes to observe a full 16-byte range. See [Build your first HTTP client](first-client.md) for the HTTP build profile.

## Related pages <a name="related"></a>

- [HTTP Module](../modules/http-index.md) describes the HTTP request and response APIs.
- [Examples by module](../examples/catalog.md) indexes the other HTTP examples.
