The `files` example resolves application-specific paths, creates scoped temporary resources, obtains a file lock, and writes a small file while holding the lock.

## What this example does <a name="what-it-does"></a>

The program prints the configuration, data, cache, and state paths for the application identifier `org.riwo.example`. It then creates a temporary directory and file, locks a resource path inside the directory, and writes `Hello from Riwo` to the temporary file. The temporary directory and file are removed when their owning objects leave scope.

The target is `riwo.example.system.files`, source [`examples/system/files.cpp`](../../../../examples/system/files.cpp), and dependency `riwo.system`. It takes no arguments and does not create persistent files in the repository.

<!-- snippet:system.files.temporary-and-lock -->
[`examples/system/files.cpp`](../../../../examples/system/files.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure System and examples, then build and run the example from the repository root:

```sh
cmake -S . -B build-system-files -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-files --config Release --target riwo.example.system.files --parallel
./build-system-files/output/examples/system/files
```

On Windows, run `files.exe`. For Visual Studio multi-configuration builds, the executable is under `output/examples/system/Release/`. Add the matching `output/bin` directory to `PATH` for a shared-library build.

The output lists four application paths and a temporary-file location ending with `Hello from Riwo`. The program exits with status 0 if path resolution, temporary-resource creation, locking, and file writing succeed.

## Follow the control flow <a name="control-flow"></a>

`app_paths("org.riwo.example")` resolves platform application directories. Scoped `temp_directory` and `temp_file` objects hold scratch resources. `file_lock::try_lock()` opens the lock path and reports whether it is currently available. If acquired, the example writes through an exception-enabled `ofstream`, closes it, and reports the paths. Leaving the scope releases the lock and removes temporary resources.

The [System module overview](../modules/system-index.md) describes the module, and the [example catalog](../examples/catalog.md) indexes all of its targets.
