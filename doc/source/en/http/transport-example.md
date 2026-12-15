This example supplies an in-memory byte stream and connector to the HTTP client, then inspects the request the client writes.

## What this example does {#what-it-does}

The target `riwo.example.http.transport` builds `examples/http/transport.cpp` and links `riwo.http`. `scripted_stream` implements the HTTP byte-stream contract using a prepared response string, while `scripted_connector` returns that stream from `connect()`. The client parses the response for `http://memory.example/` without opening a network socket, prints the response body, and then prints the captured HTTP request.

{{snippet:http.transport.scripted-client}}

## Build and run {#build-and-run}

[HTTP]({{page:module.http}}) requires [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}). Build the target with the same HTTP/1.1 profile used by the other HTTP examples.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.transport --parallel
./build-http-example/output/examples/http/transport
```

For Visual Studio, run `build-http-example/output/examples/http/Release/transport.exe` with the same arguments. For a shared build, add `build-http-example/output/bin/Release` to `PATH`.

There are no command-line arguments. The program runs entirely in memory and does not need a server or free port.

## Follow the control flow {#control-flow}

1. The program creates shared scripted state containing a complete HTTP/1.1 response and an empty request buffer.
2. The connector posts completion to the executor and returns the custom byte stream to `basic_client`.
3. The client sends a GET request, reads the buffered response, and prints its body followed by the serialized request captured by the stream.

The body output is `served without a socket`. The captured request begins with `GET / HTTP/1.1` and includes the `Host: memory.example` header. This pattern is useful for exercising the public `byte_stream_model`, `basic_transport_connector`, and `basic_client` extension points without network I/O. See {{page:module.http}} for the HTTP transport overview.

## Related pages {#related}

- {{page:examples.catalog}} lists all HTTP examples.
- {{page:module.http}} describes HTTP transports and client abstractions.
- {{page:http.first-client}} demonstrates a regular HTTP client/server request.
