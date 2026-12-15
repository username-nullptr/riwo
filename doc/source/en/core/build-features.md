Check the version, Asio provider and optional components compiled into an installed SDK.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/configs.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

The declarations show the CMake input template. During configuration CMake writes the installed `configs.h`, replacing the version placeholders with numbers and `#cmakedefine01` with `#define` and a value of 0 or 1. Use `#if` for these switches because a disabled switch is still defined.

### Example <a name="example"></a>

```cpp
#if RIWO_HTTP_SUPPORT
#include <riwo/http/client.h>
#endif
```

## Errors and lifetime <a name="errors"></a>

Use the generated header from the same installation as the linked libraries. Conflicting provider and linkage definitions can select incompatible types or symbols.

## Declarations <a name="declarations"></a>

### `RIWO_VERSION_MAJOR` <a name="major"></a>

<!-- signature:riwo.core.build-features.major -->

The major version component selected by the project configuration.

### `RIWO_VERSION_MINOR` <a name="minor"></a>

<!-- signature:riwo.core.build-features.minor -->

The minor version component selected by the project configuration.

### `RIWO_VERSION_PATCH` <a name="patch"></a>

<!-- signature:riwo.core.build-features.patch -->

The patch component of the configured SDK version.

### `RIWO_OPENSSL_SUPPORT` <a name="openssl"></a>

<!-- signature:riwo.core.build-features.openssl -->

Indicates whether this SDK was built with OpenSSL integration.

### `RIWO_USING_BOOST_ASIO` <a name="boost-asio"></a>

<!-- signature:riwo.core.build-features.boost-asio -->

Selects Boost.Asio when set to 1 and standalone Asio when set to 0. This affects `riwo::error_code` and the other Asio aliases.

### `RIWO_BUILD_STATIC` <a name="static"></a>

<!-- signature:riwo.core.build-features.static -->

Indicates whether the SDK was configured for static linking.

### `RIWO_CRYPTO_SUPPORT` <a name="crypto"></a>

<!-- signature:riwo.core.build-features.crypto -->

Records whether [Crypto](../modules/crypto-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_CORO_SUPPORT` <a name="coroutine"></a>

<!-- signature:riwo.core.build-features.coroutine -->

Records whether [Coroutine](../modules/coroutine-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_SYSTEM_SUPPORT` <a name="system"></a>

<!-- signature:riwo.core.build-features.system -->

Records whether [System](../modules/system-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_HTTP_SUPPORT` <a name="http"></a>

<!-- signature:riwo.core.build-features.http -->

Records whether [HTTP](../modules/http-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_WEBSOCKET_SUPPORT` <a name="websocket"></a>

<!-- signature:riwo.core.build-features.websocket -->

Records whether [WebSocket](../modules/websocket-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_TOOLKIT_SUPPORT` <a name="toolkit"></a>

<!-- signature:riwo.core.build-features.toolkit -->

Records whether [Toolkit](../modules/toolkit-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_MSGBUS_SUPPORT` <a name="msgbus"></a>

<!-- signature:riwo.core.build-features.msgbus -->

Records whether [Msgbus](../modules/msgbus-index.md) was enabled in this SDK. Use the component’s imported target when linking an application that calls it.

### `RIWO_IO_URING_SUPPORT` <a name="uring"></a>

<!-- signature:riwo.core.build-features.uring -->

Reports whether the SDK selected the io_uring backend for Asio.

### `riwo::openssl_available_v` <a name="openssl-available"></a>

<!-- signature:riwo.core.build-features.openssl-available -->

Compile-time boolean corresponding to `RIWO_OPENSSL_SUPPORT`. Use it with `if constexpr` for code that can be parsed in either build.

## See also <a name="related"></a>

- [CMake options and components](../cmake/options-reference.md)
- [Version, text encoding and process utilities](runtime-info.md)
- [error_code_adapter](error-code-adapter.md)
