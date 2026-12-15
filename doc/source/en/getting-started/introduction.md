Riwo is a modular C++20 library for applications that need asynchronous execution, operating-system services, cryptographic primitives, networking, messaging, or common application utilities. Its modules share a CMake package and can be selected independently.

## Overview <a name="overview"></a>

[Core](../modules/core-index.md) provides the execution layer and foundational types. [Coroutine](../modules/coroutine-index.md), [Crypto](../modules/crypto-index.md), [System](../modules/system-index.md), [Msgbus](../modules/msgbus-index.md), and [Toolkit](../modules/toolkit-index.md) build on [Core](../modules/core-index.md). [HTTP](../modules/http-index.md) uses both [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md), and [WebSocket](../modules/websocket-index.md) builds on [HTTP](../modules/http-index.md).

Riwo is built with CMake and a C++20 compiler. The repository includes standalone Asio by default, so a basic build does not require a package manager to install it. The [build and install guide](build-install.md) starts from a clean build directory. Applications can consume an installed package through CMake's `find_package()` and imported targets, as shown in [package discovery](package-discovery.md).

## How to use the documentation <a name="behavior"></a>

Start with the [first Core application](first-core-application.md) to configure, build, and run a real example. Use module pages to choose components, tutorials to complete a focused task, examples to inspect runnable programs, and API reference pages for exact signatures and behavior. The [CMake options reference](../cmake/options-reference.md) lists the module switches and optional capabilities.

The English and Chinese sources share page IDs and code snippets. Follow the [documentation build guide](../../../README.md) to generate the Markdown manual. Open `output/doc/browse/en/README.md` in the build directory, then use the language link below an article title to open its translation.

To build the searchable HTML manual with Riwo, configure with `-DRIWO_BUILD_DOCS=ON` and build the project. Open `<build>/output/doc/site/index.html` in a browser. After installation, the default entry is `<prefix>/share/doc/Riwo/index.html`. Search works offline, and the header lets you switch languages and themes.

## Related pages <a name="related"></a>

- [API reference by module](../reference/api-index.md) lists public top-level symbols by module. Open the linked references for members and overloads.
- [Build and install Riwo](build-install.md) explains compiler requirements, configuration, building, and installation.
- [Discover Riwo from CMake](package-discovery.md) shows how an application locates installed Riwo components.
- [Build your first Core application](first-core-application.md) walks through scheduling work and stopping the Core event loop.
- [CMake options and components](../cmake/options-reference.md) documents component switches and optional dependencies.
- [Core Module](../modules/core-index.md) links the Core concepts, example, and available API reference.
