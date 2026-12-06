# Toolkit

Language: English | [简体中文](../zh_CN/toolkit.md)

| Property | Value |
| --- | --- |
| Build option | `RIWO_BUILD_TOOLKIT=ON` (default OFF) |
| Source-tree target | `riwo.toolkit` |
| Installed target | `Riwo::toolkit` |
| Umbrella header | `<riwo/toolkit.h>` |
| Depends on | Core and spdlog |

Toolkit provides application logging, configuration, lifecycle management, and event dispatch.

## Header map

| Area | Preferred header | Main facilities |
| --- | --- | --- |
| Logging | `<riwo/toolkit/logger.h>` | Named console and rotating-file loggers with optional fields and JSON Lines |
| Signals | `<riwo/toolkit/signal_slot.h>` | Synchronous, asynchronous, and backpressure delivery |
| Observers | `<riwo/toolkit/observer.h>` | ID-addressed callbacks dispatched by executor |
| Modules | `<riwo/toolkit/modules.h>` | Dependency-ordered startup, rollback, and shutdown |
| INI | `<riwo/toolkit/ini.h>` | Group and key access with synchronous and token-based file I/O |
| Configuration | `<riwo/toolkit/config.h>` | Layered values, typed validation, and source tracking |
| Command line | `<riwo/toolkit/args_parser.h>` | Option aliases, combined flags, positional arguments, subcommands, help, and version |

The umbrella header includes logger, modules, INI, configuration, and the command-line parser.
Include signal/slot or observer directly when using those facilities. See
[System](system.md) for process management and dynamic library loading.

Enable `RIWO_BUILD_TOOLKIT` and link `Riwo::toolkit` to use `riwo::toolkit::ini`
and `riwo::toolkit::args_parser`.

## Logging

`toolkit::logger` manages named console and file loggers. Configuration covers
paths, levels, rotation, timestamps, and formatting. Check the `sys_expected<>`
returned by `logger::set_config()` for configuration errors. If file setup fails,
the logger continues using its previous configuration. File sinks write
asynchronously. Call `logger::flush()` to wait for pending writes.

Set `config_t::output_format` to `logger::output_format_t::json_lines` to
emit one JSON object per record on the console and in files. Each object has a
UTC timestamp, logger name, level, message, available source location, and a
`fields` object. `write_fields()` takes an owning `logger::fields_t` map. Capture
the map by value to pass context across executors. In text mode, fields appear
as a JSON object appended to the message.

## Command line and configuration

`args_parser::parse()` accepts arguments beginning with the program name and
returns the status, parsed `options`, `positional` arguments, selected `command`,
and a help, version, or error `message` when applicable. The application controls
output and exit status. `add_command()` returns the parser for that command.
Supply global options before the command and command options after it. Use
`--` to treat subsequent arguments as positional. `parse()` reports flags as
the string `true`. The `parsing()` convenience API still prints help, version,
or errors and exits the process.

`resolve_config()` selects each value from command-line options, environment,
loaded INI, and defaults, in that order. Pass an environment lookup through
`config_inputs::environment`. Applications linking `Riwo::system` can use
`riwo::system::environment::get` directly. The returned entries record the typed
`value`, `source`, and `source_key`. Field errors are collected in declaration
order, and optional fields with no value are omitted from the resulting map.

```cpp
using namespace riwo::toolkit;
const config_field schema[] = {{
    .key = "server/port", .type = config_type::integer, .default_value = "8080",
    .environment = "APP_PORT", .option = "port", .minimum = int64_t(1), .maximum = int64_t(65535),
}};
const auto config = resolve_config(schema, {
    .file = &loaded_ini, .options = &parsed.options, .environment = riwo::system::environment::get,
});
```

## Signals, observers, and module startup

`toolkit::signal<Signature>` supports three delivery modes:

| Mode | Delivery |
| --- | --- |
| `sync` | Invoke slots in the caller |
| `async` | Queue slots on an executor |
| `backpressure` | Queue on an executor and block until delivery completes |

Do not invoke backpressure delivery from the same executor thread that must run
the slots. Dispatch owns value arguments, but views, pointers, references, and
objects captured by slots remain the caller's responsibility.

`toolkit::observer` routes indexed callbacks by stable object ID and unregisters
on destruction. `toolkit::modules` registers named initializers, orders them by
declared dependencies, and supports synchronous or asynchronous initialization.
Register initializers and cleanup callbacks independently. Use `reg_deinit()` or
`RIWO_TOOLKIT_MODULE_DEINIT(name, callback)` to register cleanup. A module with
only cleanup can participate in dependency ordering and runs its callback during
`do_stop()`. Calling `do_stop()` directly runs standalone cleanup callbacks and
ends the lifecycle. Callbacks run in reverse dependency order and should finish
cleanup before returning. On startup failure, Riwo runs cleanup for modules
whose initializer succeeded before delivering the result. Inspect
`failures`, `unregistered`, `children`, and `startup_exceptions` for startup
diagnostics and `rollback_failures` for cleanup failures. `do_stop()` returns
`busy` while startup, rollback, or shutdown is in progress. Each cleanup
callback runs at most once. A thrown cleanup exception records the module name
and the remaining callbacks still run.

`toolkit::thread_pool()` returns the module's shared Asio thread pool. Prefer an
application-owned executor when isolation or deterministic shutdown order
matters.

The shared ownership and concurrency contract is in
[Execution and I/O model](io-model.md). Runnable logging, signals, observers,
and module programs are indexed in
[Toolkit examples](../../examples/README.md#toolkit).
