# Coroutine synchronization design

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/coroutines.md)

The public synchronization objects in `riwo::coro` own small state machines. Their wait operations suspend an Asio coroutine and retain a completion record until the waiter settles. Use the [coroutine user guide](../advanced/coroutines.md) for API selection, examples, and shutdown order.

## State ownership and execution

| Component | State it owns | Coordination |
| --- | --- | --- |
| `mutex` | Atomic lock flag, queue of waiters | A short internal mutex serializes release and queue insertion. |
| `shared_mutex` | Reader count, a reader gate, and an underlying coroutine mutex | The reader gate serializes entry of the first reader and the underlying mutex separates the reader group from writers. |
| `basic_semaphore<Max>` | Atomic count of unassigned permits and a wait queue | A queue mutex serializes permit delivery and fallback to the counter. |
| `condition_variable` | Queue of wait records | Its mutex protects registration and removal. The caller's mutex protects the predicate and associated data. |
| `lock_wake_up` | One handler, a target executor, an optional timer, and an atomic completion flag | Notification and timer expiry compete for the same flag. The winner posts a single result. |
| `unique_lock`, `shared_lock` | Pointer to the synchronization object and a local ownership flag | A successful lock changes local ownership. Move transfers the flag and destruction releases an owned lock. |

Waits use the supplied executor or the current coroutine's executor. Internal locks cover state changes. Resumption through `asio::post` keeps user code out of the inline handoff path, including when many waiters release and reacquire in succession. The application retains the synchronization object, the lock wrapper used by a condition wait, and the data that wait accesses.

[Mutex](../../../riwo/coro/mutex.cpp) · [Shared mutex](../../../riwo/coro/shared_mutex.cpp) · [Semaphore](../../../riwo/coro/detail/semaphore.h) · [Condition variable](../../../riwo/coro/condition_variable.cpp)

## Acquiring, timing out, and handing off

1. `mutex` changes the free flag via compare-and-exchange. A semaphore attempts to decrement a nonzero permit count. An uncontended acquisition returns directly.
2. The slow path takes the queue lock and retries. This covers the window where release may have occurred after the first failed acquisition and before queue registration. If still blocked, it enqueues a `lock_wake_up` and, for a timed operation, starts its timer.
3. Unlock removes candidates in queue order. It transfers ownership by completing a live candidate with `true` and keeps the lock flag set for that new owner. If the queue is empty, unlock clears the flag. Semaphore release follows the same selection rule per permit and increments the counter when it has nobody to wake.
4. Timer expiry tries to complete the waiter with `false`. A later unlock, release, or notification skips that finished record. Expiry settles the caller's result. Queue removal is performed by the corresponding queue's drain path.
5. Whichever path wins the atomic flag cancels the timer where present and posts the result to the chosen executor. The handler is moved out exactly once, and the timer callback retains the record while it is pending.

This distinction between winning completion and physically removing a queue entry preserves lock and permit accounting. In particular, timing out a semaphore waiter leaves the next permit available for another waiter or for the counter. General semaphore release checks the count against `Max`. A binary semaphore has its own guard against a second release when its single permit is already available.

[Wake-up record](../../../riwo/coro/detail/wake_up.cpp) · [Timer setup](../../../riwo/coro/detail/wake_up.h)

## Shared acquisition

Exclusive acquisition uses the underlying mutex directly. Shared acquisition passes through the reader gate. If the count is already positive, it is incremented with an atomic update. At zero, the first reader acquires the underlying mutex and initializes the count. Shared release decrements it and releases the underlying mutex when the last reader exits.

A timed shared operation uses one deadline for the gate and for the first-reader acquisition. If the gate is acquired and the underlying mutex wait times out, the shared path releases the gate before returning `false`. The queue order within an underlying mutex is separate from any scheduling or reader/writer fairness policy.

## Condition wait and lock reacquisition

~~~mermaid
sequenceDiagram
    participant C as Consumer
    participant V as Condition queue
    participant P as Producer
    participant T as Timer
    C->>C: Acquire application lock and check predicate
    C->>V: Register waiter, then release application lock
    alt Notification wins
        P->>P: Update predicate under application lock
        P->>V: Notify
        V-->>C: Post completion with true
    else Timer wins
        T-->>C: Post completion with false
    end
    C->>C: Reacquire application lock
    C->>C: Recheck predicate and return or wait again
~~~

Registration and the unlock call run inside the condition queue's critical section. A producer using the same application mutex can therefore publish a state change after the waiter has registered. `notify_one` removes candidates until a live record wins. `notify_all` swaps the queue into a local list before attempting completion. The predicate overload uses the same absolute deadline over successive wakeups.

The completion says which wake-up path won. The public wait reacquires the lock before returning, including after timeout. Under contention, reacquisition can extend past the deadline, and the predicate can become true during that interval. The timed predicate overload evaluates it once more under the reacquired lock.

[Condition queue](../../../riwo/coro/condition_variable.cpp) · [Wait overloads and predicates](../../../riwo/coro/detail/condition_variable.h)

## Executor transitions and blocking bridges

Duration literals and delay operations use Core's timer waits. `coro::wait` bridges supported futures, threads, and thread pools through Core execution helpers. Thread/pool joins run off the waiting context and report completion to the awaiting coroutine. `goto_exec` posts a continuation on the specified executor. `goto_thread` creates a native thread and delivers the continuation there. Both return the prior executor. These transitions concern the continuation point. Existing I/O objects retain the executor assigned to them.

[Utility declarations](../../../riwo/coro/utils.h) · [Utility implementation](../../../riwo/coro/utils.cpp) · [Core runtime](core.md)

## Verification

| Case | Invariant |
| --- | --- |
| Contention followed by unlock | Queued acquisitions resume and the lock is usable after all waiters exit. |
| Mutex or semaphore timer wins | The result is `false` and later valid acquisitions still work. A timed-out waiter consumes no permit. |
| Shared reader group | Readers can overlap and exclusive work waits until the shared count reaches zero. |
| Predicate remains false after notification | The consumer waits again. When it returns, it owns the application lock. |
| Timer expires during a condition wait | The caller again owns the lock when the result is delivered. |
| Future or worker transition | Completion delivers the result and resumes execution on the selected continuation path. |

[Functional cases](../../../test/functional/coro/basic.cpp) · [Contention stress](../../../test/stress/coro.cpp) · [Runnable examples](../../../examples/README.md#coroutines)
