An authority owns the desired configuration for one topic-state binding and records what the device has applied.

## Declarations <a name="declarations"></a>

#### `apply_report` <a name="topic-state.apply-report"></a>

<!-- signature:riwo.msgbus.topic-state.apply-report -->

Carries the device's apply status, optional observed value and diagnostic reason. An applied report must include an actual value observed from the device.

#### `apply_handler_t` <a name="topic-state.apply-handler-t"></a>

<!-- signature:riwo.msgbus.topic-state.apply-handler-t -->

Device callback that receives the configuration version and borrowed desired bytes. It returns `apply_report` directly or through an awaitable, and may await device I/O.

#### `authority_options` <a name="topic-state.authority-options"></a>

<!-- signature:riwo.msgbus.topic-state.authority-options -->

Configures the store, initial desired value, transport, replica limit and write, validation and device callbacks. Set `restore_from` only for a controlled recovery from a fenced authority of the same topic and a lower generation.

The authority retains the latest receipt for each writing replica ID so it can compare retries byte for byte after a restart. Reuse stable replica IDs. By default, `max_replicas` allows receipts for 64 distinct IDs. Disconnecting keeps the receipt.

Authorities read both RMA1 and RMA2 records and write RMA2 when the record contains receipts. Values identical to the desired value share its bytes. For equal-length values with local changes, a receipt can store just the changed blocks. The full value is stored when encoding the differences would save no space. Each record is self-contained. The network protocol and replica record format are unchanged.

Older releases that only support RMA1 cannot read RMA2. Opening an existing record can trigger a write when resetting device application status. If you may need to roll back, close the sessions and back up their records before upgrading.

#### `basic_authority<Exec>` <a name="topic-state.basic-authority"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority -->

Move-only handle for the authority of one binding. It accepts revision-based edits, saves receipts and publishes the resulting configuration and device state.

### Members of `basic_authority` <a name="topic-state-authority-riwo.msgbus.topic-state.basic-authority"></a>

#### `executor_type` <a name="topic-state.basic-authority.executor-type"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.executor-type -->

Names the executor type passed as `Exec`. This type also parameterizes the domain accepted by `open()`.

#### `executor_t` <a name="topic-state.basic-authority.executor-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.executor-t -->

Shorthand for `executor_type` and the return type of `get_executor()`.

#### `domain_t` <a name="topic-state.basic-authority.domain-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.domain-t -->

Names `basic_domain<executor_type>`, the open Msgbus domain used by the authority to receive edits and publish updates.

#### `basic_authority()` <a name="topic-state.basic-authority.basic-authority"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.basic-authority -->

Constructs a disconnected authority. Bind it to an active domain with `open()` before reporting or executing device work.

#### `~basic_authority()` <a name="topic-state.basic-authority.-basic-authority"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.-basic-authority -->

Requests session shutdown when the handle releases its implementation. To wait for queued device work and session cleanup, call `close()` and wait for completion.

#### `basic_authority(basic_authority&&)` <a name="topic-state.basic-authority.basic-authority.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.basic-authority.overload-2 -->

Transfers the authority session handle and leaves the source disconnected.

#### `operator=(basic_authority&&)` <a name="topic-state.basic-authority.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.move-assignment -->

Replaces the session handle, requesting shutdown for the old session if present. The source becomes disconnected.

#### `open(domain, binding, options)` <a name="topic-state.basic-authority.open"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.open -->

Attaches the store and restores a record matching the selected binding, or initializes a fresh record from `initial_value`. It then subscribes for replica requests. When an apply callback is configured, opening schedules device application.

#### `open(domain, binding)` <a name="topic-state.basic-authority.open.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.open.overload-2 -->

Opens using default authority options, including a new in-memory store, an empty initial desired value and no apply callback.

#### `close()` <a name="topic-state.basic-authority.close"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.close -->

Stops accepting authority work and completes after the session's active device callback and resource cleanup finish. The store record remains available for later recovery.

#### `report(version, result)` <a name="topic-state.basic-authority.report"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.report -->

Records a device outcome for the supplied version. An older revision can update observed state if it is not earlier than the applied revision already recorded. A report of the current revision also updates its apply status and reason.

#### `execute(version, command)` <a name="topic-state.basic-authority.execute"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.execute -->

Runs the command only if the version still matches the current successfully applied configuration. The check and command run in the device sequence. Include the dependent device operation or reserve the device inside the command.

#### `get_executor()` <a name="topic-state.basic-authority.get-executor"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.get-executor -->

Returns the executor captured from the domain when opening. Without an endpoint, the default executor type returns an empty `asio::any_io_executor` and a concrete executor specialization terminates.

#### `authority` <a name="topic-state.authority"></a>

<!-- signature:riwo.msgbus.topic-state.authority -->

Alias for `basic_authority<asio::any_io_executor>`. Use it with the default Msgbus domain type.

## Behavior <a name="behavior"></a>

Choose an authority ID and generation, and give the session a dedicated store. Validate writes before the authority replaces its desired state. On recovery, the store preserves the committed configuration and replica receipts. The authority treats the device application state as unknown until it is reported again.

Configure `apply` for a device handler that runs in the authority's device sequence. Without it, serialize device writes and call `report()` in completion order. Report actual values only after observing them. A committed revision is ready for device application, while `execute()` requires that the same revision is both current and successfully applied. Wait for `close()` before releasing resources still used by active device work.

## Errors and cancellation <a name="errors"></a>

An invalid binding, value limit or restore source can fail `open()` with `invalid_configuration`. A report from the wrong generation returns `state_generation_mismatch`; a report older than the recorded applied revision returns `state_superseded`. `execute()` returns `state_version_unavailable` when the requested revision is no longer current or has yet to be applied. A command exception maps to `callback_failed`. If a report or command is cancelled before its turn in the device sequence, it completes with `operation_aborted`.

## See also <a name="related"></a>

[Topic-state types and stores](topic-state-types-store-api.md) · [Replica sessions](topic-state-replica-api.md) · [Topic-state example](topic-state-example.md)
