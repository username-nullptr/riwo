The HTTP module provides client and server APIs, protocol engines, body streaming, and transport integration.

## Overview {#overview}

HTTP depends on [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}) and is disabled by default. Enable it with `RIWO_BUILD_HTTP=ON`. It exports `Riwo::http` and provides the aggregate header `<riwo/http.h>`. OpenSSL enables TLS integration, nghttp2 can enable HTTP/2, and zlib support is controlled by `RIWO_HTTP_ZLIB_SUPPORT`.

## Using HTTP {#behavior}

Before configuring HTTP, enable its required modules with `RIWO_BUILD_CRYPTO=ON` and `RIWO_BUILD_SYSTEM=ON`. `RIWO_HTTP2_SUPPORT` accepts `AUTO`, `ON`, or `OFF` and defaults to `AUTO`. `ON` requires a compatible nghttp2 installation. Without OpenSSL, HTTP/2 is limited to cleartext prior knowledge. `RIWO_HTTP_ZLIB_SUPPORT` defaults to `OFF` and requires zlib when enabled. See the [CMake options reference]({{page:cmake.options}}).

Examples include synchronous and awaitable clients, cookies, file transfer, proxy connections, server routing and sessions, custom acceptors and transports, and a socket-free protocol engine. Start with the [HTTP client tutorial]({{page:http.first-client}}), then build and run examples from the [HTTP example sources]({{repo:examples/http/}}). Network examples may use local sockets, and external proxy examples require a configured proxy.

Follow a request through the interfaces you use.

- On the [client]({{page:api.http.client}}), select a [method]({{page:api.http.method}}), set [header fields]({{page:api.http.fields}}), then check the [response status]({{page:api.http.status}}) after the operation succeeds. For streaming requests, follow the [client exchange]({{page:api.http.client-exchange}}) and [body reader and writer]({{page:api.http.body-streams}}) lifetimes.
- On the [server]({{page:api.http.server}}), match a [route]({{page:api.http.server-routing-details}}), look up the [application session]({{page:api.http.app-sessions}}) and send the response through the [server exchange]({{page:api.http.server-exchange}}).
- For custom I/O, start with the [protocol engine]({{page:api.http.protocol-engine}}) and follow the [HTTP/1]({{page:api.http.http1-connection-engine}}) or [HTTP/2]({{page:api.http.http2-connection-engine}}) connection flow.

Browse {{page:api.index.http}} for public symbols. The linked reference explains each overload's completion token, executor, error handling, and cancellation.

The [synchronous client example]({{page:http.example.client-sync}}) includes the matching server route and expected response. The [example catalog]({{page:examples.catalog}}) lists all HTTP targets and the OpenSSL-only HTTPS server.

## Related pages {#related}

- {{page:api.http.protocol}} explains protocol versions, build capabilities and error codes.
- {{page:getting-started.build-install}} explains the general build and install workflow.
- {{page:cmake.options}} lists HTTP dependencies and optional protocol features.
- {{page:module.crypto}} describes the Crypto dependency.
- {{page:module.system}} describes the System dependency.
