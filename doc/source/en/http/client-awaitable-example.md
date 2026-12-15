This example performs the greeting request with Riwo's awaitable HTTP client API. It runs the global event loop while the request and response body are awaited.

## What this example does {#what-it-does}

The CMake target `riwo.example.http.client_awaitable` builds `examples/http/client_awaitable.cpp`. The optional first argument is the full request URL. With no argument, the client requests `http://127.0.0.1:8080/hello/Riwo`.

The coroutine awaits `client.get()` and then `reply.read_all()`. It prints the response status and body, and converts exceptions into an error message and exit status 1. The excerpt below is from the runnable source.

{{snippet:http.client.awaitable-get}}

## Build and run {#build-and-run}

This target links `riwo.http` and needs the [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}) modules. Configure a cleartext HTTP/1.1 build from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client_awaitable --parallel
```

Start the matching server in one terminal:

```sh
./build-http-example/output/examples/http/server 8080 http1
```

Run the awaitable client in another terminal. Pass an alternate URL as the first argument when needed.

```sh
./build-http-example/output/examples/http/client_awaitable
./build-http-example/output/examples/http/client_awaitable http://127.0.0.1:8080/hello/Riwo
```

For Visual Studio, add `--config Release` and use `build-http-example\output\examples\http\Release\client_awaitable.exe`. Shared builds may need `build-http-example\output\bin\Release` in `PATH`. Single-configuration generators omit `Release` from the path.

## Follow the control flow {#control-flow}

The `riwo::dispatch()` callback starts the coroutine. `riwo::io_context().run()` drives its asynchronous operations. Once the server replies, the coroutine prints the HTTP status and body. For the default URL, the response is:

```text
HTTP status: 200
Hello, Riwo! (0 tags)
```

The final line may use the platform's native line ending. If the connection fails, the client prints `HTTP request failed` and exits with status 1. Start the server first and make sure the URL uses its listening port. See {{page:http.first-client}} for the matching server setup.

## Related pages {#related}

- {{page:module.http}} describes HTTP dependencies and protocol options.
- {{page:core.execution-model}} explains the event loop used to run asynchronous work.
- {{page:examples.catalog}} indexes the HTTP example targets.
