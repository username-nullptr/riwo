# Utilities

Language: English | [简体中文](../zh_CN/utilities.md)

| Property | Value |
| --- | --- |
| Build option | `RIWO_BUILD_UTILITIES=ON` (default OFF) |
| Source-tree target | `riwo.utils` |
| Installed target | `Riwo::utils` |
| Umbrella header | `<riwo/utils.h>` |
| Depends on | Coroutines, System, and spdlog |

Utilities contains application-level facilities that do not belong to the
protocol stack.

## Header map

| Area | Preferred header | Main facilities |
| --- | --- | --- |
| Logging | `<riwo/utils/logger.h>` | Named console and rotating-file loggers |
| Settings | `<riwo/utils/settings.h>` | Named INI-backed settings and change signals |
| Signals | `<riwo/utils/signal_slot.h>` | Synchronous, asynchronous, and backpressure delivery |
| Observers | `<riwo/utils/observer.h>` | ID-addressed callbacks dispatched by executor |
| Modules | `<riwo/utils/modules.h>` | Dependency-ordered application initialization |

The umbrella header includes logger, settings, and modules. Include signal/slot
or observer directly when using those facilities. Process
management belongs to [System](system.md).

## Logging and settings

`utils::logger` manages named console and file loggers. Configuration covers
paths, levels, rotation, timestamps, and formatting. File sinks write
asynchronously; call `logger::flush()` when persistence must be observed before
continuing or exiting.

`utils::settings` wraps `riwo::ini` as a named instance and exposes
`changed` and `loaded` signals. Use `get()`/`set()` for values and
`ini()` when direct persistence control is required.

## Signals, observers, and module startup

`utils::signal<Signature>` supports three delivery modes:

| Mode | Delivery |
| --- | --- |
| `sync` | Invoke slots in the caller |
| `async` | Queue slots on an executor |
| `backpressure` | Queue on an executor and block until delivery completes |

Do not invoke backpressure delivery from the same executor thread that must run
the slots. Dispatch owns value arguments, but views, pointers, references, and
objects captured by slots remain the caller's responsibility.

`utils::observer` routes indexed callbacks by stable object ID and unregisters
on destruction. `utils::modules` registers named initializers, orders them by
declared dependencies, and supports synchronous or asynchronous initialization.

`utils::thread_pool()` returns the module's shared Asio thread pool. Prefer an
application-owned executor when isolation or deterministic shutdown order
matters.

The shared ownership and concurrency contract is in
[Execution and I/O model](io-model.md). Runnable logging, settings, signals,
observers, and module programs are indexed in
[Utilities examples](../../examples/README.md#utilities).
