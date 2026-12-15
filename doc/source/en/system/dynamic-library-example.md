The `dynamic_library` example loads the plugin built beside its executable, resolves a C-linkage function, and calls it through a typed interface.

## What this example does <a name="what-it-does"></a>

The program defaults to a plugin path next to its own executable. It loads `dynamic_library_plugin.dll`, `.dylib`, or `.so` according to the platform, resolves `riwo_example_twice` as `int(int)`, and prints the plugin path and result for input 21. An optional first argument supplies a different plugin path.

The executable target is `riwo.example.system.dynamic_library`, built from [`examples/system/dynamic_library.cpp`](../../../../examples/system/dynamic_library.cpp). Its CMake dependency builds the `riwo.example.system.dynamic_library_plugin` shared-library fixture from [`examples/system/dynamic_library_plugin.cpp`](../../../../examples/system/dynamic_library_plugin.cpp). Both are part of the System examples.

<!-- snippet:system.dynamic-library.load-symbol -->
[`examples/system/dynamic_library.cpp`](../../../../examples/system/dynamic_library.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure System and examples, then build the executable target. CMake also builds the plugin fixture automatically:

```sh
cmake -S . -B build-system-library -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-library --config Release --target riwo.example.system.dynamic_library --parallel
./build-system-library/output/examples/system/dynamic_library
```

The default invocation finds the plugin beside the executable. To use a custom library, pass its path as the first argument. On Windows use `dynamic_library.exe`; Visual Studio multi-configuration builds place both files under `output/examples/system/Release/`.

The program prints the resolved plugin path and `twice(21) = 42`, then exits with status 0. A missing library or symbol produces an error and nonzero status.

## Follow the control flow <a name="control-flow"></a>

`default_plugin_path()` obtains the current executable directory and selects a platform-specific library filename. `riwo::system::library` loads that path and `interface<int(int)>()` resolves the exported function by name. The plugin exports `riwo_example_twice` with C linkage to keep the lookup name stable. The example invokes the typed function wrapper and prints its result.

The plugin fixture implements the operation as follows:

<!-- snippet:system.dynamic-library.plugin-entry -->
[`examples/system/dynamic_library_plugin.cpp`](../../../../examples/system/dynamic_library_plugin.cpp)
<!-- /snippet -->

The [System module overview](../modules/system-index.md) describes module setup. See the [example catalog](../examples/catalog.md) for the complete System target list.
