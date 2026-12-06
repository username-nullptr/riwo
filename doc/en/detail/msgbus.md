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

[Replicated topic state](msgbus-topic-state.md)
