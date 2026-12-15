This tutorial captures the standard output and error output of a child process with `riwo.example.system.process_capture`. The example launches itself in child mode, so the walkthrough has no external program dependency.

## Before you start <a name="before-you-start"></a>

Use a C++20 compiler and CMake 3.23 or newer. Configure Riwo with `RIWO_BUILD_SYSTEM=ON` and `RIWO_BUILD_EXAMPLES=ON`. The example uses `<riwo/core/executable.h>` to locate its own executable and `<riwo/system/process.h>` for process capture. Read the [System module overview](../modules/system-index.md) before adapting the pattern to another child program.

## Steps <a name="steps"></a>

1. Handle `--child <message>` at the start of `main()`. The child prints one line to stdout and one to stderr, then returns zero.
2. Resolve the current executable with [riwo::executable::path()](../core/executable-api.md#path) so the parent can launch the same binary.
3. Set `process_capture_options.timeout` to five seconds and limit both output streams to 1024 bytes.
4. Call `riwo::system::process::capture(*executable, {"--child", "spaces & punctuation"}, options)`.
5. Check the result and print `stdout_data`, `stderr_data`, `exit_code`, and the truncation flags.

The complete parent and child branches are extracted from [`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp):

<!-- snippet:system.process_capture.parent -->
[`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp)
<!-- /snippet -->

The capture operation returns the collected streams and exit code in one result object.

## Verify the result <a name="verify"></a>

Configure and build the example target:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.system.process_capture
./build/output/examples/system/process_capture
```

On Windows, run `build/output/examples/system/process_capture.exe` for a single-configuration build or `build/output/examples/system/Release/process_capture.exe` for Visual Studio. For shared builds, add `build/output/bin` or its `Release` subdirectory to `PATH`. The output includes `Child stdout: Received: spaces & punctuation`, `Child stderr: Message on stderr`, and `Child exit code: 0`.

## Troubleshooting <a name="troubleshooting"></a>

If the target is unavailable, enable `RIWO_BUILD_SYSTEM` and `RIWO_BUILD_EXAMPLES` and reconfigure. If the operation reports a timeout, check that the executable can start from the build output directory and that the timeout is sufficient for the host. If a Windows run fails to load a Riwo DLL, check the runtime directory for the selected configuration in `PATH`.
