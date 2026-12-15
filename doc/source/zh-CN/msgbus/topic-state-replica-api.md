使用副本读取权威端的所需状态、暂存本地编辑，并跟踪设备是否应用该配置。

## 声明 {#declarations}

#### `sync_status` {#topic-state.sync-status}

{{signature:riwo.msgbus.topic-state.sync-status}}

表示副本最近一次验证权威端快照后的状态。副本未验证时仍可能持有缓存值或本地值。

### `sync_status` 的成员 {#topic-state-replica-riwo.msgbus.topic-state.sync-status}

#### `sync_status::initializing` {#topic-state.sync-status.initializing}

{{signature:riwo.msgbus.topic-state.sync-status.initializing}}

正在打开会话或等待验证首份快照时的初始状态。

#### `sync_status::verified` {#topic-state.sync-status.verified}

{{signature:riwo.msgbus.topic-state.sync-status.verified}}

副本在验证窗口内收到了匹配的权威端快照。该窗口使用 `clock_t` 计时。

#### `sync_status::unverified` {#topic-state.sync-status.unverified}

{{signature:riwo.msgbus.topic-state.sync-status.unverified}}

尚未完成验证，或先前的验证已不再有效。需要已确认状态时，检查 `last_verified` 并请求刷新。

#### `view` {#topic-state.view}

{{signature:riwo.msgbus.topic-state.view}}

表示副本本地视图，包括已确认快照、当前值、草稿基准、待处理操作和验证状态。提交草稿前检查 `needs_review`。

### `view` 的成员 {#topic-state-replica-riwo.msgbus.topic-state.view}

#### `view::operator==` {#topic-state.view.move-assignment}

{{signature:riwo.msgbus.topic-state.view.move-assignment}}

比较完整视图，包括同步元数据和当前值。即使值的字节相同，视图也可能发生变化。

#### `replica_options` {#topic-state.replica-options}

{{signature:riwo.msgbus.topic-state.replica-options}}

配置副本 ID、存储、传输及轮询、验证、请求和重试时序。存储指针为空时，打开会话会创建新的内存存储。

#### `basic_replica<Exec>` {#topic-state.basic-replica}

{{signature:riwo.msgbus.topic-state.basic-replica}}

单个副本会话的仅可移动句柄。它分别跟踪已确认快照和本地编辑状态，设备应用另行处理。

### `basic_replica` 的成员 {#topic-state-replica-riwo.msgbus.topic-state.basic-replica}

#### `executor_type` {#topic-state.basic-replica.executor-type}

{{signature:riwo.msgbus.topic-state.basic-replica.executor-type}}

表示 `Exec` 指定的执行器类型。`open()` 所接收的域也使用此类型。

#### `executor_t` {#topic-state.basic-replica.executor-t}

{{signature:riwo.msgbus.topic-state.basic-replica.executor-t}}

`executor_type` 的简写，也是 `get_executor()` 的返回类型。

#### `domain_t` {#topic-state.basic-replica.domain-t}

{{signature:riwo.msgbus.topic-state.basic-replica.domain-t}}

表示 `basic_domain<executor_type>`。打开副本会话时使用这个已打开的 Msgbus 域绑定传输。

#### `value_handler_t` {#topic-state.basic-replica.value-handler-t}

{{signature:riwo.msgbus.topic-state.basic-replica.value-handler-t}}

值变更处理器的签名，接收旧、新两个 `optional<value_t>`。回调可同步完成，也可返回可等待对象。

#### `snapshot_handler_t` {#topic-state.basic-replica.snapshot-handler-t}

{{signature:riwo.msgbus.topic-state.basic-replica.snapshot-handler-t}}

视图处理器的签名，接收完整的本地 `view`，包括同步或草稿信息的变化。处理器可返回可等待对象。

#### `basic_replica()` {#topic-state.basic-replica.basic-replica}

{{signature:riwo.msgbus.topic-state.basic-replica.basic-replica}}

构造尚未连接的副本。提交编辑或开始等待前，先使用已打开的域调用 `open()`。

#### `~basic_replica()` {#topic-state.basic-replica.-basic-replica}

{{signature:riwo.msgbus.topic-state.basic-replica.-basic-replica}}

句柄释放实现时请求关闭。如果继续执行前需要确保存储或处理器已结束，请调用 `close()` 并等待完成。

#### `basic_replica(basic_replica&&)` {#topic-state.basic-replica.basic-replica.overload-2}

{{signature:riwo.msgbus.topic-state.basic-replica.basic-replica.overload-2}}

转移会话句柄，并将源对象重置为尚未连接的副本。

#### `operator=(basic_replica&&)` {#topic-state.basic-replica.move-assignment}

{{signature:riwo.msgbus.topic-state.basic-replica.move-assignment}}

替换当前会话句柄。已有旧会话时会请求关闭，移动后的源对象变为未连接状态。

#### `open(domain, binding, options)` {#topic-state.basic-replica.open}

{{signature:riwo.msgbus.topic-state.basic-replica.open}}

绑定配置的存储，恢复已保存的状态，并订阅权威端回复和更新。完成表示会话已打开，验证会另行进行。

#### `open(domain, binding, replica_id)` {#topic-state.basic-replica.open.overload-2}

{{signature:riwo.msgbus.topic-state.basic-replica.open.overload-2}}

使用传入的副本 ID 和其他默认选项打开会话，其中包括新建的内存存储。

#### `close()` {#topic-state.basic-replica.close}

{{signature:riwo.msgbus.topic-state.basic-replica.close}}

停止副本会话，完成待处理的本地等待，并在关闭后释放会话资源。持久化记录仍可在重新打开时使用。

#### `set(value)` {#topic-state.basic-replica.set}

{{signature:riwo.msgbus.topic-state.basic-replica.set}}

将传入字节复制到本地草稿。首次编辑时，如有已确认版本，则以它为基准。草稿在提交前只保存在本地。

#### `get()` {#topic-state.basic-replica.get}

{{signature:riwo.msgbus.topic-state.basic-replica.get}}

返回本地的可选值副本。按草稿、待处理提交、已确认所需值的顺序取第一个可用值。

#### `snapshot()` {#topic-state.basic-replica.snapshot}

{{signature:riwo.msgbus.topic-state.basic-replica.snapshot}}

返回当前本地视图的副本，无需联系权威端。需要新的权威端响应时使用 `refresh()`。

#### `rollback()` {#topic-state.basic-replica.rollback}

{{signature:riwo.msgbus.topic-state.basic-replica.rollback}}

清除本地草稿。待处理的提交及其已保存操作仍然保留。

#### `commit()` {#topic-state.basic-replica.commit}

{{signature:riwo.msgbus.topic-state.basic-replica.commit}}

按基准修订冻结草稿，保存操作并将编辑发送给权威端。确认配置被接受前，应检查 `commit_result.status`。

#### `resolve_commit()` {#topic-state.basic-replica.resolve-commit}

{{signature:riwo.msgbus.topic-state.basic-replica.resolve-commit}}

使用同一操作号重试或查询已保存的待处理操作。如果操作已经确认，则在有记录时返回上一次的结果。

#### `refresh()` {#topic-state.basic-replica.refresh}

{{signature:riwo.msgbus.topic-state.basic-replica.refresh}}

安排读取权威端，并在处理回复后返回本地视图。支持取消的 token 可以结束此次刷新等待。

#### `rebase(value, expected)` {#topic-state.basic-replica.rebase}

{{signature:riwo.msgbus.topic-state.basic-replica.rebase}}

使用指定字节和基准版本替换本地草稿。`expected` 必须仍与已确认快照一致，否则返回 `state_needs_rebase`。

#### `on_changed(handler)` {#topic-state.basic-replica.on-changed}

{{signature:riwo.msgbus.topic-state.basic-replica.on-changed}}

注册当前值变更处理器。处理器接收旧、新两个可选值。传入空处理器可解除绑定。

#### `on_snapshot(handler)` {#topic-state.basic-replica.on-snapshot}

{{signature:riwo.msgbus.topic-state.basic-replica.on-snapshot}}

将当前视图加入新处理器的待通知队列，之后通知视图变化。只有元数据变化时也会通知。

#### `wait_applied(version)` {#topic-state.basic-replica.wait-applied}

{{signature:riwo.msgbus.topic-state.basic-replica.wait-applied}}

指定代次和修订收到设备应用成功报告时完成。更新的已确认修订会使等待失效。同一修订报告失败时返回 `state_apply_failed`。

#### `wait_changed()` {#topic-state.basic-replica.wait-changed}

{{signature:riwo.msgbus.topic-state.basic-replica.wait-changed}}

等待当前本地值发生变化并返回更新后的视图。只影响视图元数据的变化可通过 `on_snapshot()` 观察。

#### `unbind_changed()` {#topic-state.basic-replica.unbind-changed}

{{signature:riwo.msgbus.topic-state.basic-replica.unbind-changed}}

移除当前值处理器，并丢弃该次注册中已排队的通知。已运行的回调可以继续完成。

#### `unbind_snapshot()` {#topic-state.basic-replica.unbind-snapshot}

{{signature:riwo.msgbus.topic-state.basic-replica.unbind-snapshot}}

移除视图处理器，并丢弃该次注册中已排队的通知。已运行的回调可以继续完成。

#### `get_executor()` {#topic-state.basic-replica.get-executor}

{{signature:riwo.msgbus.topic-state.basic-replica.get-executor}}

返回打开会话时从域中取得的执行器。尚无端点时，默认执行器类型返回空 `asio::any_io_executor`，具体执行器特化则会终止程序。

#### `replica` {#topic-state.replica}

{{signature:riwo.msgbus.topic-state.replica}}

`basic_replica<asio::any_io_executor>` 的别名，可与默认 Msgbus 域类型配合使用。

## 使用流程 {#behavior}

打开副本后，编辑前先检查已确认快照。用 `set()` 暂存字节，再用 `commit()` 按基准修订提交草稿。如果权威端的修订已推进，应根据新快照复核草稿，并在重试前将其版本传入 `rebase()`。重新打开副本时需要恢复待处理操作的场景，应使用持久化存储。

收到已提交回执后，如果后续工作依赖设备状态，请调用 `wait_applied()`。通过 `on_changed()` 订阅当前值的变化，通过 `on_snapshot()` 订阅同步与草稿元数据。各处理器的通知分别按顺序在状态执行器上运行。异步处理器完成前，传入的值保持有效。

## 错误与取消 {#errors}

提交可能在本地因 `state_no_draft`、`state_needs_rebase` 或 `state_commit_in_progress` 失败。回复丢失、超时或取消提交等待可能得到 `commit_status::unknown`。由于权威端可能已保存原编辑，发起替代提交前请先调用 `resolve_commit()`。通过兼容 token 取消刷新或状态等待会得到 `operation_aborted`。`wait_applied()` 还会分别报告代次不匹配、修订已被替代或设备应用失败。

## 相关文档 {#related}

[主题状态类型与存储]({{page:api.msgbus.topic-state-types-store}}) · [权威端会话]({{page:api.msgbus.topic-state-authority}}) · [主题状态示例]({{page:msgbus.topic-state}})
