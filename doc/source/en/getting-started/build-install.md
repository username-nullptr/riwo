This guide configures Riwo from its source tree, builds the selected libraries, and installs a CMake package for applications to consume.

## Overview <a name="overview"></a>

Use CMake 3.23 or newer and a compiler with C++20 support. The project checks for GCC 13 or newer, Clang 17 or newer, and MSVC 19.30 or newer. The MSVC requirement corresponds to Visual Studio 2022. The same source tree can build on Windows, Linux, and macOS with a supported toolchain.

The default configuration builds [Core](../modules/core-index.md), [Coroutine](../modules/coroutine-index.md), [Crypto](../modules/crypto-index.md), and [System](../modules/system-index.md). [HTTP](../modules/http-index.md), [WebSocket](../modules/websocket-index.md), [Msgbus](../modules/msgbus-index.md), and [Toolkit](../modules/toolkit-index.md) are opt-in. Standalone Asio is bundled and selected by default. See the [module map](introduction.md#overview) and [CMake reference](../cmake/options-reference.md) before enabling optional components.

## Configure, build, and install <a name="behavior"></a>

Run these commands from the Riwo repository root. `BUILD_TESTING=OFF` keeps this library build focused on the selected modules. Omit it when you also want to build and run the test suite.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --config Release --parallel
cmake --install build --prefix build/install --config Release
```

For a multi-configuration generator such as Visual Studio, `--config Release` selects the configuration at build and install time. Single-configuration generators use the `CMAKE_BUILD_TYPE` selected during configuration. CMake places build outputs under `build/output/` by default. `cmake --install` installs headers, enabled libraries, and the `RiwoConfig.cmake` package under `build/install/`.

The default Asio and spdlog providers are bundled in the repository. If you choose external providers or enable optional OpenSSL, zlib, nghttp2, liburing, or D-Bus support, install those development packages for the target compiler and platform first. CMake options and provider behavior are listed in the [CMake reference](../cmake/options-reference.md).

## Build an example <a name="examples"></a>

To build the [Core execution example](../core/execution.md) from a clean build directory, enable examples and request its target:

```sh
cmake -S . -B build-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-example --config Release --target riwo.example.core.execution --parallel
```

The executable is written to `build-example/output/examples/core/execution` on single-configuration generators. Multi-configuration generators add the configuration directory. On Windows, use the `.exe` name and add `build-example/output/bin` or its configuration subdirectory to `PATH` when running a shared build.

## Related pages <a name="related"></a>

- [Build your first Core application](first-core-application.md) explains the Core example's scheduling and event-loop flow.
- [Discover Riwo from CMake](package-discovery.md) uses the installed CMake package from an application.
- [CMake options and components](../cmake/options-reference.md) lists module flags, dependencies, and defaults.
- [Core Module](../modules/core-index.md) describes the Core library target and public headers.
