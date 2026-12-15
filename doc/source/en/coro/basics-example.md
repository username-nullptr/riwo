The Coroutine `basics` example starts an awaitable, waits for a standard future, switches to a worker thread, and stops the Core event loop.

## What this example does <a name="what-it-does"></a>

The program schedules a coroutine with `riwo::dispatch()`, suspends for 20 ms, waits for an asynchronous result of 42, then resumes on a worker thread. The source excerpt is from [`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp):

<!-- snippet:coro.basics.await-and-resume -->
[`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp)
<!-- /snippet -->

The `riwo.example.coro.basics` target links `riwo.coro` and [Core](../modules/core-index.md). It accepts no arguments. The output includes the result and thread IDs, then the example exits with status 0.

## Build and run <a name="build-and-run"></a>

Configure Coroutine examples and build the target:

```sh
cmake -S . -B build-coro-basics -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-basics --config Release --target riwo.example.coro.basics --parallel
./build-coro-basics/output/examples/coro/basics
```

On Windows, run `build-coro-basics/output/examples/coro/basics.exe`. Multi-configuration generators add `Release` to the path. Shared builds may need the matching `output/bin` directory on `PATH`.

Expect `Future result: 42` and a `Moved to worker thread` line. Thread identifiers and the order of their messages depend on scheduling.

## Follow the control flow <a name="control-flow"></a>

The coroutine first suspends on a Riwo duration literal. It then adapts a `std::future` with `riwo::coro::wait()` and prints the value after the future completes. `goto_thread()` resumes execution on a worker thread. The coroutine calls `riwo::exit()` when finished, allowing `riwo::exec()` in `main()` to return.

The [Coroutine module overview](../modules/coroutine-index.md) links to the synchronization examples and the step-by-step [coroutine tutorial](start-and-coordinate.md).
