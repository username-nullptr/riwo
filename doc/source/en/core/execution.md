This walkthrough uses `examples/core/execution.cpp` to show how to schedule immediate, queued, and delayed work, then keep an event loop alive until the work is complete.

## What the example does <a name="what-it-does"></a>

`riwo::dispatch()` runs work immediately when the current execution context is compatible. `riwo::post()` queues work for the event loop, and the duration overload schedules work for later. `riwo::start_timer()` returns a cancellation function for a periodic timer.

The full program is shown below. The page includes this block directly from the example source, so it stays aligned with the code that is built.

<!-- snippet:core.execution.main -->
[`examples/core/execution.cpp`](../../../../examples/core/execution.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure the project with examples enabled, then build the Core execution target:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.core.execution
```

For a Visual Studio Release build, use the PowerShell commands below to locate the shared libraries and run the program. For single-configuration Windows builds, omit `\Release` from both paths. It prints messages from the immediate, queued, delayed, and periodic tasks. Their interleaving and the number of timer ticks can vary with scheduling.

```powershell
$env:PATH = ".\build\output\bin\Release;$env:PATH"
.\build\output\examples\core\Release\execution.exe
```

On Linux and macOS, run the single-configuration build from the repository root.

```sh
./build/output/examples/core/execution
```

## Follow the control flow <a name="control-flow"></a>

1. `dispatch()` runs the first callback before the event loop starts.
2. `post()` and the timed overload add callbacks to the event queue.
3. `start_timer()` schedules repeated callbacks and returns a function that stops the timer.
4. The final delayed callback cancels the timer and calls `riwo::exit()`. `riwo::exec()` returns after the event loop has finished processing.

