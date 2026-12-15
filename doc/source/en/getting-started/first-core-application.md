This tutorial builds and runs `riwo.example.core.execution`. The program schedules immediate, queued, delayed, and periodic work, then stops the event loop from a callback.

## Before you start <a name="before-you-start"></a>

Use a C++20 compiler supported by Riwo and CMake 3.23 or newer. Start in the repository root. The [build guide](build-install.md) covers installation, and [CMake package discovery](package-discovery.md) covers applications that consume an installed package.

## Steps <a name="steps"></a>

### 1. Configure the example build <a name="configure-build"></a>

Create a new build directory, enable examples, and disable tests for this focused build.

```sh
cmake -S . -B build-core -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON
```

### 2. Build the example <a name="build-example"></a>

The target name follows the `riwo.example.<module>.<name>` convention.

```sh
cmake --build build-core --config Release --target riwo.example.core.execution --parallel
```

### 3. Run the program <a name="run-example"></a>

Run this command for a single-configuration build on Linux or macOS.

```sh
./build-core/output/examples/core/execution
```

For a Visual Studio Release build, run these commands in PowerShell. The first line locates the shared libraries. For a single-configuration Windows build, omit `\Release` from both paths.

```powershell
$env:PATH = ".\build-core\output\bin\Release;$env:PATH"
.\build-core\output\examples\core\Release\execution.exe
```

## Verify the result <a name="verify"></a>

The program prints messages from `dispatch()`, `post()`, a delayed callback, and a periodic timer. It then cancels the timer and calls [riwo::exit()](../core/exit.md#exit), allowing [riwo::exec()](../core/exec.md#exec) to return. The order of queued output and the number of timer ticks can vary with scheduling.

The runnable code comes from [`examples/core/execution.cpp`](../../../../examples/core/execution.cpp). Read the [execution model](../core/execution-model.md) to compare `dispatch()` with `post()`, then use the [event-loop API reference](../core/execution-api.md) for signatures and error behavior.

## Troubleshooting <a name="troubleshooting"></a>

If CMake cannot find a C++ compiler, install or select a supported toolchain and configure a fresh build directory. If the target is unknown, confirm that `RIWO_BUILD_EXAMPLES=ON` was present during configuration. On Windows, a loader error for a Riwo DLL usually means the build's `output/bin` directory is missing from `PATH`. If the program keeps running, inspect the delayed callback and confirm that it reaches `riwo::exit()`.
