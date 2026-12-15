The WebSocket module provides client and server communication over WebSocket streams integrated with Riwo [HTTP](http-index.md) transports.

## Overview <a name="overview"></a>

WebSocket is disabled by default. It requires [HTTP](http-index.md), which in turn requires [Crypto](crypto-index.md) and [System](system-index.md). Enable it with `RIWO_BUILD_HTTP=ON` and `RIWO_BUILD_WEBSOCKET=ON`. It exports `Riwo::websocket` and provides `<riwo/websocket.h>`. Optional per-message compression uses zlib through `RIWO_WEBSOCKET_ZLIB_SUPPORT`; WebSocket inherits [HTTP](http-index.md) zlib support when that is enabled.

## Using WebSocket <a name="behavior"></a>

The [WebSocket echo tutorial](../websocket/echo.md) builds and runs an echo server and client with HTTP/1 Upgrade. The client shows subprotocol selection, text messages, and a clean close. The [client walkthrough](../websocket/echo-example.md) and [server walkthrough](../websocket/server-example.md) document their respective targets and source snippets. HTTP/2 Extended CONNECT is available when HTTP/2 support is built. Inspect the [WebSocket example sources](../../../../examples/websocket/). Set `RIWO_HTTP2_SUPPORT` and its nghttp2 dependency as described in the [CMake options reference](../cmake/options-reference.md) before selecting the HTTP/2 handshake. The [example catalog](../examples/catalog.md) lists every WebSocket target.

Handshake choice, frame ownership, executor binding, cancellation, and close-handshake behavior belong to the corresponding client, server, and stream API contracts. Browse [WebSocket client handshakes and messages](../websocket/client-api.md) and [WebSocket server routes and handshakes](../websocket/server-api.md) for declarations and usage. Browse [WebSocket API index](../reference/api-index-websocket.md) for public symbols and their reference pages.

## Related pages <a name="related"></a>

- [HTTP Module](http-index.md) explains the HTTP transport dependency and protocol options.
- [Build and install Riwo](../getting-started/build-install.md) describes the shared build and installation process.
- [CMake options and components](../cmake/options-reference.md) lists WebSocket and HTTP/2 build switches.
