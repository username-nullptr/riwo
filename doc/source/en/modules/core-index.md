Core provides the execution context and foundational C++ facilities used directly by applications and by the other Riwo modules.

## Overview {#overview}

The Core component is always built. It supplies the shared Asio-based execution layer, scheduling operations, common value and container types, URL and percent-encoding utilities, and concurrency primitives. [Coroutine]({{page:module.coro}}), [Crypto]({{page:module.crypto}}), [System]({{page:module.system}}), [Msgbus]({{page:module.msgbus}}), and [Toolkit]({{page:module.toolkit}}) depend on Core. [HTTP]({{page:module.http}}) also depends on [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}), while [WebSocket]({{page:module.websocket}}) depends on [HTTP]({{page:module.http}}).

## Using Core {#behavior}

Include the focused header for each facility, such as `<riwo/core/execution.h>`, and link `riwo.core` in a source-tree build or `Riwo::core` after `find_package(Riwo CONFIG REQUIRED COMPONENTS core)`. The library requires C++20. Asio is bundled and selected by default. OpenSSL integration and Linux io_uring support are optional and disabled by default.

`riwo::dispatch()` may run work immediately when called from a compatible execution context. `riwo::post()` queues work. Timed overloads return a cancellation function. `riwo::exec()` runs the default event loop on the calling thread until `riwo::exit()` stops it. The [execution model]({{page:core.execution-model}}), [schedule-work tutorial]({{page:core.schedule-work}}), [first application tutorial]({{page:core.first-application}}), [runnable execution example]({{page:core.execution}}), and [event-loop API reference]({{page:api.core.execution}}) follow this path in detail.

Choose a reference for the task at hand.

- To handle an asynchronous result, choose a [completion token]({{page:api.core.operation-tokens}}). Use [as_expected]({{page:api.core.as-expected}}) to receive an error or a value, then check the [result]({{page:api.core.result-types}}) before accessing it.
- To stop a worker cooperatively, start a [jthread]({{page:api.core.jthread}}) and check its [stop token]({{page:api.core.stop-token}}) between units of work.
- To exchange binary data, read about [serialization]({{page:api.core.serialization}}) and [byte order]({{page:api.core.endian}}).

The Core examples also cover algorithms, executable paths, lock-free queues, and value conversion. Browse {{page:api.index.core}} for public symbols and their reference pages.

The [example catalog]({{page:examples.catalog}}) maps every module example to its CMake target and source file.

## Related pages {#related}

- {{page:getting-started.introduction}} introduces Riwo's modules and documentation paths.
- {{page:getting-started.build-install}} builds and installs Core from a clean build directory.
- {{page:getting-started.package-discovery}} links an application to `Riwo::core`.
- {{page:cmake.options}} lists build defaults and optional capabilities.
