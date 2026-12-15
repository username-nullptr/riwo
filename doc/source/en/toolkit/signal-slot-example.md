The `signal_slot` example connects a free function and a lambda to one typed signal, emits twice, and disconnects only the free-function slot between emissions.

## What this example does <a name="what-it-does"></a>

The signal carries an integer and a label. The first emission invokes both connected slots in registration order. After disconnecting `print_value`, the second emission invokes only the lambda:

<!-- snippet:toolkit.signal-slot.connect -->
[`examples/toolkit/signal_slot.cpp`](../../../../examples/toolkit/signal_slot.cpp)
<!-- /snippet -->

The target is `riwo.example.toolkit.signal_slot`, source `examples/toolkit/signal_slot.cpp`, and dependency `riwo.toolkit`. It takes no arguments. The output is:

```text
free function received 42
lambda received answer = 42
lambda received remaining slot = 7
```

## Build and run <a name="build-and-run"></a>

Configure Toolkit examples, build the signal target, and run it:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.signal_slot --parallel
./build-toolkit/output/examples/toolkit/signal_slot
```

The process exits with status 0 after printing the three lines above.

On Windows, run `build-toolkit/output/examples/toolkit/signal_slot.exe` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/signal_slot.exe` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow <a name="control-flow"></a>

`main()` creates a `signal<void(int, std::string_view)>`, connects the free function and lambda, and emits `(42, "answer")`. Both slots receive the same arguments. `disconnect(print_value)` removes the matching free-function slot. The next call, `(7, "remaining slot")`, invokes the remaining lambda. The local signal owns these connections for the lifetime of `main()`.

The [Toolkit module overview](../modules/toolkit-index.md) introduces Toolkit utilities. The [example catalog](../examples/catalog.md) lists related executable examples.
