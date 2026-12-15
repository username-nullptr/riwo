Core provides the execution context and foundational C++ facilities used directly by applications and by the other Riwo modules.

## Overview <a name="overview"></a>

The Core component is always built. It supplies the shared Asio-based execution layer, scheduling operations, common value and container types, URL and percent-encoding utilities, and concurrency primitives. [Coroutine](coroutine-index.md), [Crypto](crypto-index.md), [System](system-index.md), [Msgbus](msgbus-index.md), and [Toolkit](toolkit-index.md) depend on Core. [HTTP](http-index.md) also depends on [Crypto](crypto-index.md) and [System](system-index.md), while [WebSocket](websocket-index.md) depends on [HTTP](http-index.md).

## Using Core <a name="behavior"></a>

Include the focused header for each facility, such as `<riwo/core/execution.h>`, and link `riwo.core` in a source-tree build or `Riwo::core` after `find_package(Riwo CONFIG REQUIRED COMPONENTS core)`. The library requires C++20. Asio is bundled and selected by default. OpenSSL integration and Linux io_uring support are optional and disabled by default.

`riwo::dispatch()` may run work immediately when called from a compatible execution context. `riwo::post()` queues work. Timed overloads return a cancellation function. `riwo::exec()` runs the default event loop on the calling thread until `riwo::exit()` stops it. The [execution model](../core/execution-model.md), [schedule-work tutorial](../core/schedule-work.md), [first application tutorial](../getting-started/first-core-application.md), [runnable execution example](../core/execution.md), and [event-loop API reference](../core/execution-api.md) follow this path in detail.

Choose a reference for the task at hand.

- To handle an asynchronous result, choose a [completion token](../core/operation-tokens-api.md). Use [as_expected](../core/as-expected.md) to receive an error or a value, then check the [result](../core/result-types-api.md) before accessing it.
- To stop a worker cooperatively, start a [jthread](../core/jthread.md) and check its [stop token](../core/stop-token.md) between units of work.
- To exchange binary data, read about [serialization](../core/serialization.md) and [byte order](../core/endian.md).

The Core examples also cover algorithms, executable paths, lock-free queues, and value conversion. Browse [Core API index](../reference/api-index-core.md) for public symbols and their reference pages.

The [example catalog](../examples/catalog.md) maps every module example to its CMake target and source file.

## Related pages <a name="related"></a>

- [Introduction to Riwo](../getting-started/introduction.md) introduces Riwo's modules and documentation paths.
- [Build and install Riwo](../getting-started/build-install.md) builds and installs Core from a clean build directory.
- [Discover Riwo from CMake](../getting-started/package-discovery.md) links an application to `Riwo::core`.
- [CMake options and components](../cmake/options-reference.md) lists build defaults and optional capabilities.
