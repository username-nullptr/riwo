The `observer` example registers a callback for observer ID 1001, posts a trigger with value 42, and stops the default event loop from the callback.

## What this example does <a name="what-it-does"></a>

The receiver subscribes to trigger index 0. A posted task dispatches the matching observer notification, which prints the delivered integer and calls `riwo::exit()`:

<!-- snippet:toolkit.observer.trigger -->
[`examples/toolkit/observer.cpp`](../../../../examples/toolkit/observer.cpp)
<!-- /snippet -->

The target is `riwo.example.toolkit.observer`, source `examples/toolkit/observer.cpp`, and dependency `riwo.toolkit`. It takes no arguments. Run it to print `Observer received 42` and exit with status 0.

## Build and run <a name="build-and-run"></a>

Build the Toolkit example and execute it:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.observer --parallel
./build-toolkit/output/examples/toolkit/observer
```

The output is `Observer received 42`.

On Windows, run `build-toolkit/output/examples/toolkit/observer.exe` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/observer.exe` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow <a name="control-flow"></a>

`main()` creates an `observer<void(int)>` receiver with ID 1001 and binds callback index 0. The callback prints its argument and requests event-loop exit. `riwo::post()` queues a trigger on the default execution context, and `riwo::exec()` runs that context until the callback calls `riwo::exit()`. The trigger and receiver use the same compile-time signature and observer ID.

The [Toolkit module overview](../modules/toolkit-index.md) introduces event and utility APIs. The [example catalog](../examples/catalog.md) lists runnable examples.
