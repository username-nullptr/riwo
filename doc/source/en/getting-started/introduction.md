Riwo is a modular C++20 library for applications that need asynchronous execution, operating-system services, cryptographic primitives, networking, messaging, or common application utilities. Its modules share a CMake package and can be selected independently.

## Overview {#overview}

[Core]({{page:module.core}}) provides the execution layer and foundational types. [Coroutine]({{page:module.coro}}), [Crypto]({{page:module.crypto}}), [System]({{page:module.system}}), [Msgbus]({{page:module.msgbus}}), and [Toolkit]({{page:module.toolkit}}) build on [Core]({{page:module.core}}). [HTTP]({{page:module.http}}) uses both [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}), and [WebSocket]({{page:module.websocket}}) builds on [HTTP]({{page:module.http}}).

Riwo is built with CMake and a C++20 compiler. The repository includes standalone Asio by default, so a basic build does not require a package manager to install it. The [build and install guide]({{page:getting-started.build-install}}) starts from a clean build directory. Applications can consume an installed package through CMake's `find_package()` and imported targets, as shown in [package discovery]({{page:getting-started.package-discovery}}).

## How to use the documentation {#behavior}

Start with the [first Core application]({{page:core.first-application}}) to configure, build, and run a real example. Use module pages to choose components, tutorials to complete a focused task, examples to inspect runnable programs, and API reference pages for exact signatures and behavior. The [CMake options reference]({{page:cmake.options}}) lists the module switches and optional capabilities.

The English and Chinese sources share page IDs and code snippets. Follow the [documentation build guide]({{repo:doc/README.md}}) to generate the Markdown manual. Open `output/doc/browse/en/README.md` in the build directory, then use the language link below an article title to open its translation.

To build the searchable HTML manual with Riwo, configure with `-DRIWO_BUILD_DOCS=ON` and build the project. Open `<build>/output/doc/site/index.html` in a browser. After installation, the default entry is `<prefix>/share/doc/Riwo/index.html`. Search works offline, and the header lets you switch languages and themes.

## Related pages {#related}

- {{page:api.index}} lists public top-level symbols by module. Open the linked references for members and overloads.
- {{page:getting-started.build-install}} explains compiler requirements, configuration, building, and installation.
- {{page:getting-started.package-discovery}} shows how an application locates installed Riwo components.
- {{page:core.first-application}} walks through scheduling work and stopping the Core event loop.
- {{page:cmake.options}} documents component switches and optional dependencies.
- {{page:module.core}} links the Core concepts, example, and available API reference.
