检查已安装 SDK 的版本、Asio 提供方与可选组件。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/configs.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

声明展示 CMake 输入模板。配置时 CMake 生成安装用的 `configs.h`，将版本占位符换成数字，将 `#cmakedefine01` 转换为值为 0 或 1 的 `#define`。功能关闭时宏仍有定义，请通过 `#if` 判断。

### 示例 <a name="example"></a>

```cpp
#if RIWO_HTTP_SUPPORT
#include <riwo/http/client.h>
#endif
```

## 错误与生命周期 <a name="errors"></a>

请使用与链接库来自同一安装目录的生成头文件。提供方或链接方式的定义冲突可能导致类型或符号不兼容。

## 声明 <a name="declarations"></a>

### `RIWO_VERSION_MAJOR` <a name="major"></a>

<!-- signature:riwo.core.build-features.major -->

项目配置选定的主版本号。

### `RIWO_VERSION_MINOR` <a name="minor"></a>

<!-- signature:riwo.core.build-features.minor -->

项目配置选定的次版本号。

### `RIWO_VERSION_PATCH` <a name="patch"></a>

<!-- signature:riwo.core.build-features.patch -->

SDK 配置版本中的修订号。

### `RIWO_OPENSSL_SUPPORT` <a name="openssl"></a>

<!-- signature:riwo.core.build-features.openssl -->

标识当前 SDK 是否启用了 OpenSSL 集成。

### `RIWO_USING_BOOST_ASIO` <a name="boost-asio"></a>

<!-- signature:riwo.core.build-features.boost-asio -->

值为 1 时使用 Boost.Asio，值为 0 时使用独立 Asio。这会影响 `riwo::error_code` 等 Asio 别名。

### `RIWO_BUILD_STATIC` <a name="static"></a>

<!-- signature:riwo.core.build-features.static -->

标识 SDK 是否配置为静态链接。

### `RIWO_CRYPTO_SUPPORT` <a name="crypto"></a>

<!-- signature:riwo.core.build-features.crypto -->

记录当前 SDK 是否启用 [Crypto](../modules/crypto-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_CORO_SUPPORT` <a name="coroutine"></a>

<!-- signature:riwo.core.build-features.coroutine -->

记录当前 SDK 是否启用 [Coroutine](../modules/coroutine-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_SYSTEM_SUPPORT` <a name="system"></a>

<!-- signature:riwo.core.build-features.system -->

记录当前 SDK 是否启用 [System](../modules/system-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_HTTP_SUPPORT` <a name="http"></a>

<!-- signature:riwo.core.build-features.http -->

记录当前 SDK 是否启用 [HTTP](../modules/http-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_WEBSOCKET_SUPPORT` <a name="websocket"></a>

<!-- signature:riwo.core.build-features.websocket -->

记录当前 SDK 是否启用 [WebSocket](../modules/websocket-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_TOOLKIT_SUPPORT` <a name="toolkit"></a>

<!-- signature:riwo.core.build-features.toolkit -->

记录当前 SDK 是否启用 [Toolkit](../modules/toolkit-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_MSGBUS_SUPPORT` <a name="msgbus"></a>

<!-- signature:riwo.core.build-features.msgbus -->

记录当前 SDK 是否启用 [Msgbus](../modules/msgbus-index.md)。应用调用该组件时还需链接其导入目标。

### `RIWO_IO_URING_SUPPORT` <a name="uring"></a>

<!-- signature:riwo.core.build-features.uring -->

报告 SDK 是否为 Asio 选择了 io_uring 后端。

### `riwo::openssl_available_v` <a name="openssl-available"></a>

<!-- signature:riwo.core.build-features.openssl-available -->

与 `RIWO_OPENSSL_SUPPORT` 对应的编译期布尔值。两种构建均可解析的代码可用它进行 `if constexpr` 判断。

## 参见 <a name="related"></a>

- [CMake 选项和组件](../cmake/options-reference.md)
- [版本、文本编码与进程工具](runtime-info.md)
- [error_code_adapter 错误码适配器](error-code-adapter.md)
