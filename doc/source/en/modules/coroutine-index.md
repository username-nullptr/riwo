The Coroutine module provides synchronization primitives designed for C++20 coroutine workflows.

## Overview <a name="overview"></a>

Coroutine includes coroutine mutexes, a shared mutex, a semaphore, a condition variable, and coroutine utilities. It depends on [Core](core-index.md) and is enabled by default with `RIWO_BUILD_CORO=ON`. The aggregate header is `<riwo/coro.h>`, the component is `coro`, and its exported target is `Riwo::coro`.

## Using Coroutine <a name="behavior"></a>

Configure the source tree with `-DRIWO_BUILD_CORO=ON`, then build the library or one of its examples. The repository examples demonstrate coroutine startup and waiting, exclusive and shared locking, bounded concurrency with a semaphore, and predicate-based condition-variable waits. See the [Coroutine example sources](../../../../examples/coro/) and [build options](../cmake/options-reference.md).

These synchronization types are designed for coroutine tasks. Their references describe waiting, cancellation, and ownership of locks. [Core](core-index.md) scheduling concepts are described in the [execution model](../core/execution-model.md). The [start and coordinate tutorial](../coro/start-and-coordinate.md) builds the coroutine basics example. See [Coroutine API index](../reference/api-index-coro.md) for the public symbols.

The [condition-variable example walkthrough](../coro/condition-variable-example.md) follows a predicate wait and notification. Find every Coroutine target in the [example catalog](../examples/catalog.md).

## Related pages <a name="related"></a>

- [Build and install Riwo](../getting-started/build-install.md) explains the shared build and installation workflow.
- [CMake options and components](../cmake/options-reference.md) records the `RIWO_BUILD_CORO` default and component options.
- [Core Module](core-index.md) describes the execution layer on which Coroutine is built.
