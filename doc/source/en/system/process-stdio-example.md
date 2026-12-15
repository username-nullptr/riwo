This example uses `riwo.example.system.process_stdio` to send text to a child process, close its standard input so it can finish, and read the sorted output from a temporary file.

## What the example does <a name="what-it-does"></a>

The program creates a temporary output file and configures the child's stdout to write there while stderr is inherited. It starts the platform's `sort` utility, writes two lines to the child's stdin, closes stdin to signal end-of-file, and waits for the child to exit. It then reads and prints the output file. The temporary-file object removes the file when its lifetime ends.

The implementation is in [`examples/system/process_stdio.cpp`](../../../../examples/system/process_stdio.cpp). The target links `riwo.system` and accepts no command-line arguments. It requires the platform `sort` utility to be available. The same input and output lifecycle applies to application-specific child programs.

The process configuration, stdin close, join, and scoped output-file cleanup are shown in the extracted source:

<!-- snippet:system.process-stdio.sort-input -->
[`examples/system/process_stdio.cpp`](../../../../examples/system/process_stdio.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure System and the examples, then build the target:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.system.process_stdio
./build/output/examples/system/process_stdio
```

On Windows, run `build/output/examples/system/process_stdio.exe`. A multi-configuration generator places it in `build/output/examples/system/Release/`. Add the matching `build/output/bin` directory to `PATH` for a shared-library build.

The program prints a heading followed by `apple` and `banana`, then exits with status 0. `sort` output ordering can follow the host locale. If the child cannot start, check that the platform utility is installed and visible to the process.

## Follow the control flow <a name="control-flow"></a>

1. `temp_file::create()` creates a scoped temporary file. `process_stdio` redirects child stdout to its path and inherits the child's stderr.
2. The example starts `sort.exe` on Windows and `sort` on other platforms.
3. `process::write()` sends both input lines to the child's stdin. `close_stdin()` is required so `sort` receives EOF and begins finishing its work.
4. `join()` waits for termination and returns the exit code. After a successful exit, the example opens the output file and prints its contents.
5. When the temporary-file object leaves scope, it cleans up the file.

## Related pages <a name="related"></a>

- [System Module](../modules/system-index.md) describes the System module and its process facilities.
- [Capture child-process output](capture-child-process.md) shows how to capture a child's stdout and stderr directly in memory.
- [Examples by module](../examples/catalog.md) lists the System example targets.
