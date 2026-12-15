The HTTP module provides client and server APIs, protocol engines, body streaming, and transport integration.

## Overview <a name="overview"></a>

HTTP depends on [Crypto](crypto-index.md) and [System](system-index.md) and is disabled by default. Enable it with `RIWO_BUILD_HTTP=ON`. It exports `Riwo::http` and provides the aggregate header `<riwo/http.h>`. OpenSSL enables TLS integration, nghttp2 can enable HTTP/2, and zlib support is controlled by `RIWO_HTTP_ZLIB_SUPPORT`.

## Using HTTP <a name="behavior"></a>

Before configuring HTTP, enable its required modules with `RIWO_BUILD_CRYPTO=ON` and `RIWO_BUILD_SYSTEM=ON`. `RIWO_HTTP2_SUPPORT` accepts `AUTO`, `ON`, or `OFF` and defaults to `AUTO`. `ON` requires a compatible nghttp2 installation. Without OpenSSL, HTTP/2 is limited to cleartext prior knowledge. `RIWO_HTTP_ZLIB_SUPPORT` defaults to `OFF` and requires zlib when enabled. See the [CMake options reference](../cmake/options-reference.md).

Examples include synchronous and awaitable clients, cookies, file transfer, proxy connections, server routing and sessions, custom acceptors and transports, and a socket-free protocol engine. Start with the [HTTP client tutorial](../http/first-client.md), then build and run examples from the [HTTP example sources](../../../../examples/http/). Network examples may use local sockets, and external proxy examples require a configured proxy.

Follow a request through the interfaces you use.

- On the [client](../http/client-api.md), select a [method](../http/method.md), set [header fields](../http/fields.md), then check the [response status](../http/status.md) after the operation succeeds. For streaming requests, follow the [client exchange](../http/client-exchange.md) and [body reader and writer](../http/body-streams.md) lifetimes.
- On the [server](../http/server-api.md), match a [route](../http/server-routing-details.md), look up the [application session](../http/app-sessions.md) and send the response through the [server exchange](../http/server-exchange.md).
- For custom I/O, start with the [protocol engine](../http/protocol-engine.md) and follow the [HTTP/1](../http/http1-connection-engine.md) or [HTTP/2](../http/http2-connection-engine.md) connection flow.

Browse [HTTP API index](../reference/api-index-http.md) for public symbols. The linked reference explains each overload's completion token, executor, error handling, and cancellation.

The [synchronous client example](../http/client-sync-example.md) includes the matching server route and expected response. The [example catalog](../examples/catalog.md) lists all HTTP targets and the OpenSSL-only HTTPS server.

## Related pages <a name="related"></a>

- [HTTP versions, feature flags and errors](../http/protocol-api.md) explains protocol versions, build capabilities and error codes.
- [Build and install Riwo](../getting-started/build-install.md) explains the general build and install workflow.
- [CMake options and components](../cmake/options-reference.md) lists HTTP dependencies and optional protocol features.
- [Crypto Module](crypto-index.md) describes the Crypto dependency.
- [System Module](system-index.md) describes the System dependency.
