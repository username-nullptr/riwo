The Core `algorithms` example percent-encodes a string and computes a wildcard-match weight for a library filename.

## What this example does <a name="what-it-does"></a>

The program calls `riwo::to_percent_encoding()` for `hello world`, then matches `libexample.so.1` against `lib*.so*` with `riwo::wildcard_match()`. The code is extracted from [`examples/core/algorithms.cpp`](../../../../examples/core/algorithms.cpp):

<!-- snippet:core.algorithms.percent-and-wildcard -->
[`examples/core/algorithms.cpp`](../../../../examples/core/algorithms.cpp)
<!-- /snippet -->

The `riwo.example.core.algorithms` target links `riwo.core`, accepts no arguments, writes both results to standard output, and returns 0.

## Build and run <a name="build-and-run"></a>

From the repository root, configure examples and build the target:

```sh
cmake -S . -B build-core-algorithms -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-algorithms --config Release --target riwo.example.core.algorithms --parallel
./build-core-algorithms/output/examples/core/algorithms
```

On Windows, run `build-core-algorithms/output/examples/core/algorithms.exe`. A multi-configuration generator adds `Release` to the executable path. Add the corresponding `output/bin` directory to `PATH` when using shared libraries.

Expect `Percent encoding: hello%20world` and a positive `Wildcard match weight`. The matching weight is the library's score for this pattern and candidate.

## Follow the control flow <a name="control-flow"></a>

The program passes a UTF-8 string to the percent-encoding utility and prints the returned representation. It then evaluates a pattern containing `*` wildcards against a shared-library filename and prints the resulting match weight. No filesystem or network access is involved.

The [Core module overview](../modules/core-index.md) links to other Core examples and references.
