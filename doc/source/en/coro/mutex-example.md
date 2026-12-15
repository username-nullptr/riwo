The Coroutine `mutex` example uses a coroutine mutex to serialize four workers while each task suspends between taking and reporting its value.

## What this example does <a name="what-it-does"></a>

Each coroutine acquires a `riwo::coro::mutex` through `riwo::coro::unique_lock`, increments a shared counter, waits for 10 ms while holding the lock, then prints the value assigned to its worker. The final worker stops the event loop. The excerpt comes from [`examples/coro/mutex.cpp`](../../../../examples/coro/mutex.cpp):

<!-- snippet:coro.mutex.serialize-workers -->
[`examples/coro/mutex.cpp`](../../../../examples/coro/mutex.cpp)
<!-- /snippet -->

The `riwo.example.coro.mutex` target links `riwo.coro` and [Core](../modules/core-index.md). It takes no arguments and prints one line per worker. Worker order can vary, but the values are unique and range from 0 to 3.

## Build and run <a name="build-and-run"></a>

Configure Coroutine examples and build the mutex target:

```sh
cmake -S . -B build-coro-mutex -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-mutex --config Release --target riwo.example.coro.mutex --parallel
./build-coro-mutex/output/examples/coro/mutex
```

On Windows, run `build-coro-mutex/output/examples/coro/mutex.exe`; Visual Studio adds a `Release` directory. Add the matching `output/bin` directory to `PATH` for a shared build.

Four `worker N observed M` lines are printed, with each `M` appearing once. The application exits with status 0.

## Follow the control flow <a name="control-flow"></a>

`riwo::dispatch()` starts four coroutine tasks. Each task constructs a unique lock and awaits its asynchronous lock operation before accessing the shared counter. The 10 ms suspension occurs while the lock is held, so other workers wait. After unlocking, the task increments `completed`. The fourth completion calls `riwo::exit()`, and `riwo::exec()` returns.

See the [Coroutine module overview](../modules/coroutine-index.md) and the [start and coordinate tutorial](start-and-coordinate.md).
