The `process_capture` example runs itself in child mode, captures both output streams with byte limits, and reports the child exit code.

## What this example does <a name="what-it-does"></a>

The parent resolves its own executable path and launches it with literal arguments `--child` and `spaces & punctuation`. The child prints one line to stdout and another to stderr. The parent allows five seconds and caps each stream at 1024 bytes, then prints the captured data and exit code. No separate utility or service is required.

The target is `riwo.example.system.process_capture`, source [`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp), and dependency `riwo.system`. It accepts no public command-line arguments. Its internal `--child` mode is used for the second process invocation.

<!-- snippet:system.process_capture.parent -->
[`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure System and examples, then build and run the target:

```sh
cmake -S . -B build-system-capture -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-capture --config Release --target riwo.example.system.process_capture --parallel
./build-system-capture/output/examples/system/process_capture
```

Windows uses `process_capture.exe`. Visual Studio multi-configuration builds place it under `output/examples/system/Release/`. Add the matching `output/bin` path to `PATH` when using shared libraries.

Expected output includes `Child stdout: Received: spaces & punctuation`, `Child stderr: Message on stderr`, and `Child exit code: 0`. The program exits with status 0 if capture succeeds and the child returns 0.

## Follow the control flow <a name="control-flow"></a>

At startup the program checks whether it received the internal `--child <message>` form. In child mode it writes to stdout and stderr and exits. Otherwise, the parent resolves its executable path, configures the timeout and stream limits, and calls `process::capture()` with an argument vector. The result carries both streams, the exit code, and truncation flags. If the child exceeds the timeout or the capture operation fails, the error path reports the failure.

The [process-capture tutorial](capture-child-process.md) walks through the same target step by step. The [example catalog](../examples/catalog.md) indexes the System examples.
