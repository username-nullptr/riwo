This tutorial starts a coroutine, waits for a standard future, moves the coroutine to a worker thread, and stops the Core event loop when the work is complete. It uses the runnable `riwo.example.coro.basics` target.

## Before you start <a name="before-you-start"></a>

Use a C++20 compiler and CMake 3.23 or newer. Configure Riwo with `RIWO_BUILD_CORO=ON` and `RIWO_BUILD_EXAMPLES=ON`. [Coroutine](../modules/coroutine-index.md) depends on [Core](../modules/core-index.md), so the default Core event loop must be available. Read the [Core execution model](../core/execution-model.md) first.

## Steps <a name="steps"></a>

1. Include `<riwo/coro.h>` and import the `riwo::coro::literals` namespace for duration literals such as `20_ms`.
2. Pass a lambda returning `riwo::awaitable<void>` to `riwo::dispatch()`.
3. Suspend with `co_await 20_ms`, then wait for a standard asynchronous result with `co_await riwo::coro::wait(answer)`.
4. Call `co_await riwo::coro::goto_thread()` to resume on a worker thread. The example prints the thread ID before and after this operation.
5. Call [riwo::exit()](../core/exit.md#exit) after the result is printed and return [riwo::exec()](../core/exec.md#exec) from `main()`.

The complete `main()` implementation is extracted from [`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp):

<!-- snippet:coro.basics.await-and-resume -->
[`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp)
<!-- /snippet -->

## Verify the result <a name="verify"></a>

Configure and build the example target:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.coro.basics
./build/output/examples/coro/basics
```

On Windows, run `build/output/examples/coro/basics.exe` for a single-configuration build or `build/output/examples/coro/Release/basics.exe` for Visual Studio. For shared builds, add `build/output/bin` or its `Release` subdirectory to `PATH`. The output contains `Coroutine started on thread`, `Future result: 42`, and `Moved to worker thread` before the process exits.

## Troubleshooting <a name="troubleshooting"></a>

If CMake does not define the target, check that both `RIWO_BUILD_CORO` and `RIWO_BUILD_EXAMPLES` are enabled and reconfigure the build directory. If the program does not return, verify that the coroutine reaches `riwo::exit()` after the future is ready. If the executable cannot load a Riwo DLL on Windows, add the runtime directory for the selected configuration to `PATH`.
