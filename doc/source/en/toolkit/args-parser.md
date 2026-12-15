The Toolkit `args_parser` example defines global options and a `convert` subcommand, then reports the parsed command, options, and positional arguments. It also shows how help, version, and parse errors are returned to the application.

## What this example does <a name="what-it-does"></a>

The parser declares a global output option, a verbose flag, and a command-specific format option. Its `parse()` result distinguishes successful input, help, version, and error cases. This excerpt is taken directly from the runnable example:

<!-- snippet:toolkit.args-parser.parse -->
[`examples/toolkit/args_parser.cpp`](../../../../examples/toolkit/args_parser.cpp)
<!-- /snippet -->

The example does not create files or require the [System](../modules/system-index.md) module. It accepts `-o`/`--output` and `-v`/`--verbose` globally, and `-f`/`--format` for `convert`.

## Build and run <a name="build-and-run"></a>

From the repository root, configure a clean build directory with Toolkit and examples enabled, then build the parser target:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.args_parser --parallel
```

On Windows with a Visual Studio generator, use the `Release` output directory and add Riwo's shared-library directory to `PATH` if needed:

```powershell
$env:PATH = ".\build-toolkit\output\bin\Release;.\build-toolkit\output\bin;$env:PATH"
.\build-toolkit\output\examples\toolkit\Release\args_parser.exe --help
.\build-toolkit\output\examples\toolkit\Release\args_parser.exe --version
.\build-toolkit\output\examples\toolkit\Release\args_parser.exe -v -o output.txt convert -f json input.dat
```

For a single-configuration Windows build, omit `Release` from those paths. On Linux and macOS, use:

```sh
./build-toolkit/output/examples/toolkit/args_parser --help
./build-toolkit/output/examples/toolkit/args_parser --version
./build-toolkit/output/examples/toolkit/args_parser -v -o output.txt convert -f json input.dat
```

Help and version exit with status 0. The final command also exits with status 0 and prints values equivalent to:

```text
command = convert
format = json
path = output.txt
verbose = true
positional = input.dat
```

To see an error parse result and the example's exit code 2, run:

```sh
./build-toolkit/output/examples/toolkit/args_parser convert --unexpected
```

The error message is `Unknown option: --unexpected`.

## Follow the control flow <a name="control-flow"></a>

The parser setup first declares global options and enables the version and help responses. `add_command()` then creates `convert` with its own `--format` option. The returned `parse_result` aggregate contains a parse status, option map, positional arguments, selected command, and message. The example prints help and version messages and returns 0, reports parse errors on stderr and returns 2, or prints parsed values and returns 0 on success. This keeps argument parsing separate from the application's action.

The runnable source is [`examples/toolkit/args_parser.cpp`](../../../../examples/toolkit/args_parser.cpp). The [Toolkit module overview](../modules/toolkit-index.md) introduces the module, and the [argument parsing tutorial](parse-arguments.md) provides a step-by-step walkthrough.
