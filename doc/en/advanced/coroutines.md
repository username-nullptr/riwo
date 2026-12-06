# Coroutine waits and ownership

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/coroutines.md)

## Choose the operation

| Requirement | Interface | Completion and ownership |
| --- | --- | --- |
| Exclusive access to shared state | `mutex` with `unique_lock` | A successful acquisition gives exclusive ownership until unlock or scope exit. |
| Allow concurrent readers | `shared_mutex` with `shared_lock` for readers or `unique_lock` for writers | Release the same kind of lock that was acquired. To switch from reader to writer, release the reader lock, acquire the writer lock, and revalidate what you read. |
| Limit concurrent operations | `basic_semaphore<Max>`, `semaphore`, or `binary_semaphore` | One successful acquire consumes one permit. Pair it with one release once the protected work has finished, including exception paths. |
| Wait for a shared condition | `condition_variable` with an already-owned `unique_lock` | The wait releases the lock and acquires it again before returning. Keep the predicate and its data under the same lock. |
| Wait for work or time | `coro::wait`, Core timer waits, or the coroutine duration literals | Retain objects such as futures or threads through completion and observe their outcome. |

`try_lock()` and `try_acquire()` try immediately. The `_for` and `_until` forms suspend on contention, then return `true` on acquisition or `false` without ownership. Keep a common time budget across multiple steps with a `steady_clock` deadline. Release a permit only after acquisition and use a scope guard for work that can throw. Track capacity in addition to the initial permit count.

## Wait for a predicate with a deadline

This complete program links against `Riwo::coro`. With no arguments, the producer sets the predicate and the consumer prints `ready`. Supply `--timeout` to leave the predicate false and see `deadline expired`.

~~~cpp
#include <riwo/coro.h>
#include <chrono>
#include <future>
#include <iostream>

using namespace std::chrono_literals;

struct readiness {
    riwo::coro::mutex mutex;
    riwo::coro::condition_variable changed;
    bool ready = false;
};

riwo::awaitable<bool> consume(readiness &state)
{
    riwo::coro::unique_lock lock(state.mutex);
    co_await lock.lock();
    co_return co_await state.changed.wait_for(lock, 100ms, [&] {
        return state.ready;
    });
}

riwo::awaitable<void> produce(readiness &state)
{
    riwo::coro::unique_lock lock(state.mutex);
    co_await lock.lock();
    state.ready = true;
    lock.unlock();
    state.changed.notify_one();
}

int main(int argc, char **)
{
    asio::io_context context;
    readiness state;
    auto consumer = asio::co_spawn(context, consume(state), riwo::use_future);
    std::future<void> producer;

    if (argc == 1)
        producer = asio::co_spawn(context, produce(state), riwo::use_future);

    context.run();
    if (producer.valid())
        producer.get();
    std::cout << (consumer.get() ? "ready\n" : "deadline expired\n");
}
~~~

The predicate is checked under the lock before suspension and after the lock has been reacquired. The producer writes under the same lock and notifies after releasing it. This also works when the producer runs before the consumer starts to wait. The stored predicate already represents that state.

The timed wait without a predicate reports whether notification won. The predicate overload reports its final value. On a timeout, the wait still reacquires the lock before returning. Reacquisition can extend past the deadline, and a state change while reacquiring can yield a true predicate. Use the result while the predicate's lock is held.

[Condition-variable sample](../../../examples/coro/condition_variable.cpp) · [Timed wait implementation](../../../riwo/coro/detail/condition_variable.h)

## Set a concurrency budget and return permits

~~~mermaid
flowchart TB
    Work["New work item"] --> Get{"Permit acquired?"}
    Get -->|Yes| Hold["Scope owns one permit"]
    Get -->|Deadline| Busy["Return busy or defer"]
    Hold --> Finish["Finish or unwind"]
    Finish --> Release["release"]
~~~

Construct `basic_semaphore<N>` with the current number of available permits. Acquire before spending the limited resource, and release one permit on every completion path. The deadline limits admission and can expire before work starts. Use a separate deadline or cancellation path for work already admitted.

Link this small check to `Riwo::coro`. It borrows both permits, verifies that another timed acquire expires, then releases one and acquires it again. It exits successfully only after both permits have been returned. Move the same scoped ownership into each job for an actual worker pipeline.

~~~cpp
#include <riwo/coro.h>
#include <chrono>
#include <iostream>

using slots_t = riwo::coro::basic_semaphore<2>;
using namespace std::chrono_literals;

struct permit {
    explicit permit(slots_t &slots) : slots(slots) {}
    permit(const permit &) = delete;
    permit &operator=(const permit &) = delete;
    ~permit() { slots.release(); }
    slots_t &slots;
};

riwo::awaitable<int> check_admission(slots_t &slots)
{
    co_await slots.acquire();
    const permit first(slots);
    {
        co_await slots.acquire();
        const permit second(slots);
        if (co_await slots.try_acquire_for(5ms)) {
            const permit unexpected(slots);
            co_return 1;
        }
        std::cout << "admission timed out\n";
    }

    if (!co_await slots.try_acquire_for(50ms))
        co_return 2;
    const permit next(slots);
    std::cout << "permit acquired after release\n";
    co_return 0;
}

int main()
{
    riwo::io_context_t io;
    slots_t slots(2);
    auto done = asio::co_spawn(io, check_admission(slots), riwo::use_future);
    io.run();
    const auto result = done.get();
    return slots.count() == 2 ? result : 3;
}
~~~

Run the shipped `semaphore` to see six independently scheduled jobs compete for two permits. The final line reports `maximum concurrency = 2`. Read `done.get()` after processing completions, or use a completion callback to observe task exceptions in an existing service.

[Concurrent semaphore example](../../../examples/coro/semaphore.cpp) · [Shared-mutex example](../../../examples/coro/shared_mutex.cpp) · [Semaphore API](../../../riwo/coro/semaphore.h)

## Switch execution and finish work

- `goto_exec` resumes at the requested executor. `goto_thread` resumes on a new native thread. Both yield the previous executor. Save it and switch back before touching state confined to that executor. For recurring blocking work, use an application-owned pool with a bounded workload.
- `coro::wait` accepts supported futures, joinable threads, and thread pools. A future may deliver an exception. Arrange for the target work to finish independently of the locks held by the waiting coroutine.
- Keep the critical section around shared-state access. If an operation can suspend or call user code, decide whether to release before the call and revalidate after reacquiring. A semaphore permit can instead represent ownership of a resource throughout an asynchronous operation.
- During shutdown, stop starting new tasks, change the shared shutdown predicate under its mutex, and notify waiters. Check that permit holders and mutex owners finish and release. Wait for running coroutines through their futures or completion handlers before destroying primitives and stopping the context. When using detached operations, track their completion through application-owned state.

[Executor and I/O rules](io-model.md) · [Coroutine design](../detail/coroutines.md) · [Runnable examples](../../../examples/README.md#coroutines)
