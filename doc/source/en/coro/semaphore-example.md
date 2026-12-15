The Coroutine `semaphore` example uses a semaphore initialized with two permits to limit six coroutine tasks to at most two active operations.

## What this example does <a name="what-it-does"></a>

Each task awaits `slots.acquire()`, increments the active count, reports entry, suspends for 15 ms, and releases its permit. The last task prints the observed maximum concurrency and stops the event loop. The excerpt is from [`examples/coro/semaphore.cpp`](../../../../examples/coro/semaphore.cpp):

<!-- snippet:coro.semaphore.limit-concurrency -->
[`examples/coro/semaphore.cpp`](../../../../examples/coro/semaphore.cpp)
<!-- /snippet -->

The `riwo.example.coro.semaphore` target links `riwo.coro` and [Core](../modules/core-index.md). It takes no arguments, and the maximum concurrency should not exceed the semaphore's initial count of two.

## Build and run <a name="build-and-run"></a>

Configure Coroutine examples and build the semaphore target:

```sh
cmake -S . -B build-coro-semaphore -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-semaphore --config Release --target riwo.example.coro.semaphore --parallel
./build-coro-semaphore/output/examples/coro/semaphore
```

On Windows, run `build-coro-semaphore/output/examples/coro/semaphore.exe`. Multi-configuration generators add `Release` to the output path. Shared builds may require adding the matching `output/bin` directory to `PATH`.

Task entry order can vary. The final output reports `maximum concurrency = 2`, and the executable exits with status 0.

## Follow the control flow <a name="control-flow"></a>

The program dispatches six tasks against a semaphore with two permits. A task cannot increment `active` until it has acquired a permit, so no more than two tasks enter the timed section at once. Each task decrements the count and releases the permit before recording completion. Once all six finish, the last task prints the maximum and calls `riwo::exit()`.

The [Coroutine module overview](../modules/coroutine-index.md) describes the synchronization primitives.
