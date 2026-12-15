Check the version, Asio provider and optional components compiled into an installed SDK.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/cxx/configs.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

The declarations show the CMake input template. During configuration CMake writes the installed `configs.h`, replacing the version placeholders with numbers and `#cmakedefine01` with `#define` and a value of 0 or 1. Use `#if` for these switches because a disabled switch is still defined.

### Example {#example}

```cpp
#if RIWO_HTTP_SUPPORT
#include <riwo/http/client.h>
#endif
```

## Errors and lifetime {#errors}

Use the generated header from the same installation as the linked libraries. Conflicting provider and linkage definitions can select incompatible types or symbols.

## Declarations {#declarations}

### `RIWO_VERSION_MAJOR` {#major}

{{signature:riwo.core.build-features.major}}

The major version component selected by the project configuration.

### `RIWO_VERSION_MINOR` {#minor}

{{signature:riwo.core.build-features.minor}}

The minor version component selected by the project configuration.

### `RIWO_VERSION_PATCH` {#patch}

{{signature:riwo.core.build-features.patch}}

The patch component of the configured SDK version.

### `RIWO_OPENSSL_SUPPORT` {#openssl}

{{signature:riwo.core.build-features.openssl}}

Indicates whether this SDK was built with OpenSSL integration.

### `RIWO_USING_BOOST_ASIO` {#boost-asio}

{{signature:riwo.core.build-features.boost-asio}}

Selects Boost.Asio when set to 1 and standalone Asio when set to 0. This affects `riwo::error_code` and the other Asio aliases.

### `RIWO_BUILD_STATIC` {#static}

{{signature:riwo.core.build-features.static}}

Indicates whether the SDK was configured for static linking.

### `RIWO_CRYPTO_SUPPORT` {#crypto}

{{signature:riwo.core.build-features.crypto}}

Records whether [Crypto]({{page:module.crypto}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_CORO_SUPPORT` {#coroutine}

{{signature:riwo.core.build-features.coroutine}}

Records whether [Coroutine]({{page:module.coro}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_SYSTEM_SUPPORT` {#system}

{{signature:riwo.core.build-features.system}}

Records whether [System]({{page:module.system}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_HTTP_SUPPORT` {#http}

{{signature:riwo.core.build-features.http}}

Records whether [HTTP]({{page:module.http}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_WEBSOCKET_SUPPORT` {#websocket}

{{signature:riwo.core.build-features.websocket}}

Records whether [WebSocket]({{page:module.websocket}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_TOOLKIT_SUPPORT` {#toolkit}

{{signature:riwo.core.build-features.toolkit}}

Records whether [Toolkit]({{page:module.toolkit}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_MSGBUS_SUPPORT` {#msgbus}

{{signature:riwo.core.build-features.msgbus}}

Records whether [Msgbus]({{page:module.msgbus}}) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_IO_URING_SUPPORT` {#uring}

{{signature:riwo.core.build-features.uring}}

Reports whether the SDK selected the io_uring backend for Asio.

### `riwo::openssl_available_v` {#openssl-available}

{{signature:riwo.core.build-features.openssl-available}}

Compile-time boolean corresponding to `RIWO_OPENSSL_SUPPORT`. Use it with `if constexpr` for code that can be parsed in either build.

## See also {#related}

- {{page:cmake.options}}
- {{page:api.core.runtime-info}}
- {{page:api.core.error-code-adapter}}
