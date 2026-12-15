In this tutorial, you will schedule a callback, start the default event loop, and stop it from delayed work. The same sequence appears in the [Core execution example](execution.md).

## Before you start <a name="before-you-start"></a>

You need a C++20 compiler and CMake. Configure Riwo with examples enabled as described in the build instructions for your platform. This tutorial focuses on the relationship between `post()`, `exec()`, and `exit()` described in [How Core execution schedules work](execution-model.md).

## Steps <a name="steps"></a>

1. Call `riwo::post()` before entering the event loop. This queues the callback on the default context.
2. Call `riwo::post(100ms, ...)` to schedule a second callback after a delay. Keep the timer cancellation function if the operation may need to be cancelled before it runs.
3. In the delayed callback, call `riwo::exit()` to stop the global event loop.
4. Call `riwo::exec()`. It runs the queued work on the calling thread and returns after the delayed callback stops the loop.

The following calls are extracted from the buildable [Core execution example](execution.md). The public declarations are [`riwo::exec`](exec.md#exec) and [`riwo::exit`](exit.md#exit).

<!-- snippet:core.execution.main -->
[`examples/core/execution.cpp`](../../../../examples/core/execution.cpp)
<!-- /snippet -->

## Verify the result <a name="verify"></a>

Configure the examples, build the `riwo.example.core.execution` target, and run the resulting executable:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.core.execution
./build/output/examples/core/execution
```

On Windows, run `build/output/examples/core/execution.exe` for a single-configuration build or `build/output/examples/core/Release/execution.exe` for Visual Studio. For shared builds, add `build/output/bin` or its `Release` subdirectory to `PATH`. You should see output from the immediate, queued, delayed, and periodic callbacks. Their order can vary because the callbacks are scheduled independently.

## Troubleshooting <a name="troubleshooting"></a>

If the program appears to wait, check that a callback eventually calls `riwo::exit()`. If it returns before delayed work runs, check that `riwo::exec()` is called after scheduling. On Windows, add the Riwo library output directory to `PATH` before launching the executable.
