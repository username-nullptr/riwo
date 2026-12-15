The `structured_logger` example writes JSON Lines records with request context, then adds completion fields in a callback posted to Riwo's event loop.

## What this example does <a name="what-it-does"></a>

The program configures the `requests` logger for JSON Lines, writes an initial request record, posts a second record with duration and cache status, runs the event loop, and flushes the logger:

<!-- snippet:toolkit.structured-logger.context -->
[`examples/toolkit/structured_logger.cpp`](../../../../examples/toolkit/structured_logger.cpp)
<!-- /snippet -->

The target is `riwo.example.toolkit.structured_logger`, source `examples/toolkit/structured_logger.cpp`, and dependency `riwo.toolkit`. It accepts an optional log directory. Records are printed to stdout in either mode. With a path, relative paths resolve from the executable's directory, and logger configuration creates that directory and its `daily` subdirectory for file sinks. The two info records are also written to `daily/daily.log`. The emitted records contain a generated UTC timestamp, logger name, level, message, source location, and fields. Timestamp and source-location values vary by build and run.

## Build and run <a name="build-and-run"></a>

Configure Toolkit and examples, then build and run without a path to see JSON Lines on stdout:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.structured_logger --parallel
./build-toolkit/output/examples/toolkit/structured_logger
```

Expect two JSON objects, one with `request_id` and `module`, and one with those fields plus `duration_ms` and `cache_hit`. The posted callback runs before `io.run()` returns, and `flush()` completes before exit. To also write log files, pass a disposable directory as the first argument.

On Windows, run `build-toolkit/output/examples/toolkit/structured_logger.exe` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/structured_logger.exe` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow <a name="control-flow"></a>

`main()` selects the `requests` logger and sets `output_format` to `json_lines`. A path is copied to `config.path` only when an argument is supplied. After checking `set_config()`, it writes the first info record with request context. It then posts a mutable copy of the context, adds `duration_ms` and `cache_hit`, and writes the completion record. `io.run()` dispatches that callback, after which `flush()` drains the logger before normal exit. A configuration failure prints to stderr and returns status 1.

The [Toolkit module overview](../modules/toolkit-index.md) covers logging facilities. The [example catalog](../examples/catalog.md) lists other Toolkit examples.
