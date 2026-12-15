The Coroutine `shared_mutex` example acquires the mutex exclusively to update a value, then acquires it in shared mode to read the value.

## What this example does {#what-it-does}

One coroutine constructs a `riwo::coro::shared_unique_lock`, awaits exclusive access, and writes 42. A second coroutine waits for 10 ms, acquires a shared lock, and reads the value. Its source excerpt is [`examples/coro/shared_mutex.cpp`]({{repo:examples/coro/shared_mutex.cpp}}):

{{snippet:coro.shared-mutex.read-and-write}}

The `riwo.example.coro.shared_mutex` target links `riwo.coro` and [Core]({{page:module.core}}). It accepts no arguments, prints `Shared read: 42`, and exits with status 0.

## Build and run {#build-and-run}

Configure Coroutine examples and build the shared-mutex target:

```sh
cmake -S . -B build-coro-shared-mutex -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-coro-shared-mutex --config Release --target riwo.example.coro.shared_mutex --parallel
./build-coro-shared-mutex/output/examples/coro/shared_mutex
```

On Windows, run `build-coro-shared-mutex/output/examples/coro/shared_mutex.exe`. Multi-configuration generators put it under `output/examples/coro/Release/`. Add the matching `output/bin` to `PATH` when the build uses shared libraries.

The reader prints `Shared read: 42`. The event loop stops after the read coroutine calls `riwo::exit()`.

## Follow the control flow {#control-flow}

Both tasks are dispatched on the Core event loop. The writer awaits exclusive `lock()`, stores 42, and releases its lock when the coroutine returns. The reader delay allows the write task to run first. It then awaits `lock_shared()`, prints the value, and stops the event loop. The example demonstrates the lock modes without concurrent readers.

See the [Coroutine module overview]({{page:module.coro}}) for the other synchronization examples.
