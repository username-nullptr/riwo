The `process` example starts the platform echo utility, reads its standard output, waits for it to finish, and reports its exit code.

## What this example does {#what-it-does}

The program launches `cmd.exe /C echo` on Windows, `/system/bin/echo` on Android, and `/bin/echo` on other supported platforms. It passes `Hello from Riwo` as a separate argument, reads the child's output as a string, calls `join()`, and returns the child's exit code.

The target is `riwo.example.system.process`, source [`examples/system/process.cpp`]({{repo:examples/system/process.cpp}}), and dependency `riwo.system`. It accepts no arguments and starts only the platform's echo command.

{{snippet:system.process.start-read-join}}

## Build and run {#build-and-run}

Configure System and examples, then build and run the target:

```sh
cmake -S . -B build-system-process -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-process --config Release --target riwo.example.system.process --parallel
./build-system-process/output/examples/system/process
```

Windows uses `process.exe`. Visual Studio multi-configuration builds place it under `output/examples/system/Release/`. Add the matching `output/bin` directory to `PATH` if using shared libraries.

The output contains `Child output: Hello from Riwo` followed by `Child exit code: 0`. The program returns that child exit code. If the platform echo executable cannot be started, it writes an error and returns 1.

## Follow the control flow {#control-flow}

The `process` object starts a platform-specific executable with its arguments kept separate from the command path. A failed `start()` is reported before attempting I/O. On success, `read<std::string>()` consumes child output and `join()` waits for termination. The example prints both values, then propagates the exit code to its own caller.

For explicit argument handling and bounded stdout/stderr capture without an external executable, see the [process-capture tutorial]({{page:system.capture-child-process}}). The [example catalog]({{page:examples.catalog}}) lists the other System targets.
