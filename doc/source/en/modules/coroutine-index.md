The Coroutine module provides synchronization primitives designed for C++20 coroutine workflows.

## Overview {#overview}

Coroutine includes coroutine mutexes, a shared mutex, a semaphore, a condition variable, and coroutine utilities. It depends on [Core]({{page:module.core}}) and is enabled by default with `RIWO_BUILD_CORO=ON`. The aggregate header is `<riwo/coro.h>`, the component is `coro`, and its exported target is `Riwo::coro`.

## Using Coroutine {#behavior}

Configure the source tree with `-DRIWO_BUILD_CORO=ON`, then build the library or one of its examples. The repository examples demonstrate coroutine startup and waiting, exclusive and shared locking, bounded concurrency with a semaphore, and predicate-based condition-variable waits. See the [Coroutine example sources]({{repo:examples/coro/}}) and [build options]({{page:cmake.options}}).

These synchronization types are designed for coroutine tasks. Their references describe waiting, cancellation, and ownership of locks. [Core]({{page:module.core}}) scheduling concepts are described in the [execution model]({{page:core.execution-model}}). The [start and coordinate tutorial]({{page:coro.start-and-coordinate}}) builds the coroutine basics example. See {{page:api.index.coro}} for the public symbols.

The [condition-variable example walkthrough]({{page:coro.example.condition-variable}}) follows a predicate wait and notification. Find every Coroutine target in the [example catalog]({{page:examples.catalog}}).

## Related pages {#related}

- {{page:getting-started.build-install}} explains the shared build and installation workflow.
- {{page:cmake.options}} records the `RIWO_BUILD_CORO` default and component options.
- {{page:module.core}} describes the execution layer on which Coroutine is built.
