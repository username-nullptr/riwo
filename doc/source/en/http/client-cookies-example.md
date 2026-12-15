This example follows a login redirect and inspects the cookies retained by the HTTP client's cookie store.

## What this example does {#what-it-does}

The target `riwo.example.http.client_cookies` builds `examples/http/client_cookies.cpp`. Its optional first argument is the base URL, which defaults to `http://127.0.0.1:8080`.

The client requests `/login`. The example server responds with a redirect and a `welcome` cookie, then checks that cookie at `/whoami`. The client prints the final status, server verification body, cookie count, and each stored cookie's attributes. It uses `riwo::http::client::cookie_store()` to inspect the store after redirect handling.

{{snippet:http.client.cookies-and-redirect}}

## Build and run {#build-and-run}

The target links `riwo.http`, which requires [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}). Configure a cleartext HTTP/1.1 build from the repository root with CMake 3.23 or newer and a supported C++20 compiler.

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client_cookies --parallel
```

Start the example server on port 8080:

```sh
./build-http-example/output/examples/http/server 8080 http1
```

Then run the cookie client. Supply another base URL as the first argument if the server uses a different address or port.

```sh
./build-http-example/output/examples/http/client_cookies
./build-http-example/output/examples/http/client_cookies http://127.0.0.1:8080
```

For Visual Studio, add `--config Release` and use `build-http-example\output\examples\http\Release\client_cookies.exe`. When using shared libraries, add the corresponding `output\bin\Release` directory to `PATH`. Single-configuration generators omit `Release` from the executable path.

## Follow the control flow {#control-flow}

The redirect is followed automatically. The server verifies the `welcome=http-exp` request cookie and returns `Cookie received`. The output begins with:

```text
Final HTTP status after redirect: 200
Server verification: Cookie received
Stored cookies: 1
  welcome=http-exp; Domain=127.0.0.1; Path=/; SameSite=Lax; HostOnly; HttpOnly; Session
```

The cookie line reflects the attributes stored by the client. The example prints the domain, path, SameSite mode, and any host-only, secure, HttpOnly, and persistence flags that apply. When troubleshooting, confirm `/login` and `/whoami` are served by the example server and the base URL matches the listening port. See {{page:http.first-client}} for server startup details.

## Related pages {#related}

- {{page:module.http}} describes the HTTP client module and its optional features.
- {{page:examples.catalog}} indexes the remaining HTTP examples.
