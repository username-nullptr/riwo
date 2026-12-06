# Toolkit integration rules

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/toolkit.md)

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

Run `structured_logger guide-logs`. Both JSON records include `request_id` with the value `req-42`. The second record is written from an asynchronous callback and includes a number `duration_ms` and a boolean `cache_hit`. `guide-logs` specifies a directory for the file sinks. Pass the owned field map with the associated request work and flush after the last producer finishes.

[Structured logging example](../../../examples/toolkit/structured_logger.cpp) · [Logger options](../../../riwo/toolkit/logger.h)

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

## Reload and save an INI file

~~~mermaid
flowchart TB
    Load["Read a candidate INI file"] --> Resolve["Resolve values and record sources"]
    Resolve --> Pass{"Validation passed?"}
    Pass -->|Valid| Publish["Apply new settings"]
    Pass -->|Errors| Keep["Keep the current configuration"]
~~~

For a live reload, load into a temporary `ini` object, call `resolve_config` with the candidate and your existing CLI and environment inputs, then apply the validated result as one application state change. Keep the running configuration if loading or validation fails. Apply changes to an executor-bound resource on the executor that owns it.

Link this program to `Riwo::toolkit` and give it an INI path for testing. It reads any existing settings, sets `server/port` to 9090, waits for the save, and prints the result. Other keys are preserved when loading succeeds. `load_or` handles a missing file as empty data. Use `load` when the file must exist. To try an update that preserves existing keys, start with the file below. INI strings are quoted, and numbers can be written directly.

~~~ini
[server]
host="localhost"
port=8080
~~~

~~~cpp
#include <riwo/toolkit/ini.h>
#include <filesystem>
#include <iostream>

riwo::awaitable<void> update(riwo::toolkit::ini &config)
{
    co_await config.load_or(riwo::use_awaitable);
    config.write("server/port", 9090);
    co_await config.sync(riwo::use_awaitable);
}

int main(int argc, const char *argv[])
try {
    asio::io_context io;
    const auto path = std::filesystem::path(argc > 1 ? argv[1] : "guide-settings.ini");
    riwo::toolkit::ini config(io.get_executor(), path);
    config.set_sync_on_delete(false);
    auto done = asio::co_spawn(io, update(config), riwo::use_future);
    io.run();
    done.get();
    std::cout << "Saved server/port = 9090\n";
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
~~~

Async `sync` takes a snapshot of the INI data for that write. Serialize modifications and initiation on the owner executor, and await completion. Use a token with an associated cancellation slot to cancel one load or save, or `ini.cancel()` to cancel pending asynchronous operations. File replacement can race with cancellation. Check the result and reopen the persisted file if the application needs to determine what was committed.

[INI example](../../../examples/toolkit/ini.cpp) · [INI API](../../../riwo/toolkit/ini.h) · [Configuration resolver](../../../riwo/toolkit/config.h)

## Signals, observers, and module startup

`toolkit::signal<Signature>` supports three delivery modes:

| Mode | Delivery |
| --- | --- |
| `sync` | Invoke slots in the caller |
| `async` | Queue slots on an executor |
| `backpressure` | Queue on an executor and block until delivery completes |

Reserve backpressure delivery for callers outside the executor thread responsible
for running the slots. Dispatch owns value arguments, but views, pointers, references, and
objects captured by slots remain the caller's responsibility.

### Dispatch a signal to an executor

Link this program to `Riwo::toolkit`. It posts delivery to `io` and prints `updated to active` when that context runs. For an asynchronous slot, give the signal an owning argument type when data must survive until delivery.

~~~cpp
#include <riwo/toolkit/signal_slot.h>
#include <iostream>
#include <string>

int main()
{
    asio::io_context io;
    using riwo::toolkit::slot_mode;
    riwo::toolkit::signal<void(std::string)> changed;

    changed.connect<slot_mode::async>(io.get_executor(), [](std::string value) {
        std::cout << "updated to " << value << '\n';
    });
    changed(std::string{"active"});
    io.run();
}
~~~

A blocking producer can select `slot_mode::backpressure` with an executor that runs on a different thread. When the producer already runs on that executor, use asynchronous delivery or a direct sync slot where its callbacks can run inline.

### Start and stop dependent modules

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
[Toolkit examples](../../../examples/README.md#toolkit).

## Exercise startup rollback

With Toolkit examples enabled, build and run the startup program from the repository root. The commands use single-config output paths. For Visual Studio, use the configuration subdirectory and the `.exe` file.

~~~sh
cmake --build build --config Release --target riwo.example.toolkit.modules
./build/output/examples/toolkit/modules
./build/output/examples/toolkit/modules --fail-api
~~~

The first run initializes foundation, cache, and API in dependency order. Stop calls API, cache, foundation, then the log flush callback. The second run exits with status 1 and reports `Startup failed in api`. Foundation and cache had initialized, so their cleanup runs before the failure is returned. The failed API and the cleanup-only logger are outside that rollback set.

For your application, verify each initializer records ownership only after it succeeds. An initializer that partially acquires resources and then fails must release that partial state itself. Its normal deinitializer is for successfully started state. Use the result's startup and rollback diagnostics to distinguish the original failure from an error while cleaning up.

[Example entry](../../../examples/toolkit/modules/main.cpp) · [Design and implementation](../detail/toolkit.md)
