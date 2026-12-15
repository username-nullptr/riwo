The `environment` example reads the current user and home directory, sets an environment variable, reads it back, and removes it before returning.

## What this example does <a name="what-it-does"></a>

The example prints the current user and home directory when those queries succeed. It sets `RIWO_SYSTEM_EXAMPLE` to `available`, reads the value, prints it, and unsets the variable. The environment change is scoped to the example process and does not modify the parent shell.

The target is `riwo.example.system.environment`, source [`examples/system/environment.cpp`](../../../../examples/system/environment.cpp), and dependency `riwo.system`. It accepts no arguments. Failed environment updates are reported to stderr with a nonzero exit code.

<!-- snippet:system.environment.set-read-unset -->
[`examples/system/environment.cpp`](../../../../examples/system/environment.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure System and examples, then build and run the target:

```sh
cmake -S . -B build-system-environment -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-environment --config Release --target riwo.example.system.environment --parallel
./build-system-environment/output/examples/system/environment
```

Windows uses `environment.exe`. Visual Studio multi-configuration builds place it under `output/examples/system/Release/`. For shared builds, add the matching `output/bin` path to `PATH`.

The output contains `Current user:`, `Home directory:`, and `RIWO_SYSTEM_EXAMPLE: available` on hosts where each query succeeds. The process exits with status 0 when setting the variable succeeds.

## Follow the control flow <a name="control-flow"></a>

The program treats user and home-directory results as optional and prints each only when available. It then calls `environment::set()` and checks its result. `environment::get()` returns an optional value, so the example checks both the query result and whether the variable exists. Finally, it calls `unset()` and deliberately ignores cleanup errors because the value belongs only to the process running the example.

The [System module overview](../modules/system-index.md) describes System facilities. Browse the [example catalog](../examples/catalog.md) for the other examples.
