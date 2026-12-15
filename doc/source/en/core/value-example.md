The Core `value` example converts text and numeric values, formats a message, and checks a failed numeric conversion.

## What this example does <a name="what-it-does"></a>

The example stores text, an integer, and a decimal in `riwo::value`. It converts the text to an integer, prints a formatted value, and inspects the result of converting a nonnumeric string to `int`. The excerpt comes from [`examples/core/value.cpp`](../../../../examples/core/value.cpp):

<!-- snippet:core.value.convert-and-format -->
[`examples/core/value.cpp`](../../../../examples/core/value.cpp)
<!-- /snippet -->

The `riwo.example.core.value` target links `riwo.core`, requires no arguments, writes conversion results to standard output, and returns 0.

## Build and run <a name="build-and-run"></a>

Configure examples and build the value target:

```sh
cmake -S . -B build-core-value -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-value --config Release --target riwo.example.core.value --parallel
./build-core-value/output/examples/core/value
```

On Windows, run `build-core-value/output/examples/core/value.exe`. Multi-configuration generators place it under `build-core-value/output/examples/core/Release/`. For shared builds, add the corresponding `output/bin` directory to `PATH`.

Output includes `42 as int: 42`, `3.5 as double: 3.5`, `answer = 42`, and `Invalid conversion has value: false`.

## Follow the control flow <a name="control-flow"></a>

`to_int()` and `to_double()` return optional conversion values, with the example using `value_or()` for display. Formatting accepts a format string and the integer value. The final conversion requests an `int` from `not-a-number`, then prints whether the result contains a value. This path reports failure without throwing or terminating the program.

Browse the other examples in the [Core module overview](../modules/core-index.md).
