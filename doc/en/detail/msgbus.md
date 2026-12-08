# Msgbus domains, endpoints, and backends

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/msgbus.md)

[Advanced Msgbus](../advanced/msgbus.md) covers application contracts. This page follows operations through the domain, endpoint queues, and transport.

The public umbrella exposes two layers. A participant creates publishers and subscriptions in its domain, which owns one backend. Topic-state authorities and replicas bind through the same domain endpoints and own a separate record for confirmed state or pending commits. A bus receipt reports the transport boundary. The topic-state result confirms the authoritative write. [Public entry point](../../../riwo/msgbus.h) · [Topic state implementation](msgbus-topic-state.md)

## State ownership and serialization

~~~mermaid
flowchart TD
    Participant --> Domain
    Domain --> State["domain_state"]
    State -->|owns| Backend
    State -->|tracks| Records["publisher_state / subscription_state"]
    Endpoint["publisher / subscription"] --> Records
    Endpoint -. weak domain reference .-> State
    Records -->|subscription owns| Queue["queue_state"]
    State -->|topic index| Queue
    Backend --> Local
    Backend --> UDP
    Backend --> SharedMemory["Shared memory"]
    Backend --> DBus["Optional D-Bus"]
~~~

The domain strand sequences startup, endpoint registration, publish, and close. A configuration mutex protects setup, the cached startup result, and synchronous publisher binding. A shared queue-group mutex protects queue budgets, stop flags, and dequeue. Callbacks run after releasing the queue lock and can use a separate executor. The simple API keeps weak domain references indexed by name, and a free publish creates a temporary publisher for one send.

[Domain](../../../riwo/msgbus/detail/domain_state.h) · [Endpoints](../../../riwo/msgbus/detail/endpoint_state.h) · [Queue](../../../riwo/msgbus/detail/queue.h) · [Name registry](../../../riwo/msgbus/simple.cpp)

## Open, cancellation, and subscription lifecycle

The first open freezes backend configuration. The strand calls the saved factory or starts the explicitly installed backend. Concurrent opens share the same startup and cached capabilities. Weak callbacks route backend delivery and diagnostics back to the live domain.

The completion adapter uses a promise for synchronous waits, rejects a blocking call made within the domain strand, and posts asynchronous results through the handler's associated executor and allocator. A request claims its completion handler once. Cancellation marks it before posting the cancellation step to the strand. Startup and registration wait cancellation can end the wait while backend work continues. Once a publish reaches the backend, cancellation passes through the request's signal. Closing a subscription has its own signal for pending backend registration.

The domain validates each subscription, then shares one backend registration among subscribers with the same key. Exact topics, `*`, and `#` are distinct registration keys. Per-key operations queue while registration or removal is busy. On success, the domain indexes the queue before completing registration waiters. Closing a subscription stops and removes its queue. The last subscriber removes the backend registration, unless backend close already owns cleanup. A registration that finishes during close is aborted and cleaned up.

[Domain operations](../../../riwo/msgbus/detail/domain_state.cpp) · [Completion adaptation](../../../riwo/msgbus/detail/completion.h) · [Request cancellation](../../../riwo/msgbus/detail/request.cpp)

## Publish, enqueue, deliver

The publisher freezes the payload before token initiation. Rvalue strings and byte vectors can be adopted, while borrowed inputs are copied. Each prepared publish gets a 16-byte ID with an eight-byte random domain prefix and an eight-byte increasing big-endian counter. The domain validates state, deadline, and size, tracks the request while it is in flight, and turns a successful backend completion into a receipt.

The backend's delivery entry validates the concrete address, payload, and deadline and looks up exact and whole-domain subscriptions. Matching queues share an immutable message. Best effort independently tries each queue, increments the affected drop counters, and reports queue-full diagnostics. Reliable delivery checks all receiving queues under one lock, reserves slots, verifies the deadline again, and commits to all of them within the same critical section. It reports `no_subscribers` when none match and `queue_full` when any lacks capacity.

Each subscription processes a FIFO and runs at most one callback at once. It releases message/byte budget as callback processing begins. The coroutine wrapper owns the message through suspension. Synchronous work runs in batches and yields between them. Exceptions are reported as `callback_failed`.

Publisher close rejects new sends and waits for canceled requests to settle. Subscription close empties pending delivery and waits for registration cleanup and any running handler. Domain close stops all queues, closes endpoints and backend, and waits for startup, outstanding topic operations, and endpoints to settle. It reports the first cleanup error and suppresses diagnostics once closed.

[Payload preparation](../../../riwo/msgbus/detail/publisher.h) · [Message owner](../../../riwo/msgbus/message.cpp) · [Queue implementation](../../../riwo/msgbus/detail/queue.cpp) · [Local backend](../../../riwo/msgbus/backend/local.cpp)

## Backend contract

A backend runs on the domain-provided serial executor and completes each operation once there. `async_start` returns the reliable-delivery, maximum-payload, and wildcard capabilities. Publish honors delivery level, deadline, and cancellation. Subscribe/unsubscribe perform any protocol work necessary for the exact key, and close settles pending operations including pending startup. The backend hands received messages to `backend_context::deliver` and sends diagnostics through `report`. The local backend calls delivery directly. UDP calls it with best effort after assembling a message.

[Backend interface](../../../riwo/msgbus/backend/interface.h) · [Extension tests](../../../test/functional/msgbus/extension.cpp)

## UDP wire and resource budgets

UDP validates multicast and resource configuration at startup, creates its send socket on first publish, and opens the receive socket on first registration. The last receive key removal closes the socket and clears the reassembly state. The writer limits pending publishes, sends a message's fragments sequentially, checks its deadline, and returns `backend_accepted` when all fragments were sent locally. The receiver applies packet and byte token buckets and filters group, domain, syntax, and topic before allocating reassembly state.

RBU/1 uses a 40-byte fixed header: signature/version, 16-byte message ID, payload length, fragment index, IPv4 group, stride, and lengths for domain/topic/legacy schema. Numeric fields use network byte order. The variable header and fragment bytes follow. The sender writes zero legacy-schema length. The receiver validates metadata consistency and copies each fragment into a bounded buffer indexed by sender endpoint and message ID. Arrival markers prevent duplicate progress within an entry. Completion transfers the payload to a message and frees the entry. Expiry and stalled-entry eviction bound memory under losses. Shutdown waits for pending socket and timer completions.

[UDP entry](../../../riwo/msgbus/backend/udp.cpp) · [Writer](../../../riwo/msgbus/backend/udp/writer.cpp) · [Receiver](../../../riwo/msgbus/backend/udp/receiver.cpp) · [Wire format](../../../riwo/msgbus/backend/udp/wire.cpp) · [Reassembly](../../../riwo/msgbus/backend/udp/reassembly.cpp) · [Functional tests](../../../test/functional/msgbus/)

## Shared-memory mapping and ring

Participants in the same named domain map a fixed-size region. Windows opens a named mapping and mutex scoped to the session and can check records after acquiring an abandoned mutex. Unix opens a file in the temporary directory keyed by effective user and domain, takes a `flock`, and maps the file with `MAP_SHARED`. On Unix, process exit releases the lock and the mapping file remains in the temporary directory. Publishers wait up to about 20 ms for the lock and return `queue_full` on timeout. Windows readers wait for the mutex after observing a new sequence so they can make progress under sustained writes. Unix readers try the lock without blocking. [Windows mapping](../../../riwo/msgbus/backend/shm/mapping_win.cpp) · [Unix mapping](../../../riwo/msgbus/backend/shm/mapping_unix.cpp)

The header contains a layout marker, slot count, payload limit, and latest committed sequence. Participants validate the shared layout. The slot count is a power of two and the mapping is capped at 64 MiB. Each slot has a validity marker, 32-bit sequence, topic and payload lengths, 16-byte message ID, and the topic and payload bytes. Under the lock, the writer clears the old marker, writes the new contents, marks the slot valid, and finally advances the committed sequence. If a writer exits mid-update, the reader can detect an incomplete overwrite by checking the marker and expected sequence. A successful write to the mapping returns `backend_accepted`. [Ring implementation](../../../riwo/msgbus/backend/shm.cpp)

Each receiving domain keeps its own cursor and starts at the current sequence when its first subscription registers. Windows publishers signal the domain's named event after committing a record. Receivers can read immediately on a signal and retain a timer to cover coalesced notifications and earlier publishers. A Windows batch examines up to 128 slots and stops once the copied payload reaches 1 MiB. Unix batches examine up to eight slots. Both copy matching messages while holding the lock and release it before domain delivery. A reader that falls behind the ring advances to the oldest retained slot and reports `queue_full`. Domain close drains the event wait and timer before releasing the mapping. [Shared-memory backend](../../../riwo/msgbus/backend/shm.cpp) · [Polling timer](../../../riwo/msgbus/backend/detail/poll_timer.h)

## D-Bus signals and connection lifecycle

Each domain opens a private session or system bus connection. The first subscription installs a match rule for the signal type, interface, path, member, and the domain in the first argument. The rule stays active through connection close. Publish-only connections avoid receiving copies of signals from other publishers. Riwo's domain dispatcher handles exact and whole-domain subscriptions. The signal uses path `/org/riwo/Msgbus`, interface `org.riwo.Msgbus1`, member `Message`, and signature `ssayay` for the domain, topic, 16-byte message ID, and payload. The receiver validates the signature, ID length, domain, topic, and payload size. The sender delivers a successful local publish directly to its own domain and skips signals from its own connection on receive. [D-Bus implementation](../../../riwo/msgbus/backend/dbus/dbus_unix.cpp)

Publish checks its deadline, budgets the signal and its envelope against the 8 MiB outgoing limit, queues the signal with libdbus, and attempts nonblocking I/O. The `backend_accepted` receipt confirms local submission. The backend checks enabled `DBusWatch` entries and keeps draining a ready connection, including when a read has only produced part of a signal. Each turn is limited to 16 I/O iterations and 32 incoming messages before yielding. An idle connection uses the configured poll interval. A bus disconnect reports `backend_unavailable` and stops polling. Close drains the timer before releasing the connection, which can discard outgoing data that was still queued. The installed static target resolves the libdbus dependency through pkg-config. [D-Bus build options](../../../riwo/msgbus/CMakeLists.txt) · [Installed CMake package](../../../cmake/RiwoConfig.cmake.in)

## IPC stress coverage

With `BUILD_TESTING` and `RIWO_BUILD_STRESS_TESTS` enabled, `riwo.stress.msgbus.shm` and `riwo.stress.msgbus.dbus` run four concurrent publishers and two independent receiving domains to check binary payloads, receipt IDs, per-publisher order, and exact and wildcard fanout. The shared-memory suite also pauses the receive executor to force ring overwrite, verifies the retained sequence and overrun diagnostic, and checks that delivery resumes. The D-Bus stress test is registered when D-Bus is enabled and `dbus-run-session` is available, and runs on an isolated session bus. The IPC functional suite covers exchange between separate processes. [Stress tests](../../../test/stress/msgbus_ipc.cpp) · [Cross-process functional test](../../../test/functional/msgbus/ipc.py)

Long polling intervals expose regressions in Windows event wakeups and D-Bus partial reads of large signals. The tests repeatedly close and recreate the subscription. Transport overrun diagnostics and individual subscription drop counters are tracked separately.

### Cross-process saturation

`riwo.stress.msgbus.shm.load` and `riwo.stress.msgbus.dbus.load` launch eight publisher processes offering 512 B messages concurrently. Each run offers `40,000 × RIWO_STRESS_SCALE` messages and recreates its fixture `RIWO_STRESS_REPEAT` times. One subscription stays active and another pauses its callbacks until its queue fills. The receiver checks binary payload integrity, per-publisher order, and duplicates. A new process sends a recovery probe that both subscriptions must receive. Output reports offered rate, publisher rejections, accepted messages that did not reach the active subscriber, subscription drops, transport overruns, and recovery time. Recovery timing starts when callbacks resume and includes probe process startup and time spent draining queued traffic. Saturation allows best-effort loss and reports the observed delivery rate. The process harness requires Python 3.8 or later. [Load peer](../../../test/stress/msgbus_ipc_load.cpp) · [Process runner and counters](../../../test/stress/msgbus_ipc_load.py)

### Performance benchmarks

`riwo.performance.msgbus.ipc` measures the local baseline and shared memory with matching workloads. `riwo.performance.msgbus.dbus` uses the same workload on an isolated session bus. The IPC cases use separate participants in one process and exercise the real shared mapping or bus connections. Both use a configured 1 ms polling interval. Workloads cover 64 B, 4 KiB, and 64 KiB payloads, with one or four subscribers. Each window drains and checks receipt IDs before advancing. After warmup, the median-duration sample of three reports publish and delivery rates, delivered payload bandwidth, and p50, p95, and p99 time from publish call to the last subscriber callback. [IPC benchmark](../../../test/performance/msgbus_ipc.cpp) · [Existing local and UDP benchmark](../../../test/performance/msgbus.cpp)

Enable `RIWO_BUILD_MSGBUS`, `BUILD_TESTING`, `RIWO_BUILD_STRESS_TESTS`, and `RIWO_BUILD_PERFORMANCE_TESTS`, then build in Release and run the tests below. Set `RIWO_PERFORMANCE_SCALE` to adjust the sample size. The D-Bus cases require build support and `dbus-run-session`.

```sh
ctest --test-dir build -C Release -V -R 'riwo\.(performance\.msgbus|stress\.msgbus\.(shm|dbus)\.load)'
```

[Replicated topic state](msgbus-topic-state.md)
