# Toolkit

[User guide](README.md) · [简体中文](../zh_CN/toolkit.md)

Enable `RIWO_BUILD_TOOLKIT=ON`, include `<riwo/toolkit.h>`, and link `Riwo::toolkit`. A typical command reads arguments, resolves settings, reports errors, then starts work with the selected configuration.

~~~mermaid
flowchart TB
    CLI["Parse options and subcommand"] --> Select["Resolve typed configuration"]
    Select --> Validate{"Values valid?"}
    Validate -->|yes| Work["Start work and log"]
    Validate -->|no| Report["Report the field and source"]
~~~

## Parse a command line

~~~sh
cmake --build build --config Release --target riwo.example.toolkit.args_parser
./build/output/examples/toolkit/args_parser -v convert --format json -- --input.json
~~~

It prints `command = convert`, `format = json`, `verbose = true`, and `positional = --input.json`. The top-level options come before `convert`, subcommand options come after it, and `--` ends option parsing. Try `convert --help` to see help for that subcommand. In your code use `args_parser::parse` and inspect `status`, `options`, `positional`, and `command`. Help, version, and invalid input are separate parse results. [Argument parser example](../../examples/toolkit/args_parser.cpp)

## Resolve settings before starting work

The `config` example adds typed settings on top of parsed arguments. It links System for the environment lookup. Build it with the default System module enabled.

~~~sh
cmake --build build --config Release --target riwo.example.toolkit.config
./build/output/examples/toolkit/config --file examples/toolkit/config.ini --port 9000
~~~

The sample INI quotes the text value `host="localhost"` and writes the number as `port=8081`. The example reports port 9000 from the CLI. Remove `--port 9000` to see the selected lower-priority source. The resolver's priority runs from command line to environment to INI to defaults. A higher-priority invalid input, such as `--port 70000`, produces a field error to handle before starting. On a shell with `RIWO_EXAMPLE_PORT` set, that environment value can override the INI file. [Config example](../../examples/toolkit/config.cpp)

## Pick the next tool

| Task | API |
| --- | --- |
| Read an INI and save edits | `toolkit::ini`, `load` or `load_or`, then `write` and `sync` |
| Log to console or file | `toolkit::logger`, with configuration and a final `flush` for file logs |
| Connect components in one process | Include `<riwo/toolkit/signal_slot.h>` or `<riwo/toolkit/observer.h>` directly |
| Start components with dependencies | `toolkit::modules`, then inspect startup and shutdown results |

[Toolkit example catalogue](../../examples/README.md#toolkit) · [Advanced configuration and lifecycle](advanced/toolkit.md)
