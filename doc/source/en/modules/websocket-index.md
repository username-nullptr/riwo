The WebSocket module provides client and server communication over WebSocket streams integrated with Riwo [HTTP]({{page:module.http}}) transports.

## Overview {#overview}

WebSocket is disabled by default. It requires [HTTP]({{page:module.http}}), which in turn requires [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}). Enable it with `RIWO_BUILD_HTTP=ON` and `RIWO_BUILD_WEBSOCKET=ON`. It exports `Riwo::websocket` and provides `<riwo/websocket.h>`. Optional per-message compression uses zlib through `RIWO_WEBSOCKET_ZLIB_SUPPORT`; WebSocket inherits [HTTP]({{page:module.http}}) zlib support when that is enabled.

## Using WebSocket {#behavior}

The [WebSocket echo tutorial]({{page:websocket.echo}}) builds and runs an echo server and client with HTTP/1 Upgrade. The client shows subprotocol selection, text messages, and a clean close. The [client walkthrough]({{page:websocket.example.echo}}) and [server walkthrough]({{page:websocket.example.server}}) document their respective targets and source snippets. HTTP/2 Extended CONNECT is available when HTTP/2 support is built. Inspect the [WebSocket example sources]({{repo:examples/websocket/}}). Set `RIWO_HTTP2_SUPPORT` and its nghttp2 dependency as described in the [CMake options reference]({{page:cmake.options}}) before selecting the HTTP/2 handshake. The [example catalog]({{page:examples.catalog}}) lists every WebSocket target.

Handshake choice, frame ownership, executor binding, cancellation, and close-handshake behavior belong to the corresponding client, server, and stream API contracts. Browse {{page:api.websocket.client}} and {{page:api.websocket.server}} for declarations and usage. Browse {{page:api.index.websocket}} for public symbols and their reference pages.

## Related pages {#related}

- {{page:module.http}} explains the HTTP transport dependency and protocol options.
- {{page:getting-started.build-install}} describes the shared build and installation process.
- {{page:cmake.options}} lists WebSocket and HTTP/2 build switches.
