The `modules` example registers three dependent startup modules and cleanup callbacks, prints the dependency graph, initializes modules in dependency order, then shuts them down.

## What this example does <a name="what-it-does"></a>

`foundation` depends on a cleanup-only `logs` module, `cache` depends on `foundation`, and `api` depends on `cache`. The default run initializes all modules and then stops them. Passing `--fail-api` makes the final initializer fail so the module manager reports startup failure and rolls back initialized modules:

<!-- snippet:toolkit.modules.lifecycle -->
[`examples/toolkit/modules/main.cpp`](../../../../examples/toolkit/modules/main.cpp)
<!-- /snippet -->

The target is `riwo.example.toolkit.modules`. Its sources are `examples/toolkit/modules/main.cpp`, `foundation.cpp`, `cache.cpp`, and `api.cpp`. It links `riwo.toolkit` and accepts the default invocation or `--fail-api`. The normal run returns 0. The failure demonstration returns 1 after rollback. Other arguments print usage and return 2.

## Build and run <a name="build-and-run"></a>

Build Toolkit examples and run the normal startup and shutdown sequence:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.modules --parallel
./build-toolkit/output/examples/toolkit/modules
```

The output begins with `Registered module graph:` and includes `All modules initialized` followed by `All modules stopped`. The registered callbacks report initialization as `foundation`, `cache`, then `api`, and reverse cleanup for initialized modules. The `logs` cleanup callback flushes the `Riwo.Toolkit` logger even though no initializer is registered for `logs`.

Try the rollback path with `./build-toolkit/output/examples/toolkit/modules --fail-api`. It prints a startup failure to stderr and returns 1.

On Windows, run `build-toolkit/output/examples/toolkit/modules.exe --fail-api` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/modules.exe --fail-api` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow <a name="control-flow"></a>

The registration macros run before `main()`, building a graph from declared parent dependencies and registering optional deinitializers. `main()` validates its sole optional flag and prints `modules::sprint()`. `do_init(argc, argv)` passes the process arguments into initializers and returns failure, unregistered-module, blocked-child, and rollback details. If initialization succeeds, `do_stop()` runs cleanup and reports cleanup failures or busy state. The `--fail-api` initializer returns false, which triggers rollback and skips normal shutdown.

The [Toolkit module overview](../modules/toolkit-index.md) introduces module lifecycle utilities. The [example catalog](../examples/catalog.md) lists other Toolkit targets.
