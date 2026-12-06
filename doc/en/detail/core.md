# Core design and implementation

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/core.md)

Core provides the runtime and completion model, shared value types, codecs, and thread primitives used by the other Riwo modules. It also owns the adapters for the Asio provider selected at build time. [Core entry points](../core.md) · [Integration rules](../advanced/core.md)

## Shared runtime and object ownership

| State | Owner and lifetime |
| --- | --- |
| Default context and exit state | The process runtime keeps the context for process lifetime. An atomic running flag and exit code communicate with `exit`. The lifecycle mutex protects the active `exec` invocation. |
| Application context | The application constructs and drives it. `exec(context)` runs it with a work guard. The detached variant borrows the context, which must survive the detached work. |
| Scheduled callable or coroutine | Scheduling templates place the work in the submission or coroutine state. Captured pointers, references, and views still follow the application's ownership. |
| Delayed and periodic work | The operation owns the timer and a shared cancellation flag. The cancellation handle can set the flag and dispatch timer cancellation on its executor. |
| Completion properties | At initiation, token adapters take the handler's associated executor, allocator, and cancellation slot where the operation supports them. Object affinity is decided at the owning object. |

The process `exec` rejects nesting, restarts the context, and holds a work guard while running. A stop without a Riwo exit can restart the default loop. `exit` publishes the result and stops the context. If a handler throws out of `run`, `exec` releases its guard and clears active state before propagating the exception. This makes a subsequent invocation possible.

[Runtime state](../../../riwo/core/execution.cpp) · [Asio adapter](../../../riwo/core/asio/) · [Scheduling templates](../../../riwo/core/detail/execution.h)

## Submission, timers, and completion

~~~mermaid
flowchart TB
    Submit["Submit callable to an executor"] --> How{"Scheduling operation"}
    How -->|post| Queue["Enqueue on the target executor"]
    How -->|dispatch| Decide{"Target permits inline dispatch?"}
    Decide -->|Yes| Inline["Invoke through the dispatch path"]
    Decide -->|No| Queue
    Queue --> Run["Context runs the queued work"]
~~~

1. Scheduling normalizes a context or executor and classifies work as a callable or an awaitable. Plain work uses Asio dispatch or post. Coroutine work uses `co_spawn`. The post path adds a scheduling point before coroutine work, since `co_spawn` can dispatch.
2. `local_dispatch` adapts work to a locally driven context. A pumpable context is run in short `run_one_for` steps until the operation records completion. A context such as a thread pool already drives its own work, so the local pump waits for its terminal state. The token and overload determine who runs that pump and who receives the result.
3. A delayed post runs after its timer succeeds and after checking the shared cancellation flag. Periodic work advances an absolute steady-clock expiry by the period and waits for an awaitable tick before advancing. Slow ticks can therefore bring later expiry times close together. Cancellation on the executor prevents future ticks once observed, while a tick already in progress follows its own completion path.
4. Completion tokens map the operation's signature to a callback, coroutine, future, or another supported result form. Error adapters preserve the code, package it in a tuple or expected value, or allow the selected token to turn it into an exception. `post_completion` uses associated handler properties to deliver on the appropriate executor.

The timed expected-operation helper keeps operation and timer state together. Under a mutex, it records which side completed first with a result and marks both completion flags. Timer success asks the operation to cancel. Operation completion with a result asks the timer to cancel. Cancellation arriving during initiation is staged until both sides have started. The normal terminal path waits for both completions, clears the caller slot, then delivers the chosen result once. Failed initiation has an explicit exception path. A timed-out result can therefore arrive after the operation's cancellation and cleanup have settled.

[Scheduling and timer code](../../../riwo/core/detail/execution.h) · [Token properties](../../../riwo/core/operation/) · [Timed expected operation](../../../riwo/core/detail/async_expected.h) · [Error category normalization](../../../riwo/core/detail/async_expected.cpp)

## Data representation and checked boundaries

| Facility | Representation, validation, and failure |
| --- | --- |
| C++ and Asio vocabulary | `cxx/` supplies feature detection, concepts, traits, formatting, and exception helpers. `asio/` normalizes executor, buffer, and endpoint types over the selected provider. Standalone optional/expected headers choose the available implementation. `sys_expected` uses the system error vocabulary. |
| Values and containers | `value` stores text and delegates conversion to typed parsers. Containers expose key/value and string operations used by protocol fields and settings. Conversions check parse results. Keep raw, validated, and formatted text distinct at call sites. |
| URL and text | The URL parser separates authority, path, query, and fragment, and relative resolution merges a reference with the chosen base. Percent encoding works separately from URL structure. Wildcard matchers implement routing-friendly text matching and MIME helpers classify data using name or bytes. |
| Serialization | Scalar, container, chrono, custom, and Asio codecs share the endian and decode-result vocabulary. Sized values read a length or count before decoding. Some container decoders allocate from that count. Check a domain-specific message size and count limit before such allocation when decoding external data. |
| Paths and registration | The executable facade selects the native path discovery implementation and uses that directory to resolve relative paths. Flags and static registration are typed building blocks for modules that need bit sets or startup registration. |

[Value conversion](../../../riwo/core/detail/value.h) · [URL implementation](../../../riwo/core/url.cpp) · [Serialization](../../../riwo/core/serialization/) · [Executable paths](../../../riwo/core/executable.cpp) · [MIME](../../../riwo/core/mime_type.cpp)

## Thread coordination and queue transitions

Balanced atomic locks attempt an acquire transition immediately. A contended mutex parks with atomic wait and unlock performs a release transition with notification where needed. The low-latency policy spins. The shared variant represents ownership and contention in a shared state, with distinct reader and writer operations. The `jthread` wrappers select native stop/join support or provide a fallback with shared stop state and callback registration. Requesting stop changes that state and calls registered callbacks. A thread still has to cooperate and exit before joining completes.

### Linked queue

Enqueue reserves capacity, constructs a node, and links it through an atomic tail path. Dequeue advances the head and retires the old one. Hazard records protect the nodes an operation accesses. Reclamation scans the records before recycling retired storage. This separates logical removal from when a node can be reused. Capacity can bound new admission while already enqueued data remains available.

### Circular queue

A producer observes a cell sequence, reserves an enqueue position, constructs the element, and publishes the readable sequence. A consumer checks the readable sequence, transfers the element, and advances the sequence for reuse after wraparound. If construction throws after reservation, the sequence still advances with a skipped cell so later elements remain reachable.

The dynamic variant separates logical capacity from allocated block storage. Growth can add a block. Shrinking updates the admission limit, and a later compaction can transition to a smaller block. Hazard records and retirement protect old blocks until active readers and writers have moved off them. Queue observations such as `size()` and `full()` are snapshots, so the result of the actual push or pop decides the next action.

[Atomic mutex](../../../riwo/core/detail/atomic_mutex.h) · [Shared mutex](../../../riwo/core/detail/shared_mutex.h) · [Queue internals](../../../riwo/core/detail/lock_free_queue.h) · [Joining thread](../../../riwo/core/detail/jthread.h)

## Verification

| Case | What to check |
| --- | --- |
| Dispatch, post, delay, and cancellation | Correct scheduling semantics, a cancelled timer ticking no further after it observes cancellation, and delivery on the associated executor. |
| Handler exception and context restart | The active state exits cleanly and a new `exec` can run. Local work completion carries its exception to the consumer. |
| Queue contention, resizing, and element lifetime | Values already accepted stay reachable and retired nodes or blocks are reclaimed after live references are safe. |
| Joining thread stop and callback races | Cooperative exit, callback lifetime during concurrent stop, and move/join ownership. |
| Input and conversion | URL and wildcard edge cases, endian conversions, buffers, and typed value results. |

[Runtime cases](../../../test/functional/core/runtime.cpp) · [Facilities cases](../../../test/functional/core/facilities.cpp) · [Thread cases](../../../test/functional/core/jthread.cpp) · [Stress cases](../../../test/stress/core.cpp)
