This example sends a request through an explicitly configured HTTP forward proxy.

## What this example does <a name="what-it-does"></a>

The target `riwo.example.http.proxy_client` builds `examples/http/proxy_client.cpp`. Its optional arguments are `[target-url] [proxy-url] [username] [password]`. Defaults are `http://127.0.0.1:8080/hello/Proxy` for the target and `http://127.0.0.1:3128` for the proxy. If a username is supplied, the next argument is used as the password, or an empty password is used when omitted.

The client creates an `http::proxy_policy`, assigns its `forward_proxy`, attaches the policy to the request, and permits up to three redirects. It then prints the final status and response body.

<!-- snippet:http.client.forward-proxy -->
[`examples/http/proxy_client.cpp`](../../../../examples/http/proxy_client.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

The target links `riwo.http`, which requires [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md). Configure from the repository root with CMake 3.23 or newer and a supported C++20 compiler. This profile uses cleartext HTTP/1.1 without optional HTTP/2, TLS, or compression dependencies.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.proxy_client --parallel
```

Start the example HTTP server on port 8080. Also start an HTTP forward proxy on port 3128 that accepts connections from this machine. A proxy service is not launched by the sample server.

```sh
./build-http-example/output/examples/http/server 8080 http1
```

Run the proxy client and explicitly pass your proxy URL if it is listening elsewhere:

```sh
./build-http-example/output/examples/http/proxy_client http://127.0.0.1:8080/hello/Proxy http://127.0.0.1:3128
```

When the proxy requires Basic credentials, append the username and password arguments. For Visual Studio, add `--config Release`, use `output\examples\http\Release\proxy_client.exe`, and add `output\bin\Release` to `PATH` when using shared libraries. Single-configuration generators omit `Release` from the executable path.

## Follow the control flow <a name="control-flow"></a>

The client sends `GET /hello/Proxy` through the forward proxy to the local server. The server responds with status 200 and the greeting body. The output is:

```text
HTTP status: 200
Hello, Proxy! (0 tags)
```

If the request fails, the exception handler prints `Proxy request failed` and exits with status 1. Confirm that both the server and proxy are running, that the target and proxy URLs are reachable, and that the proxy accepts the supplied credentials. See [Build your first HTTP client](first-client.md) for starting the target server.

## Related pages <a name="related"></a>

- [HTTP Module](../modules/http-index.md) documents HTTP client configuration and proxy support.
- [Examples by module](../examples/catalog.md) indexes the other HTTP targets.
