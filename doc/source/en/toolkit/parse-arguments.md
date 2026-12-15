This tutorial builds and runs the Toolkit `args_parser` example. You will define global options and a command-specific option, then inspect the parser's returned command, values, and positional arguments.

## Before you start <a name="before-you-start"></a>

Use a supported C++20 toolchain and CMake 3.23 or newer. Start in the Riwo repository root. [Toolkit](../modules/toolkit-index.md) is opt-in and depends on [Core](../modules/core-index.md). The default build uses bundled spdlog, and this example does not require the [System](../modules/system-index.md) module.

## Follow the example workflow <a name="example-workflow"></a>

This excerpt comes from `examples/toolkit/args_parser.cpp`. It declares global and command-specific options, then handles the parser's help, version, error, and success results.

<!-- snippet:toolkit.args-parser.parse -->
[`examples/toolkit/args_parser.cpp`](../../../../examples/toolkit/args_parser.cpp)
<!-- /snippet -->

## Steps <a name="steps"></a>

1. Configure a clean build directory with Toolkit and examples enabled:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_TOOLKIT=ON
```

2. Build the example target declared by `examples/CMakeLists.txt`:

```sh
cmake --build build-toolkit --config Release --target riwo.example.toolkit.args_parser --parallel
```

3. Run the help and version paths to see the parser's built-in responses:

```sh
.\build-toolkit\output\examples\toolkit\args_parser.exe --help
.\build-toolkit\output\examples\toolkit\args_parser.exe --version
```

On Linux and macOS, use `./build-toolkit/output/examples/toolkit/args_parser` in place of the Windows executable path.

With a multi-configuration generator such as Visual Studio, insert `Release` between `toolkit` and `args_parser.exe` in the Windows paths.

4. Try one global flag, one global value option, the `convert` command, its `--format` option, and a positional input:

```sh
.\build-toolkit\output\examples\toolkit\args_parser.exe -v -o output.txt convert -f json input.dat
```

In `examples/toolkit/args_parser.cpp`, `add_group()` declares `-o/--output` as a value option, `add_flag()` declares `-v/--verbose`, and `add_command()` creates `convert` with its own `-f/--format` option. `parse()` returns a status, an option map, positional arguments, the selected command, and a message. The example prints the parsed data and returns normally. Help and version are returned as data and printed by the example rather than terminating inside the parser.

## Verify <a name="verify"></a>

The help invocation exits successfully and includes the usage line and the `convert` command. The version invocation prints `Riwo example 1.0`. The final invocation exits with status 0 and prints values equivalent to:

```text
command = convert
format = json
path = output.txt
verbose = true
positional = input.dat
```

## Troubleshooting <a name="troubleshooting"></a>

If CMake cannot find `riwo.example.toolkit.args_parser`, configure with both `RIWO_BUILD_TOOLKIT=ON` and `RIWO_BUILD_EXAMPLES=ON`. The `config` example has an additional [System](../modules/system-index.md) dependency, but this argument-parser example does not.

If you explicitly configure with `RIWO_USE_BUNDLED_SPDLOG=OFF`, provide an external spdlog package supported by the CMake configuration. Leave the option at its default for the self-contained build shown here. A shared-library build on Windows may require the Riwo output `bin` directory on `PATH` before starting the executable.
