Use a replica to read an authority's desired state, stage a local edit and track whether the device applies it.

## Declarations <a name="declarations"></a>

#### `sync_status` <a name="topic-state.sync-status"></a>

<!-- signature:riwo.msgbus.topic-state.sync-status -->

Indicates how recently this replica verified its authority snapshot. The cached or local value can still be present while the replica is unverified.

### Members of `sync_status` <a name="topic-state-replica-riwo.msgbus.topic-state.sync-status"></a>

#### `sync_status::initializing` <a name="topic-state.sync-status.initializing"></a>

<!-- signature:riwo.msgbus.topic-state.sync-status.initializing -->

Initial state while opening or waiting for verification of the first snapshot.

#### `sync_status::verified` <a name="topic-state.sync-status.verified"></a>

<!-- signature:riwo.msgbus.topic-state.sync-status.verified -->

The replica received a matching authority snapshot within its verification window. The window is measured using `clock_t`.

#### `sync_status::unverified` <a name="topic-state.sync-status.unverified"></a>

<!-- signature:riwo.msgbus.topic-state.sync-status.unverified -->

Verification has not been established or is no longer current. Check `last_verified` and request a refresh when a confirmed state is required.

#### `view` <a name="topic-state.view"></a>

<!-- signature:riwo.msgbus.topic-state.view -->

Returns a local representation of the confirmed snapshot, effective value, draft base, pending operation and verification state. Check `needs_review` before committing a draft.

### Members of `view` <a name="topic-state-replica-riwo.msgbus.topic-state.view"></a>

#### `view::operator==` <a name="topic-state.view.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.view.move-assignment -->

Compares the complete view, including synchronization metadata and the effective value. A view can change even when its value bytes remain the same.

#### `replica_options` <a name="topic-state.replica-options"></a>

<!-- signature:riwo.msgbus.topic-state.replica-options -->

Configures the replica ID, store, transport and timings for polling, verification, requests and retries. A null store selects a new in-memory store when opened.

#### `basic_replica<Exec>` <a name="topic-state.basic-replica"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica -->

Move-only handle for one replica session. It keeps a confirmed snapshot and local editing state independently of device application.

### Members of `basic_replica` <a name="topic-state-replica-riwo.msgbus.topic-state.basic-replica"></a>

#### `executor_type` <a name="topic-state.basic-replica.executor-type"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.executor-type -->

Names the executor type passed as `Exec`. This type also parameterizes the domain accepted by `open()`.

#### `executor_t` <a name="topic-state.basic-replica.executor-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.executor-t -->

Shorthand for `executor_type` and the return type of `get_executor()`.

#### `domain_t` <a name="topic-state.basic-replica.domain-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.domain-t -->

Names `basic_domain<executor_type>`, the open Msgbus domain used to bind the replica's transport.

#### `value_handler_t` <a name="topic-state.basic-replica.value-handler-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.value-handler-t -->

Handler signature for old and new `optional<value_t>` values. A callback may complete synchronously or return an awaitable.

#### `snapshot_handler_t` <a name="topic-state.basic-replica.snapshot-handler-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.snapshot-handler-t -->

Handler signature for a complete local `view`, including changes to synchronization or draft information. It may return an awaitable.

#### `basic_replica()` <a name="topic-state.basic-replica.basic-replica"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.basic-replica -->

Constructs a disconnected replica. Use `open()` with an active domain before submitting edits or waits.

#### `~basic_replica()` <a name="topic-state.basic-replica.-basic-replica"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.-basic-replica -->

Requests shutdown when the handle releases its implementation. Use `close()` and wait for completion when the store or handlers must be finished before continuing.

#### `basic_replica(basic_replica&&)` <a name="topic-state.basic-replica.basic-replica.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.basic-replica.overload-2 -->

Transfers the session handle and leaves the source as a disconnected replica.

#### `operator=(basic_replica&&)` <a name="topic-state.basic-replica.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.move-assignment -->

Replaces the current session handle, requesting shutdown of the old session if present. The moved-from object becomes disconnected.

#### `open(domain, binding, options)` <a name="topic-state.basic-replica.open"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.open -->

Attaches the configured store, restores any saved state and subscribes for authority replies and updates. Completion means the session is open. Verification progresses separately.

#### `open(domain, binding, replica_id)` <a name="topic-state.basic-replica.open.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.open.overload-2 -->

Opens with the supplied replica ID and default remaining options, including a fresh in-memory store.

#### `close()` <a name="topic-state.basic-replica.close"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.close -->

Stops the replica session, completes pending local waits and releases session resources after shutdown. The persistent record remains available for reopening.

#### `set(value)` <a name="topic-state.basic-replica.set"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.set -->

Copies the supplied bytes into the local draft. The first edit uses the current confirmed version as its base when available. The draft remains local until commit.

#### `get()` <a name="topic-state.basic-replica.get"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.get -->

Returns a local optional copy. The effective value comes from the draft, then a pending commit, then the confirmed desired value, in that order.

#### `snapshot()` <a name="topic-state.basic-replica.snapshot"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.snapshot -->

Returns a copy of the current local view without contacting the authority. Use `refresh()` when a new authority response is required.

#### `rollback()` <a name="topic-state.basic-replica.rollback"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.rollback -->

Clears the local draft. A pending commit and its saved operation are preserved.

#### `commit()` <a name="topic-state.basic-replica.commit"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.commit -->

Freezes a draft against its base revision, saves the operation and sends the edit to the authority. Inspect `commit_result.status` before treating the configuration as accepted.

#### `resolve_commit()` <a name="topic-state.basic-replica.resolve-commit"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.resolve-commit -->

Retries or resolves the saved pending operation using the same operation number. If it is already settled, returns the saved last result when available.

#### `refresh()` <a name="topic-state.basic-replica.refresh"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.refresh -->

Schedules an authority read and completes with a local view after the response is processed. A cancellation token can end the caller's refresh wait.

#### `rebase(value, expected)` <a name="topic-state.basic-replica.rebase"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.rebase -->

Replaces the local draft using the supplied bytes and base version. `expected` must still match the confirmed snapshot, or the call returns `state_needs_rebase`.

#### `on_changed(handler)` <a name="topic-state.basic-replica.on-changed"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.on-changed -->

Registers a handler for changes to the effective value. It receives old and new optional values. Use an empty handler to unbind it.

#### `on_snapshot(handler)` <a name="topic-state.basic-replica.on-snapshot"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.on-snapshot -->

Queues the current view for the new handler and then delivers later view changes. It also reports metadata-only changes.

#### `wait_applied(version)` <a name="topic-state.basic-replica.wait-applied"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.wait-applied -->

Completes when the requested revision in the bound generation has a successful device application report. A newer confirmed revision supersedes the wait. A matching failed report returns `state_apply_failed`.

#### `wait_changed()` <a name="topic-state.basic-replica.wait-changed"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.wait-changed -->

Waits for a change to the effective local value and returns the resulting view. Use `on_snapshot()` to observe changes that affect only the view metadata.

#### `unbind_changed()` <a name="topic-state.basic-replica.unbind-changed"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.unbind-changed -->

Removes the effective-value handler and discards queued notifications for that registration. An already running callback can finish.

#### `unbind_snapshot()` <a name="topic-state.basic-replica.unbind-snapshot"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.unbind-snapshot -->

Removes the view handler and discards queued notifications for that registration. An already running callback can finish.

#### `get_executor()` <a name="topic-state.basic-replica.get-executor"></a>

<!-- signature:riwo.msgbus.topic-state.basic-replica.get-executor -->

Returns the executor captured from the domain when opening. Without an endpoint, the default executor type returns an empty `asio::any_io_executor` and a concrete executor specialization terminates.

#### `replica` <a name="topic-state.replica"></a>

<!-- signature:riwo.msgbus.topic-state.replica -->

Alias for `basic_replica<asio::any_io_executor>`. Use it with the default Msgbus domain type.

## Behavior <a name="behavior"></a>

Open the replica and inspect the confirmed snapshot before editing. Stage bytes with `set()`, then use `commit()` to submit the draft at its base revision. If the authority has advanced, review the draft against the new snapshot and pass its version to `rebase()` before trying again. Keep a durable store when reopening the replica must restore its pending operation.

Use `wait_applied()` after a committed receipt if later work depends on the device. Subscribe with `on_changed()` for effective-value updates or `on_snapshot()` for synchronization and draft metadata. Notifications run in order per handler on the state executor. Argument values remain valid until an asynchronous handler completes.

## Errors and cancellation <a name="errors"></a>

A commit can fail locally with `state_no_draft`, `state_needs_rebase` or `state_commit_in_progress`. A lost reply, timeout or cancelled commit wait can leave `commit_status::unknown`. Call `resolve_commit()` before submitting a replacement, since the authority may already have saved the original edit. Refresh and state waits cancelled through a compatible token finish with `operation_aborted`. `wait_applied()` also reports a mismatched generation, a superseding revision or a failed device apply as distinct errors.

## See also <a name="related"></a>

[Topic-state types and stores](topic-state-types-store-api.md) · [Authority sessions](topic-state-authority-api.md) · [Topic-state example](topic-state-example.md)
