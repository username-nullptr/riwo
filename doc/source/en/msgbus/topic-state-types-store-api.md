Use these types to name a topic-state session, interpret snapshots and commit receipts, and store the session record.

## Declarations <a name="declarations"></a>

#### `store` <a name="topic-state.store"></a>

<!-- signature:riwo.msgbus.topic-state.store -->

Abstract storage for one opaque topic-state record. Supply a dedicated store to an authority or replica when the session must preserve its state.

Calls to `load()` and `replace()` on one store run serially and may use different worker threads. Different stores can run concurrently. If custom stores share a resource, synchronize access to it across instances. Wait for the session to finish closing before another session acquires the store.

### Members of `store` <a name="topic-state-types-store-riwo.msgbus.topic-state.store"></a>

#### `store::lease` <a name="topic-state.store.lease"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease -->

Forward declaration of the exclusive-use guard. A session acquires the guard before reading or replacing the record.

#### `store::record_type` <a name="topic-state.store.record-type"></a>

<!-- signature:riwo.msgbus.topic-state.store.record-type -->

Owns the record bytes as a `std::vector<std::byte>`. Keep the bytes opaque when implementing a custom store.

#### `store()` <a name="topic-state.store.store"></a>

<!-- signature:riwo.msgbus.topic-state.store.store -->

Constructs the base part of a custom store with its exclusive-use slot available.

#### `~store()` <a name="topic-state.store.-store"></a>

<!-- signature:riwo.msgbus.topic-state.store.-store -->

Virtual destructor of the store base class. The derived destructor releases backend resources such as a file lock.

#### `load()` <a name="topic-state.store.load"></a>

<!-- signature:riwo.msgbus.topic-state.store.load -->

Returns a copy of the stored record if present. A successful empty optional means the store has no record. Use the error channel for failed reads.

#### `replace(record)` <a name="topic-state.store.replace"></a>

<!-- signature:riwo.msgbus.topic-state.store.replace -->

Takes the supplied bytes for the duration of the call and replaces the whole record atomically. A durable backend must make a successful replacement survive restart.

#### `store_ptr` <a name="topic-state.store-ptr"></a>

<!-- signature:riwo.msgbus.topic-state.store-ptr -->

Shared ownership handle for a store. Passing the handle around does not acquire exclusive use. The session obtains that separately through its lease.

#### `make_memory_store()` <a name="topic-state.make-memory-store"></a>

<!-- signature:riwo.msgbus.topic-state.make-memory-store -->

Creates an empty, in-memory record store. Use it for simulations or state that can be lost when the store is destroyed or the process restarts.

A session can open a fresh memory store and transfer ownership of encoded records to it on the domain strand, even when all storage workers are busy. Reopening a populated store still uses a worker to copy its record. Direct calls to `replace()` copy the supplied bytes, and `load()` returns an independent copy.

#### `make_file_store(path, max_record_bytes)` <a name="topic-state.make-file-store"></a>

<!-- signature:riwo.msgbus.topic-state.make-file-store -->

Opens a durable store using a dedicated file path. The default record limit is 64 MiB. The returned store holds the file lock until destruction, so use a different path for each simultaneous record.

#### `store::lease` <a name="topic-state.store.lease.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.overload-2 -->

Move-only guard that holds a shared pointer and an exclusive-use claim. Dropping the store's other shared pointers leaves the guarded object alive.

### Members of `store::lease` <a name="topic-state-types-store-riwo.msgbus.topic-state.store.lease"></a>

#### `lease(lease&&)` <a name="topic-state.store.lease.lease"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.lease -->

Transfers the store and its exclusive-use claim to the new lease. The moved-from lease no longer owns the claim.

#### `~lease()` <a name="topic-state.store.lease.-lease"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.-lease -->

Releases the exclusive-use claim if the lease still owns it, then drops its shared pointer.

#### `acquire(record_store)` <a name="topic-state.store.lease.acquire"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.acquire -->

Acquires one store instance exclusively. A null store produces `invalid_configuration`. A store already leased produces `device_or_resource_busy`.

#### `get()` <a name="topic-state.store.lease.get"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.get -->

Returns a const reference to the shared pointer held by the lease. The reference follows the lease's lifetime.

#### `value_t` <a name="topic-state.value-t"></a>

<!-- signature:riwo.msgbus.topic-state.value-t -->

Aliases `payload`, the Msgbus byte value used for configuration and observed device state.

#### `clock_t` <a name="topic-state.clock-t"></a>

<!-- signature:riwo.msgbus.topic-state.clock-t -->

Aliases `std::chrono::steady_clock`, used for polling, retries and verification age.

#### `binding` <a name="topic-state.binding"></a>

<!-- signature:riwo.msgbus.topic-state.binding -->

Selects a topic, authority ID and generation. When opening a session, an empty authority ID selects `default` and the initial generation defaults to 1.

### Members of `binding` <a name="topic-state-types-store-riwo.msgbus.topic-state.binding"></a>

#### `binding::operator==` <a name="topic-state.binding.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.binding.move-assignment -->

Compares the stored topic, authority ID and generation field by field. Empty and `default` IDs compare differently before the open path normalizes them.

#### `version` <a name="topic-state.version"></a>

<!-- signature:riwo.msgbus.topic-state.version -->

Pairs the authority generation with a configuration revision. Carry both fields when submitting a draft or waiting for a device to apply it.

### Members of `version` <a name="topic-state-types-store-riwo.msgbus.topic-state.version"></a>

#### `version::operator==` <a name="topic-state.version.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.version.move-assignment -->

Returns true when both generation and revision match.

#### `apply_status` <a name="topic-state.apply-status"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status -->

Describes whether the device has applied the desired configuration for the current revision. It is stored independently from the outcome of committing that revision.

### Members of `apply_status` <a name="topic-state-types-store-riwo.msgbus.topic-state.apply-status"></a>

#### `apply_status::unknown` <a name="topic-state.apply-status.unknown"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.unknown -->

No device application outcome is known. An authority uses this state on startup before confirming device state again.

#### `apply_status::pending` <a name="topic-state.apply-status.pending"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.pending -->

The desired revision is awaiting a device result. A successful commit starts in this state.

#### `apply_status::applied` <a name="topic-state.apply-status.applied"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.applied -->

The device has applied the reported revision. An applied report must supply the observed actual value.

#### `apply_status::failed` <a name="topic-state.apply-status.failed"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.failed -->

The device failed to apply the revision. Read the snapshot's reason for any diagnostic text supplied with the report.

#### `snapshot` <a name="topic-state.snapshot"></a>

<!-- signature:riwo.msgbus.topic-state.snapshot -->

Holds the authority's published state, including the desired configuration, optional observed value and reported application status. `state_seq` orders publications independently of the configuration revision.

### Members of `snapshot` <a name="topic-state-types-store-riwo.msgbus.topic-state.snapshot"></a>

#### `snapshot::version()` <a name="topic-state.snapshot.version"></a>

<!-- signature:riwo.msgbus.topic-state.snapshot.version -->

Pairs `binding.generation` with `config_revision`. Use this version as the base for editing the configuration represented by the snapshot.

#### `snapshot::operator==` <a name="topic-state.snapshot.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.snapshot.move-assignment -->

Compares the complete snapshot, including the state sequence, values and device report fields.

#### `commit_status` <a name="topic-state.commit-status"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status -->

Reports what is known about accepting a replica's commit. Inspect it even if the operation completed with no transport error.

### Members of `commit_status` <a name="topic-state-types-store-riwo.msgbus.topic-state.commit-status"></a>

#### `commit_status::unknown` <a name="topic-state.commit-status.unknown"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.unknown -->

The replica cannot establish the outcome, for example after a timeout or cancellation. Resolve the saved operation before starting a replacement commit.

#### `commit_status::committed` <a name="topic-state.commit-status.committed"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.committed -->

The authority has saved the revision and its receipt. Wait for device application separately when it matters.

#### `commit_status::conflict` <a name="topic-state.commit-status.conflict"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.conflict -->

The draft's base revision differs from the authority's current revision. Refresh and explicitly rebase a reviewed draft before committing again.

#### `commit_status::rejected` <a name="topic-state.commit-status.rejected"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.rejected -->

The authority did not accept this edit, for example because validation or the write permission check failed. Inspect the receipt reason when available.

#### `commit_status::operation_mismatch` <a name="topic-state.commit-status.operation-mismatch"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.operation-mismatch -->

This replica and operation number already identify an edit with different contents. Reconcile the saved operation and receipt before proceeding.

#### `commit_status::obsolete_operation` <a name="topic-state.commit-status.obsolete-operation"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.obsolete-operation -->

The operation number predates the latest receipt retained for this replica. The reply cannot establish whether the old edit took effect.

#### `commit_status::generation_mismatch` <a name="topic-state.commit-status.generation-mismatch"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.generation-mismatch -->

The authority's binding differs from the request binding. Check the target authority and generation before retrying or migrating the replica.

#### `commit_status::unavailable` <a name="topic-state.commit-status.unavailable"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.unavailable -->

The authority cannot process the edit at present, for example after a storage failure or when its replica limit has been reached. This reply does not settle the pending operation.

#### `commit_result` <a name="topic-state.commit-result"></a>

<!-- signature:riwo.msgbus.topic-state.commit-result -->

Carries the status, operation number, version, optional reason and an optional snapshot. Use the status to decide whether the version describes a saved edit or the operation still needs reconciliation.

#### `transport_options` <a name="topic-state.transport-options"></a>

<!-- signature:riwo.msgbus.topic-state.transport-options -->

Configures the route prefix, maximum configuration or actual value size, subscription options and diagnostic callback. The defaults use the `state` prefix and a 64 KiB value limit.

## Behavior <a name="behavior"></a>

Choose one store per open session. Use a file store when operation receipts or confirmed state must survive process restart. Give the authority and each replica their own record path. For file and custom stores, the session runs `load()` and `replace()` serially on storage workers. This also applies to custom stores that wrap an in-memory store.

Keep the binding's generation and revision together when carrying a snapshot between workflows. Start a new generation when migrating a fenced authority. Within a generation, use the snapshot's `state_seq` to order observed state updates. Commit acceptance and device application are separate events.

## Errors and cancellation <a name="errors"></a>

`make_file_store()` can report `invalid_configuration` for an unusable path or record-size limit, or a system error if it cannot acquire the file lock. `load()` or `replace()` returns `message_too_large` when the record exceeds the configured limit. An empty `load()` result is normal for new storage. Treat read, write and lease failures as errors rather than initializing over a previous record.

## See also <a name="related"></a>

[Authority sessions](topic-state-authority-api.md) · [Replica sessions](topic-state-replica-api.md) · [Topic-state example](topic-state-example.md)
