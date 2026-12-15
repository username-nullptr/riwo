Riwo uses CMake components to select libraries and cache options to control optional capabilities. This reference records the defaults defined by the current project configuration.

## Overview {#overview}

Configure from the repository root with CMake 3.23 or newer and a C++20 compiler. [Core]({{page:module.core}}) is always added. [Coroutine]({{page:module.coro}}), [Crypto]({{page:module.crypto}}), and [System]({{page:module.system}}) are enabled by default. [HTTP]({{page:module.http}}), [WebSocket]({{page:module.websocket}}), [Msgbus]({{page:module.msgbus}}), [Toolkit]({{page:module.toolkit}}), [examples]({{page:examples.catalog}}), and [documentation]({{repo:doc/README.md}}) are opt-in. The [build guide]({{page:getting-started.build-install}}) gives a complete starting command.

## Components and options {#behavior}

### Build targets {#build-targets}

- `RIWO_BUILD_CORO`, `RIWO_BUILD_CRYPTO`, and `RIWO_BUILD_SYSTEM` default to `ON`.
- `RIWO_BUILD_HTTP`, `RIWO_BUILD_WEBSOCKET`, `RIWO_BUILD_MSGBUS`, and `RIWO_BUILD_TOOLKIT` default to `OFF`. [HTTP]({{page:module.http}}) requires [System]({{page:module.system}}) and [Crypto]({{page:module.crypto}}). [WebSocket]({{page:module.websocket}}) requires [HTTP]({{page:module.http}}).
- `RIWO_BUILD_EXAMPLES` and `RIWO_BUILD_DOCS` default to `OFF`. Documentation builds use the repository's CMake and C++20 documentation toolchain described in the [documentation build guide]({{repo:doc/README.md}}).
- `RIWO_BUILD_STATIC` selects static libraries. Its default depends on the platform and available GNU runtime. On Windows with MinGW and no shared GNU runtime, Riwo selects static by default and rejects an unavailable shared runtime.

### Protocols and compression {#protocols}

- `RIWO_OPENSSL_SUPPORT` defaults to `OFF`. It enables OpenSSL integration. `RIWO_OPENSSL_INSTALL_PREFIX` supplies a non-default package prefix.
- `RIWO_HTTP2_SUPPORT` accepts `AUTO`, `ON`, or `OFF` and defaults to `AUTO`. `ON` requires a usable nghttp2 package. Without OpenSSL, HTTP/2 is limited to cleartext prior knowledge.
- `RIWO_HTTP_ZLIB_SUPPORT` defaults to `OFF`. `RIWO_WEBSOCKET_ZLIB_SUPPORT` defaults to `OFF`, and [WebSocket]({{page:module.websocket}}) inherits [HTTP]({{page:module.http}}) compression when [HTTP]({{page:module.http}}) zlib support is enabled.

### System backends {#system-backends}

- `RIWO_MSGBUS_DBUS_SUPPORT` accepts `AUTO`, `ON`, or `OFF` and defaults to `AUTO`. Automatic detection is available on supported Unix systems with pkg-config and D-Bus 1.10 or newer.
- `RIWO_IO_URING_SUPPORT` defaults to `OFF` and is Linux-only. Enabling it requires liburing headers and library.

### Third-party libraries {#dependencies}

- `RIWO_USE_BUNDLED_SPDLOG` defaults to `ON`. `RIWO_ASIO_PROVIDER` defaults to `BUNDLED` and also accepts `EXTERNAL` or `BOOST`.

Set options when configuring a build directory, for example `-DRIWO_BUILD_HTTP=ON`. CMake caches values, so use a new build directory when comparing materially different dependency or toolchain profiles. The exact package component names and imported targets are shown in [package discovery]({{page:getting-started.package-discovery}}).

## Related pages {#related}

- {{page:getting-started.build-install}} builds and installs selected components.
- {{page:getting-started.package-discovery}} finds installed components and links `Riwo::<component>` targets.
- {{page:module.http}} documents HTTP's component dependencies and optional protocol features.
- {{page:module.websocket}} documents the WebSocket dependency and compression option.
- {{page:module.msgbus}} documents the available message-bus backends.
