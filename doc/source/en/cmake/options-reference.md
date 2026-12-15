Riwo uses CMake components to select libraries and cache options to control optional capabilities. This reference records the defaults defined by the current project configuration.

## Overview <a name="overview"></a>

Configure from the repository root with CMake 3.23 or newer and a C++20 compiler. [Core](../modules/core-index.md) is always added. [Coroutine](../modules/coroutine-index.md), [Crypto](../modules/crypto-index.md), and [System](../modules/system-index.md) are enabled by default. [HTTP](../modules/http-index.md), [WebSocket](../modules/websocket-index.md), [Msgbus](../modules/msgbus-index.md), [Toolkit](../modules/toolkit-index.md), [examples](../examples/catalog.md), and [documentation](../../../README.md) are opt-in. The [build guide](../getting-started/build-install.md) gives a complete starting command.

## Components and options <a name="behavior"></a>

### Build targets <a name="build-targets"></a>

- `RIWO_BUILD_CORO`, `RIWO_BUILD_CRYPTO`, and `RIWO_BUILD_SYSTEM` default to `ON`.
- `RIWO_BUILD_HTTP`, `RIWO_BUILD_WEBSOCKET`, `RIWO_BUILD_MSGBUS`, and `RIWO_BUILD_TOOLKIT` default to `OFF`. [HTTP](../modules/http-index.md) requires [System](../modules/system-index.md) and [Crypto](../modules/crypto-index.md). [WebSocket](../modules/websocket-index.md) requires [HTTP](../modules/http-index.md).
- `RIWO_BUILD_EXAMPLES` and `RIWO_BUILD_DOCS` default to `OFF`. Documentation builds use the repository's CMake and C++20 documentation toolchain described in the [documentation build guide](../../../README.md).
- `RIWO_BUILD_STATIC` selects static libraries. Its default depends on the platform and available GNU runtime. On Windows with MinGW and no shared GNU runtime, Riwo selects static by default and rejects an unavailable shared runtime.

### Protocols and compression <a name="protocols"></a>

- `RIWO_OPENSSL_SUPPORT` defaults to `OFF`. It enables OpenSSL integration. `RIWO_OPENSSL_INSTALL_PREFIX` supplies a non-default package prefix.
- `RIWO_HTTP2_SUPPORT` accepts `AUTO`, `ON`, or `OFF` and defaults to `AUTO`. `ON` requires a usable nghttp2 package. Without OpenSSL, HTTP/2 is limited to cleartext prior knowledge.
- `RIWO_HTTP_ZLIB_SUPPORT` defaults to `OFF`. `RIWO_WEBSOCKET_ZLIB_SUPPORT` defaults to `OFF`, and [WebSocket](../modules/websocket-index.md) inherits [HTTP](../modules/http-index.md) compression when [HTTP](../modules/http-index.md) zlib support is enabled.

### System backends <a name="system-backends"></a>

- `RIWO_MSGBUS_DBUS_SUPPORT` accepts `AUTO`, `ON`, or `OFF` and defaults to `AUTO`. Automatic detection is available on supported Unix systems with pkg-config and D-Bus 1.10 or newer.
- `RIWO_IO_URING_SUPPORT` defaults to `OFF` and is Linux-only. Enabling it requires liburing headers and library.

### Third-party libraries <a name="dependencies"></a>

- `RIWO_USE_BUNDLED_SPDLOG` defaults to `ON`. `RIWO_ASIO_PROVIDER` defaults to `BUNDLED` and also accepts `EXTERNAL` or `BOOST`.

Set options when configuring a build directory, for example `-DRIWO_BUILD_HTTP=ON`. CMake caches values, so use a new build directory when comparing materially different dependency or toolchain profiles. The exact package component names and imported targets are shown in [package discovery](../getting-started/package-discovery.md).

## Related pages <a name="related"></a>

- [Build and install Riwo](../getting-started/build-install.md) builds and installs selected components.
- [Discover Riwo from CMake](../getting-started/package-discovery.md) finds installed components and links `Riwo::<component>` targets.
- [HTTP Module](../modules/http-index.md) documents HTTP's component dependencies and optional protocol features.
- [WebSocket Module](../modules/websocket-index.md) documents the WebSocket dependency and compression option.
- [Msgbus Module](../modules/msgbus-index.md) documents the available message-bus backends.
