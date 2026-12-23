The `filesystem_watcher` example observes a temporary directory, first with a synchronous scan and then with an asynchronous wait on an Asio execution context.

## What this example does <a name="what-it-does"></a>

The program creates a temporary directory and watcher, creates a temporary file, and waits for the watcher to report its creation. It then starts an asynchronous wait, removes the file, runs the `io_context`, and reports the removal. The watched directory and file are owned by temporary-resource objects and cleaned up when the program exits.

The target is `riwo.example.system.filesystem_watcher`, source [`examples/system/filesystem_watcher.cpp`](../../../../examples/system/filesystem_watcher.cpp), and dependency `riwo.system`. It takes no arguments and prints `Created:` and `Removed:` lines containing the temporary file path.

<!-- snippet:system.filesystem-watcher.waits -->
[`examples/system/filesystem_watcher.cpp`](../../../../examples/system/filesystem_watcher.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

From the repository root, configure System and examples, then build and run the target:

```sh
cmake -S . -B build-system-watcher -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-watcher --config Release --target riwo.example.system.filesystem_watcher --parallel
./build-system-watcher/output/examples/system/filesystem_watcher
```

On Windows, use `filesystem_watcher.exe`. Visual Studio multi-configuration builds place it in `output/examples/system/Release/`. Add the matching `output/bin` directory to `PATH` when using shared libraries.

The example exits with status 0 after reporting both changes. The path is generated for each run. If a filesystem does not report the expected change before the two-second wait expires, the example reports the operation error and returns nonzero.

## Follow the control flow <a name="control-flow"></a>

`filesystem_watcher::open()` creates a watcher. `add_directory()` registers the temporary directory. The first `wait(2s)` performs a synchronous scan without running the I/O context, so the file creation is observed before the asynchronous operation starts. The future-based `wait()` is then initiated with a two-second deadline. Removing the file queues the notification, and `context.run()` delivers it. The future returns the removed path, after which the temporary resources are released.

The [System module overview](../modules/system-index.md) describes the module, and the [example catalog](../examples/catalog.md) lists all System targets.
