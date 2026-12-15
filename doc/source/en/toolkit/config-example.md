The `config` example resolves three typed settings from command-line options, environment variables, an optional INI file, and built-in defaults. Each printed entry identifies the source that supplied its value.

## What this example does <a name="what-it-does"></a>

The schema defines a host, a bounded integer port, and a verbose flag. Values are resolved by precedence from command line to environment, INI file, then default. The example prints the chosen value and provenance for each field:

<!-- snippet:toolkit.config.resolve -->
[`examples/toolkit/config.cpp`](../../../../examples/toolkit/config.cpp)
<!-- /snippet -->

The target is `riwo.example.toolkit.config`, source `examples/toolkit/config.cpp`, and dependencies `riwo.toolkit` and `riwo.system`. Its usage is `config [--file settings.ini] [--host address] [--port number] [--verbose]`, with `-h`/`--help` available. Without options or environment overrides, defaults are host `127.0.0.1`, port `8080`, and verbose `false`. `examples/toolkit/config.ini` is installed as an example input and contains `localhost` and port `8081` under `[server]`.

Filesystem access consists of loading an INI file when `--file` is supplied. That path is resolved against the current working directory. Host overrides use `RIWO_EXAMPLE_HOST`, and port overrides use `RIWO_EXAMPLE_PORT`. Port values must be integers in the range 1–65535.

## Build and run <a name="build-and-run"></a>

Enable [Toolkit](../modules/toolkit-index.md), [System](../modules/system-index.md), and examples. Run once with defaults and once with the repository's sample INI file:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.config --parallel
./build-toolkit/output/examples/toolkit/config
./build-toolkit/output/examples/toolkit/config --file examples/toolkit/config.ini
```

The first run reports all three sources as `default`. The second reports host `localhost` and port `8081` as `INI`, and verbose `false` as `default`. `--file` is relative to the process working directory, which is the repository root for the commands above. Adding `--host dev.example --port 9000 --verbose` overrides those INI/default values. Invalid port values return status 1 with a field-specific diagnostic. Argument syntax errors return status 2. `--help` prints usage and returns 0. A supplied file that cannot be loaded returns status 1.

On Windows, run `build-toolkit/output/examples/toolkit/config.exe` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/config.exe` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow <a name="control-flow"></a>

`args_parser` first handles help and syntax errors and rejects positional arguments. If `--file` appears, `main()` resolves its path and loads it into `riwo::toolkit::ini`. `resolve_config()` then checks each field in the order command-line option, environment variable, INI value, and default. It converts booleans and integers, enforces the port bounds, and publishes a snapshot after all fields validate. On success, the loop prints each typed value and its source label. The snapshot remains in memory.

The [Toolkit module overview](../modules/toolkit-index.md) describes configuration and INI helpers. The [argument parsing tutorial](parse-arguments.md) explains the command-line parser used here.
