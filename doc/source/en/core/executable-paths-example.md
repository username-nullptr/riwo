The Core `executable_paths` example prints the running executable, its directory, and a path resolved relative to the executable location.

## What this example does {#what-it-does}

The program queries `riwo::executable::path()` and `directory()`, then resolves `config/app.ini` with `riwo::executable::resolve()`. The helper prints either the resulting path or the operating-system error. The excerpt is from [`examples/core/executable_paths.cpp`]({{repo:examples/core/executable_paths.cpp}}):

{{snippet:core.executable-paths.resolve}}

The `riwo.example.core.executable_paths` target links `riwo.core`. It accepts no arguments, does not create the resolved file, and returns 0 after displaying all three results.

## Build and run {#build-and-run}

Configure examples and build the executable-path target:

```sh
cmake -S . -B build-core-paths -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-paths --config Release --target riwo.example.core.executable_paths --parallel
./build-core-paths/output/examples/core/executable_paths
```

On Windows, run `build-core-paths/output/examples/core/executable_paths.exe`. With a multi-configuration generator, use `build-core-paths/output/examples/core/Release/executable_paths.exe`. Add the matching `output/bin` directory to `PATH` for shared builds.

The executable path and directory identify the built program. `Resolved path` is based on the executable-relative location and may report an error when the platform cannot resolve it.

## Follow the control flow {#control-flow}

`print_result()` accepts the System-compatible expected result returned by each query. Successful results are dereferenced and printed with a label. Failed results print the error message to standard error. The example performs three independent queries and does not assume that `config/app.ini` exists.

See the [Core module overview]({{page:module.core}}) for the other Core examples.
