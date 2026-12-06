# Execution and I/O

[User guide](README.md) · [简体中文](../zh_CN/io-model.md)

## Follow an operation through completion

An executor determines where scheduled work runs. An `io_context` executes its queued work while a thread calls `run()`. Use Riwo's process-wide context for small examples or run an application-owned context when the application controls services and threads. `<riwo/core/execution.h>` exposes `post`, `dispatch`, `exec`, and `exit`.

~~~mermaid
sequenceDiagram
    participant App as Application
    participant Owner as Running executor
    participant IO as I/O object
    App->>Owner: Schedule work
    Owner->>IO: Initiate with a token
    IO-->>Owner: Report result or error
    Owner-->>App: Resume or call handler
~~~

The operation's token chooses how you receive the result. For a simple command-line client, use a synchronous overload if the module supports it. Check the returned error or catch the documented exception. Inside a coroutine, use `co_await` on the operation with `riwo::use_awaitable`. Keep the context running until the coroutine finishes. A future lets another thread wait for completion. A callback receives the declared result arguments.

## Choose synchronous or asynchronous use

| When starting out | Approach |
| --- | --- |
| Read an HTTP reply in a one-shot command | Start with the synchronous client example. Check I/O results and the HTTP status separately. |
| Wait for a timer or socket in a service | Drive the context and await operations, allowing other handlers to run while your task waits. |
| Run a synchronous Msgbus API | Drive its domain executor on another thread. Within the domain strand, use an async token for operations that wait. |
| Use one object from several event-loop threads | Assign it an owning strand and post all its initiation, cancellation, and closure to the same strand. |

[HTTP client examples](http.md) · [Coroutine example](coroutines.md) · [Msgbus lifecycle](msgbus.md)

## Own state from start through completion

Writing `use_awaitable` or attaching a handler changes how the result is delivered. The module's API still determines whether it borrows a buffer, string view, or I/O object. Keep a borrowed buffer valid until the operation completes. For a deferred operation, also keep required state alive until actual initiation. A cancellation request starts cleanup. It can race with successful completion, and buffers must stay valid while the result is pending.

Shutdown usually follows the same sequence as completion. Stop admitting new work, ask active operations to cancel or finish, then wait for the resulting completions before destroying state or stopping executors. A socket close, a WebSocket close handshake, and stopping a context have different completion points.

[Timer and queueing demo](../../examples/core/execution.cpp) · [Advanced execution and shutdown](advanced/io-model.md)
