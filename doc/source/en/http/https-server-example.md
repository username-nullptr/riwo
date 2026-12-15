This optional example serves a single route over TLS and lets the HTTP protocol policy select HTTP/1.1 or HTTP/2 when available.

## What this example does {#what-it-does}

The target is `riwo.example.http.https_server`, built from `examples/http/https_server.cpp` and linked to `riwo.http`. The source is included by CMake only when `RIWO_OPENSSL_SUPPORT` is enabled. At runtime it requires a certificate-chain PEM and private-key PEM, then accepts an optional port and protocol policy. The root route responds with `Hello over TLS`.

{{snippet:http.https-server.tls-setup}}

{{snippet:http.https-server.route}}

## Build and run {#build-and-run}

[HTTP]({{page:module.http}}) requires [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}). Enable OpenSSL support and configure the HTTP dependencies, then build the conditional target. Your CMake setup must be able to find a supported OpenSSL package.

```sh
cmake -S . -B build-http-tls -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_OPENSSL_SUPPORT=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-tls --config Release --target riwo.example.http.https_server --parallel
./build-http-tls/output/examples/http/https_server certificate.pem private-key.pem 8443 http1
```

For Visual Studio, run `build-http-tls/output/examples/http/Release/https_server.exe` with the same arguments. For a shared build, add `build-http-tls/output/bin/Release` to `PATH`.

Arguments are `<certificate.pem> <private-key.pem> [port] [auto|http1|http2]`. The port defaults to `8443` and the policy defaults to `auto`. `http2` is accepted only when HTTP/2 support was configured with a compatible nghttp2 package. With the shown `RIWO_HTTP2_SUPPORT=OFF` profile, use `http1` or `auto`.

In another terminal, request the route. For a locally generated or self-signed certificate, `curl -k` skips certificate verification for this test.

```sh
curl -k https://127.0.0.1:8443/
```

## Follow the control flow {#control-flow}

1. The program validates that both PEM paths are present and parses the port and protocol policy.
2. It constructs `server_tls_config`, creates a `server_tls_context`, and passes that context into the HTTP server.
3. The server binds IPv4, registers `GET /`, starts listening, and runs the global event loop.

The startup line is `Listening on https://127.0.0.1:8443`. A successful request returns `Hello over TLS`. Missing certificate or key arguments print the usage line and exit with code 2. Invalid protocol selections or TLS setup failures are reported as `HTTP HTTPS server failed: ...` and exit with code 1.

## Related pages {#related}

- {{page:examples.catalog}} marks this target as conditional on OpenSSL support.
- {{page:module.http}} describes HTTP dependencies and TLS options.
- {{page:http.first-client}} shows the cleartext server/client profile.
