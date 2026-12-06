# Executors, completion, and shutdown

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/io-model.md)

## Select the executor at the ownership boundary

| Owner | Choose it when | Operational rule |
| --- | --- | --- |
| Riwo default context | A small program needs one process-wide loop | Schedule through `riwo::post` or `dispatch`, run `exec()`, and call `exit(code)` after application cleanup. |
| Application-owned `io_context` | The service owns threading or isolation policy | Run the context while operations and completions are outstanding. Use a work guard when the loop must survive periods with no operations. |
| Strand on a multi-thread context | The same state is accessed from multiple handlers | Construct and submit stateful I/O on the owner strand. Keep initiation, callbacks, cancellation, and close on this path. |
| Worker pool | A task can block on file access, external code, or CPU work | Move owned inputs into the job and post its result back before mutating state confined to the I/O executor. |

An association on the final handler governs that handler. Calls from unrelated threads still need to go through the state owner's strand. Two contexts are useful only if both are driven and every cross-context dependency has a completion path.

## Select completion and error handling together

| Entry style | Caller receives | Failure handling |
| --- | --- | --- |
| Sync overload | Result or completion before return | Check the supplied error code or catch the documented exception. Avoid calls that must wait on the very strand they occupy. |
| `use_awaitable` or `use_future` | Coroutine result or future | A completion error normally becomes an exception. Use `as_tuple` or `as_expected` where supported to branch on returned data. Check the future only where blocking is safe. |
| Callback | The published completion signature | Keep callback state alive until delivery and check the association used for execution, allocation, and cancellation. |
| `deferred` or `detached` | Delayed initiation or a discarded result | Keep borrowed state valid through initiation and completion. For detached work, make lifetime and final outcome observable through the application where needed. |

Consult the operation's overload constraints. Timeout adapters and cancellation slots only apply where supported. Cancellation requests completion and can race with successful I/O or an already-observed side effect. During shutdown, observe the actual completion and interpret the result at the right layer, such as an HTTP response or a Msgbus publish receipt. [Core operation internals](../detail/core.md)

## Spend one deadline across several waits

Where an operation supports `redirect_time`, pass a timeout along with the completion token. The directory watcher example uses `watcher.wait(riwo::redirect_time(riwo::use_future, 2s))` on a running context. For a multi-step operation, keep one deadline in your caller and recompute the remaining duration before each step. Branch immediately once the budget is exhausted. In directory watches, a zero relative timeout waits indefinitely. Applying the original duration again at each step can give a longer total wait than intended.

Use a per-operation cancellation slot where the API supports it. For example, an async INI load can use `asio::bind_cancellation_slot`, while a directory watcher offers `watcher.cancel()`. A timeout or cancellation can race with success. Observe the result before reusing the object or publishing a business outcome.

[Watcher example](../../../examples/system/directory_watcher.cpp) · [Asynchronous INI workflow](toolkit.md#reload-and-save-an-ini-file)

## Cancel through the owner and drain the completion

The following program uses `Riwo::core`. Two threads can run the same context, and the timer's setup, cancel, and completion all take place on the owner strand. It prints `cancelled` before the function exits.

~~~cpp
#include <riwo/core/execution.h>
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    using namespace std::chrono_literals;

    asio::io_context loop;
    auto owner = asio::make_strand(loop);
    asio::steady_timer timer(owner);

    asio::post(owner, [&] {
        timer.expires_after(1h);
        timer.async_wait(asio::bind_executor(owner, [](riwo::error_code error) {
            if (error == asio::error::operation_aborted)
                std::cout << "cancelled\n";
        }));
        asio::post(owner, [&] { timer.cancel(); });
    });

    std::jthread worker([&] { loop.run(); });
    loop.run();
    worker.join();
}
~~~

A service typically has more than one outstanding operation. Apply the same ordering across the service:

1. Post shutdown to the owner and close the entry point for new work.
2. Cancel timers and waits, and send protocol close where applicable. Stop acceptors before closing their dependent sessions.
3. Wait for result handlers. Keep buffers, protocol objects, worker state, and the relevant executors alive during this period.
4. Release dependent objects and reset work guards after the last required completion. Let contexts finish and join their threads. Use a forced stop only when the application can abandon the queued work safely.

~~~mermaid
sequenceDiagram
    participant A as Service owner
    participant S as State strand
    participant I as Outstanding I/O
    A->>S: Begin shutdown
    S->>I: Cancel and keep driving
    I-->>S: Final operation completion
    S-->>A: Release resources and stop
~~~

## Diagnose stalls

| Symptom | Check first |
| --- | --- |
| Operation started but no completion arrives | Check that the I/O and completion executors are both running and that a required work guard was retained. |
| Shutdown blocks in a callback | Look for a blocking wait on work that must run on the same strand or on a stopped worker. |
| Completion touches destroyed data | Trace ownership separately from the token. A captured view, reference, or pointer continues borrowing through cancellation. |
| A new operation fails while another is active | Check the object's overlap rules. WebSocket read operations share one slot. HTTP response bodies and Msgbus callbacks have separate completion boundaries. |

[Core execution example](../../../examples/core/execution.cpp) · [Coroutine ownership](coroutines.md) · [HTTP body lifetime](http.md) · [WebSocket lifecycle](websocket.md) · [Msgbus endpoint lifecycle](msgbus.md)
