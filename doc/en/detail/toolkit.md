# Toolkit design and implementation

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/toolkit.md)

Toolkit owns logging, settings and argument parsing, local signal delivery, and module startup. It uses Core's executor and value facilities and uses spdlog for log sinks. [Toolkit usage](../advanced/toolkit.md)

## State owners

| Area | State and concurrency boundary |
| --- | --- |
| Logger | Named logger registry plus each logger's configuration and sinks. Writes read the active configuration under the shared lock. Reconfiguration and flush take the exclusive path. |
| Configuration | Argument results, INI data, and typed configuration values. The selected value and its source are recorded per field. |
| INI file work | Operation owns the requested path, optional save snapshot, cancellation flag, and handler. File execution uses the worker; publication and completion use the associated executor. |
| Signal and observer | Signal holds connections, observer registry indexes target objects by ID. Submission chooses argument and target ownership based on slot type. |
| Modules | Registry owns the dependency graph, ordered nodes, pending count, node outcomes, and lifecycle phase. |

## Logger configuration, output, and flush

1. The configuration path validates options and prepares replacement file sinks before changing the active set. Failure keeps the current configuration available.
2. A write chooses the logger's formatter and sink levels under the active configuration. Structured fields and source location are serialized with the message. JSON Lines escapes field names and values and delimits each record by a newline.
3. File work is submitted to spdlog's asynchronous queue with a blocking overflow policy. File writes can therefore backpressure a producer. Console output and the asynchronous file path retain the configured format.
4. Flush puts a marker through the same private single-worker queue and waits for its barrier. This makes completion observable even with providers whose async flush only enqueues a request. Reconfiguration drains pending work where required before applying the new format.

[Logger facade](../../../riwo/toolkit/logger.h) · [Sinks, formatter, and barrier](../../../riwo/toolkit/logger.cpp) · [Runtime tests](../../../test/functional/toolkit/runtime.cpp)

## Parse, select, and publish settings

~~~mermaid
sequenceDiagram
    participant A as Calling executor
    participant W as File worker
    participant D as INI state
    A->>W: Start async load of selected path
    W->>W: Parse into temporary data
    W-->>A: Parsed data or error
    A->>A: Check completion and cancellation
    A->>D: Replace data on success
~~~

The argument parser separates scan results from process exit. It interprets aliases, grouped options, subcommands, positionals, and the `--` boundary. Help and version are returned as parse outcomes. The legacy convenience entry prints and exits.

Typed configuration visits fields in schema order. For each field it selects the first available CLI, environment, INI, or default value, then converts and validates the selected text. Invalid selected input produces a diagnostic for that source. Resolution records the selected source and key alongside successful values. This makes it possible to explain a field's result without re-reading the sources.

INI open/read parses into a temporary value and publishes it after success. Asynchronous load owns the path, parses on the file worker, then rechecks cancellation on the completion executor before installing the data and calling the handler. Async save captures a data snapshot and later writes a temporary file beside the target. It checks cancellation before replacing the target. A completed replacement is already a filesystem side effect. The replacement plus cancellation path avoids exposing a partially written target file. Serialize mutation with load and save decisions at the application boundary.

[Argument scanning](../../../riwo/toolkit/args_parser.cpp) · [Source selection](../../../riwo/toolkit/config.cpp) · [INI snapshots and cancellation](../../../riwo/toolkit/detail/ini.h) · [INI worker and commit](../../../riwo/toolkit/detail/ini.cpp)

## Signals and observer delivery

Signals retain connection state and select the connected slots for a dispatch. Synchronous slots run inline when the selected dispatch mode allows it. Queued delivery captures an argument representation and, for observer-backed operations, checks target lifetime as the relevant adapter requires. A value in the queued state can still contain a borrowed reference or view. Backpressure delivery aggregates pending slot completions. A blocking emitter waits on them, while an awaitable emitter can suspend.

An observer is identified by an ID whose registration can be removed. Resolve the ID through the observer registry. The lifetime chosen by the adapter determines whether a queued invocation is skipped or holds a target through execution. Removing a registration affects future lookup, and work that has already acquired state has a separate completion lifetime.

[Signal implementation](../../../riwo/toolkit/detail/signal_slot.h) · [Observer registry](../../../riwo/toolkit/detail/observer.cpp) · [Signal and observer cases](../../../test/functional/toolkit/basic.cpp)

## Dependency startup and rollback

~~~mermaid
flowchart TD
    Register["Register initializers and cleanup"] --> Sort["Topological validation"]
    Sort -->|valid graph| Start["Start ready nodes"]
    Sort -->|cycle| Reject["Report graph error"]
    Start --> Outcome["Record node outcomes"]
    Outcome -->|all ready| Running["Running"]
    Outcome -->|missing, blocked, or failed| Rollback["Reverse-order rollback"]
    Running --> Stop["Reverse-order stop"]
    Rollback --> Stopped["Stopped and report result"]
    Stop --> Stopped
~~~

The registry derives a stable traversal from parent counts and outgoing edges, and detects a cycle before running initializers. Independent ready nodes can run concurrently. A node schedules its children when their last parent settles. A failed or missing ancestor marks dependent work blocked. The pending count lets the coordinator wait until every node outcome is known. Startup results separate failed, unregistered, and blocked nodes and retain startup exceptions.

On failure, rollback consumes cleanup callbacks for successfully initialized nodes in reverse order. Normal stop also handles eligible cleanup-only nodes. Direct stop from idle can run standalone cleanup. Phase checks reject a conflicting stop during startup or shutdown. Each cleanup callback is consumed at most once. Cleanup exceptions are collected and remaining callbacks still execute.

[Module state and scheduling](../../../riwo/toolkit/modules.cpp) · [Module verification](../../../test/functional/toolkit/modules.cpp) · [Runnable lifecycle example](../../../examples/toolkit/modules/main.cpp)

## Verification

| Case | Expected behavior |
| --- | --- |
| Invalid logger replacement or flush with queued writes | The previous valid state remains usable. Flush returns after accepted file work reaches the barrier. |
| Invalid higher-priority config | The diagnostic identifies the actual selected source. Good values keep source information. |
| Cancelled INI load or failed save | Publication checks cancellation and completed file replacements are distinguishable from interrupted or failed writes. |
| Async slots with observer teardown | Captures, argument storage, and target ownership follow the chosen delivery path. |
| Dependency cycle, failing initializer, or throwing cleanup | Detect the graph error or report startup status. Roll back successful initializers, and finish cleanup even after a callback throws. |

[Toolkit functional suite](../../../test/functional/toolkit/)
