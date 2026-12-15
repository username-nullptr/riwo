## Declarations <a name="declarations"></a>

These public aggregate members are indexed individually so configuration, state and message fields can be found by their C++ names. The declaration shown for each member follows the project’s C++ formatting. Unless a field has a stronger rule below, set it before passing the containing value to `open()` or `make_backend()`.

### `riwo::msgbus::dbus::config` <a name="riwo-msgbus-dbus-config"></a>

D-Bus settings apply only when the optional D-Bus backend is built. `available()` reports build support; startup can still fail when the selected bus is unreachable.

#### `riwo::msgbus::dbus::config::bus` <a name="msgbus-field-dbus-config-bus"></a>

<!-- signature:riwo.msgbus.field.dbus-config-bus -->

Selects the session or system bus. The default targets the user session.

#### `riwo::msgbus::dbus::config::max_payload_bytes` <a name="msgbus-field-dbus-config-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.dbus-config-max-payload-bytes -->

Caps the payload accepted by the D-Bus transport. The implementation rejects zero and values above 4 MiB.

#### `riwo::msgbus::dbus::config::poll_interval` <a name="msgbus-field-dbus-config-poll-interval"></a>

<!-- signature:riwo.msgbus.field.dbus-config-poll-interval -->

Sets the wait between bus polling attempts. It must be positive and no greater than one second.

### `riwo::msgbus::capabilities` <a name="riwo-msgbus-capabilities"></a>

These values are returned after backend startup and describe what that backend can honor. They do not upgrade a best-effort backend into a reliable transport.

#### `riwo::msgbus::capabilities::reliable_delivery` <a name="msgbus-field-capabilities-reliable-delivery"></a>

<!-- signature:riwo.msgbus.field.capabilities-reliable-delivery -->

States whether the backend supports reliable delivery. Read it after backend startup before requesting reliable publication.

#### `riwo::msgbus::capabilities::max_payload_bytes` <a name="msgbus-field-capabilities-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.capabilities-max-payload-bytes -->

Provides the backend payload ceiling when present. An empty optional means the backend does not report a fixed ceiling here.

#### `riwo::msgbus::capabilities::wildcard_subscriptions` <a name="msgbus-field-capabilities-wildcard-subscriptions"></a>

<!-- signature:riwo.msgbus.field.capabilities-wildcard-subscriptions -->

Indicates whether the backend accepts the special domain-wide wildcard subscriptions `*` and `#`.

### `riwo::msgbus::backend_context` <a name="riwo-msgbus-backend-context"></a>

The domain transfers this context to the backend during startup. Treat callbacks and executor as active until `async_close()` has completed.

#### `riwo::msgbus::backend_context::exec` <a name="msgbus-field-backend-context-exec"></a>

<!-- signature:riwo.msgbus.field.backend-context-exec -->

The serial executor used for backend initiation, completions, delivery, and diagnostics. Keep its execution context running while work is pending.

#### `riwo::msgbus::backend_context::domain` <a name="msgbus-field-backend-context-domain"></a>

<!-- signature:riwo.msgbus.field.backend-context-domain -->

The domain name this backend instance serves. A backend instance belongs to one domain.

#### `riwo::msgbus::backend_context::deliver` <a name="msgbus-field-backend-context-deliver"></a>

<!-- signature:riwo.msgbus.field.backend-context-deliver -->

The backend calls this handler for an incoming message. The callback receives the message by value and reports delivery failure with `sys_expected<void>`.

#### `riwo::msgbus::backend_context::report` <a name="msgbus-field-backend-context-report"></a>

<!-- signature:riwo.msgbus.field.backend-context-report -->

Reports a backend diagnostic with its error and optional address and message identifier. Invoke it on the supplied serial executor.

### `riwo::msgbus::shm::config` <a name="riwo-msgbus-shm-config"></a>

Shared memory is scoped to compatible processes on one host. Configuration validation checks the slot count and payload fit inside the 64 MiB mapping. Delivery is best effort, so a slow reader can miss overwritten ring-buffer entries.

#### `riwo::msgbus::shm::config::max_payload_bytes` <a name="msgbus-field-shm-config-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.shm-config-max-payload-bytes -->

Sets the maximum payload stored in each shared-memory queue slot. It must be nonzero and at most 64 MiB.

#### `riwo::msgbus::shm::config::queue_messages` <a name="msgbus-field-shm-config-queue-messages"></a>

<!-- signature:riwo.msgbus.field.shm-config-queue-messages -->

Sets the number of ring-buffer slots. It must be a power of two and fit with the payload and metadata inside the 64 MiB mapping.

#### `riwo::msgbus::shm::config::poll_interval` <a name="msgbus-field-shm-config-poll-interval"></a>

<!-- signature:riwo.msgbus.field.shm-config-poll-interval -->

Sets how often the receiver polls the shared mapping. The value must be positive and no greater than one second.

### `riwo::msgbus::udp::config` <a name="riwo-msgbus-udp-config"></a>

UDP multicast is best effort and fragments large messages into bounded datagrams. Startup rejects invalid multicast settings or zero resource/rate limits. Expired or resource-limited partial reassemblies are discarded.

#### `riwo::msgbus::udp::config::port` <a name="msgbus-field-udp-config-port"></a>

<!-- signature:riwo.msgbus.field.udp-config-port -->

Selects the UDP port shared by publishers and subscribers. Zero is invalid.

#### `riwo::msgbus::udp::config::interface` <a name="msgbus-field-udp-config-interface"></a>

<!-- signature:riwo.msgbus.field.udp-config-interface -->

Optionally selects the local IPv4 interface used for multicast. An empty value leaves interface selection to the operating system.

#### `riwo::msgbus::udp::config::multicast_loopback` <a name="msgbus-field-udp-config-multicast-loopback"></a>

<!-- signature:riwo.msgbus.field.udp-config-multicast-loopback -->

Controls whether locally sent multicast datagrams are looped back to local receivers.

#### `riwo::msgbus::udp::config::multicast_hops` <a name="msgbus-field-udp-config-multicast-hops"></a>

<!-- signature:riwo.msgbus.field.udp-config-multicast-hops -->

Sets the IPv4 multicast time-to-live. Values above 255 are rejected. The default confines traffic to the local network.

#### `riwo::msgbus::udp::config::datagram_bytes` <a name="msgbus-field-udp-config-datagram-bytes"></a>

<!-- signature:riwo.msgbus.field.udp-config-datagram-bytes -->

Sets the maximum UDP datagram size used by the wire protocol. It must exceed the protocol header plus two bytes and stay within the transport limit.

#### `riwo::msgbus::udp::config::max_payload_bytes` <a name="msgbus-field-udp-config-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-payload-bytes -->

Caps one message payload before fragmentation. The value must fit the protocol’s 32-bit payload length.

#### `riwo::msgbus::udp::config::max_pending_publishes` <a name="msgbus-field-udp-config-max-pending-publishes"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-pending-publishes -->

Bounds concurrent publication state kept while waiting for acknowledgements. It must be nonzero.

#### `riwo::msgbus::udp::config::max_reassemblies` <a name="msgbus-field-udp-config-max-reassemblies"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-reassemblies -->

Bounds the number of incomplete fragmented messages held at once. It must be nonzero.

#### `riwo::msgbus::udp::config::max_reassembly_bytes` <a name="msgbus-field-udp-config-max-reassembly-bytes"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-reassembly-bytes -->

Bounds memory retained for incomplete fragmented messages. It must be nonzero.

#### `riwo::msgbus::udp::config::receive_datagrams_per_second` <a name="msgbus-field-udp-config-receive-datagrams-per-second"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-datagrams-per-second -->

Sets the sustained receive-rate limit in datagrams per second. It must be nonzero.

#### `riwo::msgbus::udp::config::receive_datagram_burst` <a name="msgbus-field-udp-config-receive-datagram-burst"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-datagram-burst -->

Sets the temporary datagram burst allowance above the sustained rate. It must be nonzero.

#### `riwo::msgbus::udp::config::receive_bytes_per_second` <a name="msgbus-field-udp-config-receive-bytes-per-second"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-bytes-per-second -->

Sets the sustained receive-rate limit in bytes per second. It must be nonzero.

#### `riwo::msgbus::udp::config::receive_byte_burst` <a name="msgbus-field-udp-config-receive-byte-burst"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-byte-burst -->

Sets the temporary byte burst allowance. It must be at least as large as `datagram_bytes`.

#### `riwo::msgbus::udp::config::multicast_group` <a name="msgbus-field-udp-config-multicast-group"></a>

<!-- signature:riwo.msgbus.field.udp-config-multicast-group -->

Selects the IPv4 multicast group. The address must be in the multicast range. The default is `239.255.71.83`.

#### `riwo::msgbus::udp::config::reassembly_timeout` <a name="msgbus-field-udp-config-reassembly-timeout"></a>

<!-- signature:riwo.msgbus.field.udp-config-reassembly-timeout -->

Sets how long incomplete messages may remain in the reassembly table. Expired partial messages are discarded. The value must be positive.

### `riwo::msgbus::address` <a name="riwo-msgbus-address"></a>

An address is an owned value. Use both strings to distinguish a topic across domains; comparison covers the complete domain/topic pair.

#### `riwo::msgbus::address::domain` <a name="msgbus-field-address-domain"></a>

<!-- signature:riwo.msgbus.field.address-domain -->

Names the message-bus domain that owns the topic. It is stored as an owned string.

#### `riwo::msgbus::address::topic` <a name="msgbus-field-address-topic"></a>

<!-- signature:riwo.msgbus.field.address-topic -->

Names the topic within the domain. It is stored as an owned string and compared as part of the full address.

### `riwo::msgbus::publish_receipt` <a name="riwo-msgbus-publish-receipt"></a>

The receipt distinguishes transport acceptance from enqueueing at matching local subscriptions. It does not claim that application callbacks have finished processing the message.

#### `riwo::msgbus::publish_receipt::id` <a name="msgbus-field-publish-receipt-id"></a>

<!-- signature:riwo.msgbus.field.publish-receipt-id -->

Identifies the published message. Use it to correlate the receipt with diagnostics or downstream handling.

#### `riwo::msgbus::publish_receipt::confirmed` <a name="msgbus-field-publish-receipt-confirmed"></a>

<!-- signature:riwo.msgbus.field.publish-receipt-confirmed -->

States the level confirmed by the backend. `backend_accepted` means the transport accepted the publish, while `subscribers_enqueued` means matching subscriber queues accepted it.

### `riwo::msgbus::message` <a name="riwo-msgbus-message"></a>

The source and identifier are owned metadata. Payload bytes may be viewed through `bytes()` or `text()` while an owner of the backing payload storage remains alive.

#### `riwo::msgbus::message::source` <a name="msgbus-field-message-source"></a>

<!-- signature:riwo.msgbus.field.message-source -->

Carries the originating domain and topic. The message owns this address.

#### `riwo::msgbus::message::id` <a name="msgbus-field-message-id"></a>

<!-- signature:riwo.msgbus.field.message-id -->

Carries the stable identifier assigned to this message and copied into its receipt.

### `riwo::msgbus::diagnostic_event` <a name="riwo-msgbus-diagnostic-event"></a>

A diagnostic may omit the address or message ID when the failure is not tied to one specific publish or subscription.

#### `riwo::msgbus::diagnostic_event::address` <a name="msgbus-field-diagnostic-event-address"></a>

<!-- signature:riwo.msgbus.field.diagnostic-event-address -->

Provides the affected address when the diagnostic is associated with a specific domain and topic.

#### `riwo::msgbus::diagnostic_event::id` <a name="msgbus-field-diagnostic-event-id"></a>

<!-- signature:riwo.msgbus.field.diagnostic-event-id -->

Provides the affected message identifier when one is available.

#### `riwo::msgbus::diagnostic_event::error` <a name="msgbus-field-diagnostic-event-error"></a>

<!-- signature:riwo.msgbus.field.diagnostic-event-error -->

Contains the system error that describes the diagnostic condition.

### `riwo::msgbus::domain_options` <a name="riwo-msgbus-domain-options"></a>

The callback is moved into domain state and receives diagnostic events produced by asynchronous operations.

#### `riwo::msgbus::domain_options::on_diagnostic` <a name="msgbus-field-domain-options-on-diagnostic"></a>

<!-- signature:riwo.msgbus.field.domain-options-on-diagnostic -->

Receives asynchronous backend, queue, and callback diagnostics. The callback runs as part of domain work and should not block its executor.

### `riwo::msgbus::publisher_options` <a name="riwo-msgbus-publisher-options"></a>

Choose the reliability mode when opening the publisher. Backends can reject unsupported modes when publishing.

#### `riwo::msgbus::publisher_options::delivery` <a name="msgbus-field-publisher-options-delivery"></a>

<!-- signature:riwo.msgbus.field.publisher-options-delivery -->

Sets the reliability requested for publications from this publisher. The default is best effort; a backend may reject an unsupported mode.

### `riwo::msgbus::publish_options` <a name="riwo-msgbus-publish-options"></a>

A deadline is absolute and uses `steady_clock`, so wall-clock adjustments do not extend or shorten the operation.

#### `riwo::msgbus::publish_options::deadline` <a name="msgbus-field-publish-options-deadline"></a>

<!-- signature:riwo.msgbus.field.publish-options-deadline -->

Sets an optional absolute deadline on the steady clock. An empty value means no deadline. Expired work completes with a timeout error.

### `riwo::msgbus::subscribe_options` <a name="riwo-msgbus-subscribe-options"></a>

The callback queue is bounded by both message count and payload bytes. Reaching either bound drops the incoming message and reports a diagnostic.

#### `riwo::msgbus::subscribe_options::executor` <a name="msgbus-field-subscribe-options-executor"></a>

<!-- signature:riwo.msgbus.field.subscribe-options-executor -->

Optionally selects the executor on which the subscription callback runs. When empty, the domain executor is used.

#### `riwo::msgbus::subscribe_options::queue_messages` <a name="msgbus-field-subscribe-options-queue-messages"></a>

<!-- signature:riwo.msgbus.field.subscribe-options-queue-messages -->

Limits the number of queued messages for this subscription. A full queue reports `queue_full` through diagnostics and drops the incoming message.

#### `riwo::msgbus::subscribe_options::queue_bytes` <a name="msgbus-field-subscribe-options-queue-bytes"></a>

<!-- signature:riwo.msgbus.field.subscribe-options-queue-bytes -->

Limits total queued payload bytes. The queue checks both message count and byte count before enqueueing.

### `riwo::msgbus::topic_state::apply_report` <a name="riwo-msgbus-topic-state-apply-report"></a>

The driver reports observed device outcome separately from the desired state. Reports for older revisions can still update the observed actual value.

#### `riwo::msgbus::topic_state::apply_report::status` <a name="msgbus-field-topic-state-apply-report-status"></a>

<!-- signature:riwo.msgbus.field.topic-state-apply-report-status -->

Reports whether applying the requested device state is pending, applied, failed, or unknown. An applied report requires an observed actual value.

#### `riwo::msgbus::topic_state::apply_report::actual` <a name="msgbus-field-topic-state-apply-report-actual"></a>

<!-- signature:riwo.msgbus.field.topic-state-apply-report-actual -->

Contains the device value actually observed by the driver. Leave it empty when no observation is available.

#### `riwo::msgbus::topic_state::apply_report::reason` <a name="msgbus-field-topic-state-apply-report-reason"></a>

<!-- signature:riwo.msgbus.field.topic-state-apply-report-reason -->

Carries a diagnostic explanation for a failed or otherwise notable apply result.

### `riwo::msgbus::topic_state::authority_options` <a name="riwo-msgbus-topic-state-authority-options"></a>

The authority owns the canonical desired state and serializes device application. The store and callbacks must outlive any work started by `open()` and remain valid through `close()`.

#### `riwo::msgbus::topic_state::authority_options::store` <a name="msgbus-field-topic-state-authority-options-store"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-store -->

Shares the persistent store used by the authority. When empty, `open()` creates a fresh in-memory store.

#### `riwo::msgbus::topic_state::authority_options::initial_value` <a name="msgbus-field-topic-state-authority-options-initial-value"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-initial-value -->

Provides the initial desired configuration when creating a new authority record.

#### `riwo::msgbus::topic_state::authority_options::transport` <a name="msgbus-field-topic-state-authority-options-transport"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-transport -->

Configures the topic-state message prefix, payload bound, subscription queue, and diagnostics callback.

#### `riwo::msgbus::topic_state::authority_options::max_replicas` <a name="msgbus-field-topic-state-authority-options-max-replicas"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-max-replicas -->

Bounds the number of replica identities tracked by the authority. The default is 64.

#### `riwo::msgbus::topic_state::authority_options::restore_from` <a name="msgbus-field-topic-state-authority-options-restore-from"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-restore-from -->

Names the prior binding used for controlled migration or recovery. The prior authority must already be fenced and the new generation must be higher.

#### `riwo::msgbus::topic_state::authority_options::can_write` <a name="msgbus-field-topic-state-authority-options-can-write"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-can-write -->

Optionally authorizes an incoming writer identity. Returning false rejects that writer’s state edit.

#### `riwo::msgbus::topic_state::authority_options::validate` <a name="msgbus-field-topic-state-authority-options-validate"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-validate -->

Optionally validates serialized value bytes before accepting them. Return an error code to reject the value.

#### `riwo::msgbus::topic_state::authority_options::apply` <a name="msgbus-field-topic-state-authority-options-apply"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-apply -->

Runs the device adapter for each accepted configuration. It may return an awaitable, is serialized on the authority device sequence, and delays queued operations and close until completion.

### `riwo::msgbus::topic_state::view` <a name="riwo-msgbus-topic-state-view"></a>

This is a snapshot of replica state. Read it as one coherent value and use `sync`, `has_draft`, and `needs_review` before attempting a commit.

#### `riwo::msgbus::topic_state::view::confirmed` <a name="msgbus-field-topic-state-view-confirmed"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-confirmed -->

Contains the latest authoritative snapshot received by the replica, if any.

#### `riwo::msgbus::topic_state::view::value` <a name="msgbus-field-topic-state-view-value"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-value -->

Contains the replica’s current editable value, including an uncommitted local draft when present.

#### `riwo::msgbus::topic_state::view::draft_base` <a name="msgbus-field-topic-state-view-draft-base"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-draft-base -->

Records the authoritative version on which the current local draft was based.

#### `riwo::msgbus::topic_state::view::pending_operation` <a name="msgbus-field-topic-state-view-pending-operation"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-pending-operation -->

Identifies the local commit operation awaiting an authoritative result.

#### `riwo::msgbus::topic_state::view::last_verified` <a name="msgbus-field-topic-state-view-last-verified"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-last-verified -->

Records the steady-clock time of the last successful authority verification.

#### `riwo::msgbus::topic_state::view::sync` <a name="msgbus-field-topic-state-view-sync"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-sync -->

Reports whether synchronization is still initializing, currently verified, or no longer verified.

#### `riwo::msgbus::topic_state::view::has_draft` <a name="msgbus-field-topic-state-view-has-draft"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-has-draft -->

Indicates that the editable value differs from the confirmed authority state.

#### `riwo::msgbus::topic_state::view::needs_review` <a name="msgbus-field-topic-state-view-needs-review"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-needs-review -->

Indicates that a draft must be reviewed after a conflict or authority update before it is committed again.

### `riwo::msgbus::topic_state::replica_options` <a name="riwo-msgbus-topic-state-replica-options"></a>

Replica timers govern state polling, freshness verification, request timeout, and retry backoff. Invalid or inconsistent intervals cause `open()` to fail.

#### `riwo::msgbus::topic_state::replica_options::store` <a name="msgbus-field-topic-state-replica-options-store"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-store -->

Shares the persistent store used by this replica. When empty, `open()` creates a fresh in-memory store.

#### `riwo::msgbus::topic_state::replica_options::replica_id` <a name="msgbus-field-topic-state-replica-options-replica-id"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-replica-id -->

Supplies the stable identity used by the authority to apply authorization and track replica limits.

#### `riwo::msgbus::topic_state::replica_options::transport` <a name="msgbus-field-topic-state-replica-options-transport"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-transport -->

Configures the message prefix, payload bound, subscription queue, and transport diagnostics.

#### `riwo::msgbus::topic_state::replica_options::poll_interval` <a name="msgbus-field-topic-state-replica-options-poll-interval"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-poll-interval -->

Sets how often the replica polls for current authority state. It must be positive.

#### `riwo::msgbus::topic_state::replica_options::verification_window` <a name="msgbus-field-topic-state-replica-options-verification-window"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-verification-window -->

Keeps a successful synchronization verified for this interval. It must be at least the polling interval.

#### `riwo::msgbus::topic_state::replica_options::request_timeout` <a name="msgbus-field-topic-state-replica-options-request-timeout"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-request-timeout -->

Sets the deadline for one state request round. It must be positive.

#### `riwo::msgbus::topic_state::replica_options::retry_initial` <a name="msgbus-field-topic-state-replica-options-retry-initial"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-retry-initial -->

Sets the initial delay before retrying an unsuccessful request. It must be positive.

#### `riwo::msgbus::topic_state::replica_options::retry_max` <a name="msgbus-field-topic-state-replica-options-retry-max"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-retry-max -->

Caps the exponential retry delay. It must be at least `retry_initial`.

### `riwo::msgbus::topic_state::binding` <a name="riwo-msgbus-topic-state-binding"></a>

A binding is the durable identity of topic state. Increasing `generation` fences an earlier authority instance during controlled takeover.

#### `riwo::msgbus::topic_state::binding::topic` <a name="msgbus-field-topic-state-binding-topic"></a>

<!-- signature:riwo.msgbus.field.topic-state-binding-topic -->

Names the topic whose state is authoritative.

#### `riwo::msgbus::topic_state::binding::authority_id` <a name="msgbus-field-topic-state-binding-authority-id"></a>

<!-- signature:riwo.msgbus.field.topic-state-binding-authority-id -->

Selects an authority identity. An empty value selects the default authority for the topic.

#### `riwo::msgbus::topic_state::binding::generation` <a name="msgbus-field-topic-state-binding-generation"></a>

<!-- signature:riwo.msgbus.field.topic-state-binding-generation -->

Fences older authority incarnations. A replacement authority must use a larger generation.

### `riwo::msgbus::topic_state::version` <a name="riwo-msgbus-topic-state-version"></a>

A version compares first by authority generation and then by configuration revision. State-only reports can advance `state_seq` without changing this version.

#### `riwo::msgbus::topic_state::version::generation` <a name="msgbus-field-topic-state-version-generation"></a>

<!-- signature:riwo.msgbus.field.topic-state-version-generation -->

Identifies the authority generation that produced the version.

#### `riwo::msgbus::topic_state::version::revision` <a name="msgbus-field-topic-state-version-revision"></a>

<!-- signature:riwo.msgbus.field.topic-state-version-revision -->

Identifies the configuration revision within that generation.

### `riwo::msgbus::topic_state::snapshot` <a name="riwo-msgbus-topic-state-snapshot"></a>

A snapshot is the authority’s published record. `config_revision` tracks desired edits, `state_seq` tracks every state publication, and `applied_revision` links a device observation to the desired configuration it applied.

#### `riwo::msgbus::topic_state::snapshot::domain` <a name="msgbus-field-topic-state-snapshot-domain"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-domain -->

Names the message-bus domain carrying the authoritative state.

#### `riwo::msgbus::topic_state::snapshot::binding` <a name="msgbus-field-topic-state-snapshot-binding"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-binding -->

Identifies the topic, authority, and generation for this snapshot.

#### `riwo::msgbus::topic_state::snapshot::config_revision` <a name="msgbus-field-topic-state-snapshot-config-revision"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-config-revision -->

Orders desired-configuration changes within the binding generation.

#### `riwo::msgbus::topic_state::snapshot::state_seq` <a name="msgbus-field-topic-state-snapshot-state-seq"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-state-seq -->

Orders all published state changes, including device reports that do not change the configuration revision.

#### `riwo::msgbus::topic_state::snapshot::desired` <a name="msgbus-field-topic-state-snapshot-desired"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-desired -->

Contains the configuration requested by the authority owner.

#### `riwo::msgbus::topic_state::snapshot::actual` <a name="msgbus-field-topic-state-snapshot-actual"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-actual -->

Contains the optional configuration observed on the device.

#### `riwo::msgbus::topic_state::snapshot::applied_revision` <a name="msgbus-field-topic-state-snapshot-applied-revision"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-applied-revision -->

Identifies which desired revision the device has reported as applied.

#### `riwo::msgbus::topic_state::snapshot::apply_status` <a name="msgbus-field-topic-state-snapshot-apply-status"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-apply-status -->

Reports the device-application state for the current desired revision.

#### `riwo::msgbus::topic_state::snapshot::reason` <a name="msgbus-field-topic-state-snapshot-reason"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-reason -->

Carries a diagnostic reason associated with the current device-application state.

### `riwo::msgbus::topic_state::commit_result` <a name="riwo-msgbus-topic-state-commit-result"></a>

Inspect `status` first. A conflict or generation mismatch can include the current authority snapshot so the replica can refresh or rebase.

#### `riwo::msgbus::topic_state::commit_result::status` <a name="msgbus-field-topic-state-commit-result-status"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-status -->

Classifies the commit result, including conflicts, validation rejection, stale generations, and unavailable authority.

#### `riwo::msgbus::topic_state::commit_result::operation` <a name="msgbus-field-topic-state-commit-result-operation"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-operation -->

Echoes the operation identifier so clients can match the response to a pending commit.

#### `riwo::msgbus::topic_state::commit_result::version` <a name="msgbus-field-topic-state-commit-result-version"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-version -->

Reports the authority version associated with this result.

#### `riwo::msgbus::topic_state::commit_result::reason` <a name="msgbus-field-topic-state-commit-result-reason"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-reason -->

Explains why the operation was rejected or could not be completed, when the authority provides a reason.

#### `riwo::msgbus::topic_state::commit_result::snapshot` <a name="msgbus-field-topic-state-commit-result-snapshot"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-snapshot -->

Optionally returns the authoritative snapshot needed to inspect or rebase after a conflict.

### `riwo::msgbus::topic_state::transport_options` <a name="riwo-msgbus-topic-state-transport-options"></a>

These settings are copied into the topic-state session and apply to its message transport and subscription.

#### `riwo::msgbus::topic_state::transport_options::prefix` <a name="msgbus-field-topic-state-transport-options-prefix"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-prefix -->

Prefixes the topic-state protocol topics. Use different prefixes when multiple state protocols share a domain.

#### `riwo::msgbus::topic_state::transport_options::max_value_bytes` <a name="msgbus-field-topic-state-transport-options-max-value-bytes"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-max-value-bytes -->

Caps one serialized state value. Values above this limit are rejected before transport.

#### `riwo::msgbus::topic_state::transport_options::subscription` <a name="msgbus-field-topic-state-transport-options-subscription"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-subscription -->

Sets the executor and bounded queue used to receive protocol messages.

#### `riwo::msgbus::topic_state::transport_options::on_diagnostic` <a name="msgbus-field-topic-state-transport-options-on-diagnostic"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-on-diagnostic -->

Receives transport and protocol errors associated with topic-state communication.

## Behavior and use <a name="behavior"></a>

Use the value-type pages for the operations that consume these members. Backend configuration is validated when the backend starts. Domain and subscription options take effect when their handles open. Topic-state authority and replica options are copied into a session, then timers, callbacks, stores and transport work follow the owning object’s executor and close sequence. Keep supplied callbacks and any referenced device state alive until the owning close operation completes.

## Errors and limits <a name="errors"></a>

Invalid UDP, shared-memory or D-Bus settings are reported during backend startup as `invalid_configuration`. UDP supports best-effort delivery and may discard incomplete reassemblies after their timeout or when resource limits are reached. Shared-memory readers may miss entries overwritten by the bounded ring. Subscription queue overflow reports `queue_full` and drops the incoming message. Topic-state `open()` validates its store, binding and timing limits, while commit failures are described by `commit_result::status` and its optional reason or snapshot.

## Related documentation <a name="related"></a>

- [Backends](backends-api.md)
- [Message values and publish receipts](messaging-api.md)
- [Options, callbacks, and errors](options-callback-errors-api.md)
- [Topic state types and stores](topic-state-types-store-api.md)
- [Topic state authority](topic-state-authority-api.md)
- [Topic state replica](topic-state-replica-api.md)
