The `logger` example configures the default and `network` logger instances to write log files beneath a selected directory, then emits one record through each instance.

## What this example does <a name="what-it-does"></a>

An optional argument selects the log directory. The default is `./logs`. Both logger instances receive the same configuration, and the final messages identify the default and named logger APIs:

<!-- snippet:toolkit.logger.configure -->
[`examples/toolkit/logger.cpp`](../../../../examples/toolkit/logger.cpp)
<!-- /snippet -->

The target is `riwo.example.toolkit.logger`, source `examples/toolkit/logger.cpp`, and dependency `riwo.toolkit`. It accepts `logger [directory]`. Enabling file output resolves a relative directory from the executable's directory, creates it and its `daily` subdirectory, then opens `daily/daily.log` and rotating `warning.log`, `error.log`, and `critical.log` sinks. The default daily level is info, so both info records are written to the daily log as well as the console. Higher-severity records go to their corresponding rotating files.

## Build and run <a name="build-and-run"></a>

Build Toolkit examples and run with a disposable output directory:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.logger --parallel
./build-toolkit/output/examples/toolkit/logger demo-logs
```

The program prints `Logs are written below demo-logs` and emits timestamped info messages for `default` and `network`. The directory and `daily` subdirectory are created beside the executable, and the daily log receives both info records. A configuration error is printed to stderr and returns status 1.

On Windows, run `build-toolkit/output/examples/toolkit/logger.exe demo-logs` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/logger.exe demo-logs` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow <a name="control-flow"></a>

`main()` selects the output path and assigns it to `logger::config_t::path`. `set_config()` resolves relative paths against the executable directory, creates the directory tree, and then configures both named instances. A failed setup returns an error and leaves that logger's previous configuration active. Each configured instance routes info-level records to its console sink and daily file sink. The `riwo_toolkit_log_info` macro uses the default instance, while `riwo_toolkit_clog_info` names `network`.

The [Toolkit module overview](../modules/toolkit-index.md) describes logging among Toolkit's utilities. The [structured logger example](structured-logger-example.md) shows JSON Lines records with fields.
