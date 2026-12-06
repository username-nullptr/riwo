# Coroutines

[User guide](README.md) · [简体中文](../zh_CN/coroutines.md)

The coroutine module is enabled by default. Include `<riwo/coro.h>` and link `Riwo::coro`. An `riwo::awaitable<T>` returns a value to the awaiting coroutine or to the completion selected when starting it.

## Start, suspend, and observe completion

~~~mermaid
sequenceDiagram
    participant M as Application
    participant E as io_context
    participant T as Coroutine
    M->>E: co_spawn with use_future
    M->>E: run
    E->>T: Begin compute
    T-->>E: Suspend on timer
    E->>T: Resume when timer fires
    T-->>M: Future receives 42
~~~

The following application prints `42`. `co_spawn` arranges execution, `context.run()` drives the timer and completion, and `done.get()` observes the final value or exception.

~~~cpp
#include <riwo/coro.h>
#include <iostream>

riwo::awaitable<int> compute()
{
    using namespace riwo::coro::literals;
    co_await 10_ms;
    co_return 42;
}

int main()
{
    asio::io_context context;
    auto done = asio::co_spawn(context, compute(), riwo::use_future);
    context.run();
    std::cout << done.get() << '\n';
}
~~~

In a program using the default Riwo runtime, you can schedule an awaitable with `riwo::post`, run `riwo::exec()`, and call `riwo::exit()` once its work finishes. In either case schedule the coroutine and drive an executor before waiting for the result.

## Run the shipped example

~~~sh
cmake --build build --config Release --target riwo.example.coro.basics
./build/output/examples/coro/basics
~~~

Use a [build with examples enabled](build.md). The demo shows a delay, `Future result: 42`, and `Moved to worker thread`. The output's thread IDs show where its continuations actually run. [Demo source](../../examples/coro/basics.cpp)

## Choose the first synchronization primitive

| Need | Start with | Important lifetime |
| --- | --- | --- |
| One task at a time | `coro::mutex` and `coro::unique_lock` | Await `lock.lock()`. The scope releases owned locks. |
| Several readers or one writer | `coro::shared_mutex` | Readers acquire with the shared API, writers with the exclusive API. |
| A fixed number of concurrent tasks | `coro::semaphore` | Release one permit after each successful acquisition and completed task. |
| Wait for shared state to change | `coro::condition_variable` | Hold the predicate's mutex when entering `wait`, and update the state while holding that same mutex. |

Keep each primitive and shared data alive until waiting and resumed tasks finish. For new code using an asynchronous API, first find its completion token overload. Passing `riwo::use_awaitable` selects a coroutine result where supported. [Synchronization examples](../../examples/README.md#coroutines) · [Advanced waits and timeouts](advanced/coroutines.md)
