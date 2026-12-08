# Msgbus delivery and topic state

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/msgbus.md)

Msgbus routes byte messages by domain and topic. One domain owns one backend. The topic-state layer builds replicated values and commit acknowledgement on top of regular endpoints. Use a local participant for in-process routing. Across processes, choose UDP, shared memory, or D-Bus. [Module entry point](../../../riwo/msgbus.h) · [Design](../detail/msgbus.md)

## Open the domain before binding endpoints

1. Construct a `participant` with a running Asio context or executor. The default scheduler is `riwo::get_executor()`. An omitted name uses the process default, initially `default`. `set_default_domain` changes future unnamed construction and simple API lookup. Invalid names or executors fail during construction.
2. Choose a backend before the first `open`. The built-in factory creates a separate local backend for each domain. `set_default_backend(factory)` changes the factory copied by newly constructed domains. `participant.set_backend` installs an explicit backend for one domain. Reject empty factories or backend objects and check errors from both setters. A throwing factory or null result makes `open` report `backend_unavailable`.
3. Wait for `open` to finish. Concurrent opens share the startup result. A failed or closed domain can be replaced by a new domain. Endpoints bound before startup completes report `not_connected`.
4. Bind publishers and register subscriptions. To manage endpoints independently, borrow `participant.domain()` or own a domain and call the endpoint's `open`. An already-open endpoint reports `already_open`. Once closed it can be bound again. Move transfers the endpoint's state and cleanup responsibility. A deferred operation that already captured domain state continues using that state.

A default alias uses `asio::any_io_executor` and a valid domain-backed handle exposes a type-erased strand. With an explicit executor type, use the matching `basic_*` handles throughout. The domain still runs backend work on its strand. [Participant](../../../riwo/msgbus/participant.h) · [Domain](../../../riwo/msgbus/domain.h) · [Backend startup](../detail/msgbus.md#open-cancellation-and-subscription-lifecycle)

## Choose addresses, payloads, and delivery

A domain name has 1–128 bytes and permits lowercase ASCII letters, digits, dots, underscores, and hyphens. A topic consists of nonempty slash-separated segments, also permits uppercase letters, and has a 1024-byte limit. Publish to a concrete topic. Exact subscriptions match the whole topic. `*` and `#` each select the whole domain when the backend supports them. Omitting the topic in `participant.subscribe` uses `*`. An explicitly empty topic fails.

Use `set_domain` and the free functions when routing by process-wide name fits the application. The registry keeps weak references, so the application still opens, owns, and closes the domain. An empty address domain selects the current default name. Omitting the whole subscription address selects all topics in that domain. Use `unset_domain` when the registry entry is no longer needed. [Simple API example](../../../examples/msgbus/simple.cpp)

The received message carries `message::source`, its ID, and shared immutable bytes. The publish call adopts movable strings and byte vectors or copies supported borrowed input before returning, including when initiation is deferred. `text()` and `bytes()` return views. Keep a message copy or its owning payload while using them. For embedded zero bytes, pass a length-bearing string or byte buffer. Define text encoding and binary layout between your producers and consumers. Core codecs can produce bytes directly for publishing.

| Configuration | Success and capacity |
| --- | --- |
| Local, best effort | `backend_accepted` follows a delivery attempt. Success is possible with zero subscribers. If a queue is full, only that queue drops the message. |
| Local, reliable | `subscribers_enqueued` follows enqueue into every receiving queue. `no_subscribers` or `queue_full` means the group enqueue failed. |
| UDP, best effort | `backend_accepted` confirms local socket sends. A remote receiver may miss, duplicate, or reorder messages. Match multicast group, port, and domain on both peers and select the intended interface. |
| UDP, reliable | Opening the publisher reports `qos_not_supported`. Design application acknowledgement when needed. |
| Custom backend | Check payload size, wildcard support, and reliability from its capabilities. UDP can also reject address metadata that exceeds its datagram budget. |

The per-subscription queue defaults are 256 pending messages and 4 MiB. Processing releases a message's space when the callback begins. Use `dropped_messages()` and `domain_options::on_diagnostic` to observe loss and callback failures. The default deadline for a reliable publish is five seconds from actual initiation, measured by a steady clock. A deadline or cancellation can race with transmission. Business processing needs its own acknowledgement.

[Example with local and UDP backends](../../../examples/msgbus/backends.cpp) · [UDP options](../../../riwo/msgbus/backend/udp.h) · [Queue implementation](../detail/msgbus.md#publish-enqueue-deliver)

## Communicate between processes on one host

For shared memory, include `<riwo/msgbus/backend/shm.h>` and call `participant.set_backend(riwo::msgbus::shm::make_backend()).value()` before opening each participant. Use the same domain, `queue_messages`, and `max_payload_bytes`. Windows processes use a named mapping within one session. Unix processes, including macOS, use the same effective user and temporary directory. The Unix mapping file is named `riwo-msgbus-shm-v1-<uid>-<domain>` in that directory. To change the queue configuration, close every participant in the domain before deleting the old mapping file.

The shared-memory queue defaults to 16 messages with a payload limit of 1 MiB per message. A receiver starts reading at the current write position when it begins subscribing. If the ring overwrites unread messages, the receiving domain reports `queue_full` through `on_diagnostic`.

For D-Bus, include `<riwo/msgbus/backend/dbus.h>` and select `riwo::msgbus::dbus::make_backend()`. Use the same domain and session bus on both ends, or select the system bus through `dbus::config::bus` and configure its signal policy. CMake defaults `RIWO_MSGBUS_DBUS_SUPPORT` to `AUTO`, which enables D-Bus on supported Unix platforms with the `dbus-1` development package. Set it to `ON` to require the dependency or `OFF` to disable the backend. Use `dbus::available()` to check build support. The factory returns an empty pointer when support is disabled, and opening the domain checks whether the selected bus is reachable.

Both backends support exact subscriptions and the domain-wide `*` and `#` subscriptions. A successful publish returns `backend_accepted`. Applications can send their own acknowledgement when they need to confirm remote processing. [Shared-memory configuration](../../../riwo/msgbus/backend/shm.h) · [D-Bus configuration](../../../riwo/msgbus/backend/dbus.h)

## Bridge lossy telemetry into reliable local alerts

~~~mermaid
flowchart LR
    Sensor["Sensor in telemetry"] -->|Best-effort samples| Gateway["Gateway"]
    Gateway -->|Reliable local alerts| Panel["Panel in control"]
~~~

1. Run `backends local` to see the complete flow in-process. The panel should show `raised` then `cleared`. The gateway publishes an alert only when a reading crosses the threshold.
2. Run `backends udp` to send telemetry between multicast participants while keeping the control domain local. The example picks a port at runtime and uses zero multicast hops. For deployment, agree on `udp::config.multicast_group`, `port`, and the domain name, and choose the intended `interface` on hosts with several network interfaces. Set pending-publish, reassembly, and datagram budgets for your traffic.
3. Complete registration before the first reliable alert. A `reliability::reliable` publish can report `no_subscribers` if the destination is absent and `queue_full` if one of the receiving queues lacks capacity. Keep retries within the application's time budget. Add an application acknowledgement if the sender needs to know when the alert has been processed.

[Backend example](../../../examples/msgbus/backends.cpp) · [Gateway source](../../../examples/msgbus/backends/gateway.cpp) · [UDP options](../../../riwo/msgbus/backend/udp.h)

## Completion and close boundaries

| Operation | Result boundary |
| --- | --- |
| `open(token)` on the participant or domain | Backend startup finished. |
| `publisher(topic, options)` or `publisher.open(domain, ...)` | Synchronous validation and binding. Check the expected result. |
| `subscribe(...)` with its default detached token | Returns a handle while registration can still be pending. |
| `subscribe(..., token)` with a result-bearing token, or `wait_registered` | Registration outcome delivered. Initialize callback state before registration since delivery can start as soon as registration succeeds. |
| `publish(..., token)` | Requested acknowledgement level or error. |
| `close(token)` | The object's operations and resources have settled. Subscription and domain close also await relevant running callbacks. |

Most token operations use sync by default. Drive the owning executor separately while synchronously waiting. A synchronous call that would block in the domain strand reports `operation_would_block`. Within that path, use a coroutine or callback. A subscription invokes one synchronous or coroutine callback at a time. An explicit callback executor changes where it runs. A callback that creates another asynchronous job must keep any referenced state alive until that job finishes.

Cancellation of a startup or registration wait can leave the shared work progressing. In-flight publish cancellation is forwarded to the backend. `subscription.cancel` starts removal and clears pending delivery. `detach` allows a subscription to outlive its handle until domain close. Publisher and domain `shutdown` initiate cleanup. Await `close` before stopping the bus or callback executors when the caller needs cleanup to finish. Drain application work before close if the caller needs every already queued message to be processed.

[Callback adapter](../../../riwo/msgbus/callback_handler.h) · [Executor shutdown](io-model.md) · [Local example](../../../examples/msgbus/local.cpp)

## Commit and apply replicated state

Assign one authority per topic and generation. Put fields that need one validation and application boundary in the same value. From an opened participant, use `authority_state` or `replica_state`, or bind the state endpoint directly to a compatible domain. An empty authority ID selects `default` and generation defaults to 1. Each replica needs its own stable ID. Use a durable store with a separate path per record when state must survive restart. The default store lasts for the open session.

~~~mermaid
sequenceDiagram
    participant R as Replica
    participant A as Authority
    participant D as Apply callback
    R->>A: Commit draft and base revision
    A-->>R: Committed version
    A->>D: Apply that version to the device
    D-->>A: Report actual value or failure
    A-->>R: Deliver updated snapshot
~~~

| Replica operation | Caller can rely on |
| --- | --- |
| `open`, `refresh`, `snapshot` | Open sets up the endpoints. Refresh requests authority state. Snapshot reads the current cached view, including verification status. |
| `set`, `get`, `rollback` | A draft is immediately visible. Rollback discards the draft, revealing any in-flight value or the confirmed value. |
| `commit`, `resolve_commit`, `rebase` | Commit freezes the draft's value and base revision. Resolve checks the existing operation. Rebase uses an explicitly chosen current revision. |
| `on_changed`, `wait_changed`, `on_snapshot` | Observe the visible value or the full state view. Snapshot observation includes an initial view. Each callback kind has its own ordered delivery and can be replaced or unbound. |
| `wait_applied(version)` | Waits for the replica to observe the device application of that revision. Give the wait a budget suitable for the device. |

Run the local example with `topic_state local`. Panel A and Panel B edit from the same confirmed revision. A commits 45%. B receives the new confirmed view while retaining its 60% draft. B's first commit conflicts. Rebase keeps its draft against the chosen current revision, and the second commit publishes 60%. A late panel reads that same value. [Runnable workflow and UDP roles](../../../examples/README.md#msgbus) · [Local driver](../../../examples/msgbus/topic_state/operator.cpp)

Distinguish `committed` from applied. `committed` confirms the authoritative record, and the authority reports device results separately through its apply callback or `report`. If the result is `conflict`, preserve the draft and compare it to the returned snapshot before rebasing. If the result is `unknown`, use `resolve_commit` before a new write. To revert an already-confirmed configuration, read the current version and commit the desired restoration as a new value.

Use the authority's version-checked `execute` for a device command that depends on a particular applied revision. The decision checks generation, committed revision, and applied state. Treat an unverified view as cached. For migration or restoring an old backup, isolate the old authority and use a higher generation. Across a trust boundary, the application supplies identity and message integrity.

[Authority](../../../riwo/msgbus/topic_state/authority.h) · [Replica](../../../riwo/msgbus/topic_state/replica.h) · [State protocol and persistence](../detail/msgbus-topic-state.md)

### Run the state workflow across processes

On a host with multicast, start `topic_state device` in one terminal and `topic_state panel desk-a` in another. Wait for an initial confirmed snapshot, then enter `set 45` and `commit`. The device reports the applied speed and the panel shows the revision and actual value. With two panels, create both drafts before either commits. The second commit can conflict, leaving its draft available. Review the new confirmed value, then enter `rebase` and `commit`. Use `resolve` while an uncertain commit is pending. Close the panels with `quit` and stop the device afterward.

For durable records, use `make_file_store(path)` and assign its checked result to `authority_options.store` or `replica_options.store`. Give each record its own path, and keep the same binding and replica ID on a normal restart so pending operations can be resolved. `topic_state local` reproduces conflict and rebase in-process.

[Interactive panel](../../../examples/msgbus/topic_state/panel.cpp) · [Device](../../../examples/msgbus/topic_state/device.cpp) · [File store](../../../riwo/msgbus/topic_state/store.h)

## Migrate existing integrations

- Move old domain-owned endpoint factories to `participant` or explicit endpoint `open`. Replace a former registration `reply` with `wait_registered`.
- Use a default backend factory or domain-level backend object for former fallback implementations. Split deployments with different backends per topic into separate domains.
- Keep application codecs for typed payloads and publish their bytes. Custom backends replace separate writer/reader and subscription sinks with the domain's common delivery entry. UDP preserves RBU/1 layout for old byte and text publishers. Coordinate upgrades with consumers that formerly matched wire schemas.

[Backend contract](../detail/msgbus.md#backend-contract) · [Functional coverage](../../../test/functional/msgbus/)
