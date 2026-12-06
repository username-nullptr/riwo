# Toolkit

Language: English | [简体中文](../zh_CN/toolkit.md)

| Property | Value |
| --- | --- |
| Build option | `RIWO_BUILD_TOOLKIT=ON` (default OFF) |
| Source-tree target | `riwo.toolkit` |
| Installed target | `Riwo::toolkit` |
| Umbrella header | `<riwo/toolkit.h>` |
| Depends on | Core and spdlog |

Toolkit provides application logging, configuration, startup, and event dispatch.

## Header map

| Area | Preferred header | Main facilities |
| --- | --- | --- |
| Logging | `<riwo/toolkit/logger.h>` | Named console and rotating-file loggers |
| Signals | `<riwo/toolkit/signal_slot.h>` | Synchronous, asynchronous, and backpressure delivery |
| Observers | `<riwo/toolkit/observer.h>` | ID-addressed callbacks dispatched by executor |
| Modules | `<riwo/toolkit/modules.h>` | Dependency-ordered application initialization |
| INI | `<riwo/toolkit/ini.h>` | Group and key access with synchronous and token-based file I/O |
| Command line | `<riwo/toolkit/args_parser.h>` | Option aliases, combined flags, positional arguments, help, and version output |

The umbrella header includes logger, modules, INI, and the command-line parser.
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

`toolkit::thread_pool()` returns the module's shared Asio thread pool. Prefer an
application-owned executor when isolation or deterministic shutdown order
matters.

The shared ownership and concurrency contract is in
[Execution and I/O model](io-model.md). Runnable logging, signals, observers,
and module programs are indexed in
[Toolkit examples](../../examples/README.md#toolkit).
