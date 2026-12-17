使用这些类型标识主题状态会话、解读快照和提交回执，并保存会话记录。

## 声明 <a name="declarations"></a>

#### `store` <a name="topic-state.store"></a>

<!-- signature:riwo.msgbus.topic-state.store -->

用于保存一条不透明主题状态记录的抽象存储接口。权威端或副本需要保留会话状态时，为该会话提供专用存储。

同一存储实例的 `load()` 和 `replace()` 始终串行执行，连续调用可能在不同的工作线程上运行。不同实例可以并行读写。自定义存储若共用同一底层资源，应自行同步对该资源的访问。会话关闭完成后，其他会话才能取得该实例的租约。

### `store` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.store"></a>

#### `store::lease` <a name="topic-state.store.lease"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease -->

独占使用守卫的前置声明。会话在读取或替换记录前取得守卫。

#### `store::record_type` <a name="topic-state.store.record-type"></a>

<!-- signature:riwo.msgbus.topic-state.store.record-type -->

用 `std::vector<std::byte>` 持有记录字节。自定义存储应将这些字节作为不透明数据保存。

#### `store()` <a name="topic-state.store.store"></a>

<!-- signature:riwo.msgbus.topic-state.store.store -->

构造自定义存储的基类部分，其独占使用槽位初始可用。

#### `~store()` <a name="topic-state.store.-store"></a>

<!-- signature:riwo.msgbus.topic-state.store.-store -->

存储基类的虚析构函数。由派生类析构函数释放文件锁等后端资源。

#### `load()` <a name="topic-state.store.load"></a>

<!-- signature:riwo.msgbus.topic-state.store.load -->

有记录时返回记录副本。成功返回空 optional 表示没有记录，读取失败通过错误通道报告。

#### `replace(record)` <a name="topic-state.store.replace"></a>

<!-- signature:riwo.msgbus.topic-state.store.replace -->

在调用期间借用传入字节，并原子替换整条记录。持久化后端必须保证成功写入的记录可在重启后恢复。

#### `store_ptr` <a name="topic-state.store-ptr"></a>

<!-- signature:riwo.msgbus.topic-state.store-ptr -->

存储的共享所有权句柄。传递句柄无需取得独占使用权，会话通过租约单独取得独占使用权。

#### `make_memory_store()` <a name="topic-state.make-memory-store"></a>

<!-- signature:riwo.msgbus.topic-state.make-memory-store -->

创建空的内存记录存储。适用于模拟场景，以及允许在销毁存储或重启进程时丢失的状态。

即使所有存储工作线程都在忙，会话也可以在域的串行执行器上打开新的内存存储，并将已编码记录的所有权直接交给它。重新打开已有记录的内存存储时，仍由工作线程复制记录。直接调用 `replace()` 会复制传入的字节，`load()` 返回独立副本。

#### `make_file_store(path, max_record_bytes)` <a name="topic-state.make-file-store"></a>

<!-- signature:riwo.msgbus.topic-state.make-file-store -->

使用专用文件路径打开持久化存储。记录大小默认上限为 64 MiB。返回的存储持有文件锁直到销毁，同时使用的记录应采用不同路径。

#### `store::lease` <a name="topic-state.store.lease.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.overload-2 -->

仅可移动的守卫，同时持有共享指针与独占使用权。即使释放其他共享指针，守卫仍保持存储对象有效。

### `store::lease` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.store.lease"></a>

#### `lease(lease&&)` <a name="topic-state.store.lease.lease"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.lease -->

将存储和独占使用权转移到新租约。移动后的源租约不再持有该使用权。

#### `~lease()` <a name="topic-state.store.lease.-lease"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.-lease -->

租约仍持有独占使用权时先释放使用权，再释放其共享指针。

#### `acquire(record_store)` <a name="topic-state.store.lease.acquire"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.acquire -->

取得某个存储实例的独占使用权。空指针返回 `invalid_configuration`，存储已被租用时返回 `device_or_resource_busy`。

#### `get()` <a name="topic-state.store.lease.get"></a>

<!-- signature:riwo.msgbus.topic-state.store.lease.get -->

返回租约所持共享指针的 const 引用。该引用的有效期与租约一致。

#### `value_t` <a name="topic-state.value-t"></a>

<!-- signature:riwo.msgbus.topic-state.value-t -->

`payload` 的别名，表示用来保存配置和观测设备状态的 Msgbus 字节值。

#### `clock_t` <a name="topic-state.clock-t"></a>

<!-- signature:riwo.msgbus.topic-state.clock-t -->

`std::chrono::steady_clock` 的别名，用于轮询、重试和计算验证已过去的时间。

#### `binding` <a name="topic-state.binding"></a>

<!-- signature:riwo.msgbus.topic-state.binding -->

指定主题、权威端 ID 和代次。打开会话时，空权威端 ID 选择 `default`，代次默认为 1。

### `binding` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.binding"></a>

#### `binding::operator==` <a name="topic-state.binding.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.binding.move-assignment -->

逐项比较所存的主题、权威端 ID 和代次。在打开会话时做规范化之前，空 ID 与 `default` 的比较结果为不相等。

#### `version` <a name="topic-state.version"></a>

<!-- signature:riwo.msgbus.topic-state.version -->

将权威端代次与配置修订号配对。提交草稿或等待设备应用配置时应同时携带这两个字段。

### `version` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.version"></a>

#### `version::operator==` <a name="topic-state.version.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.version.move-assignment -->

代次与修订号均一致时返回 true。

#### `apply_status` <a name="topic-state.apply-status"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status -->

描述设备对当前修订所要求配置的应用状态。该状态与提交该修订的结果分别保存。

### `apply_status` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.apply-status"></a>

#### `apply_status::unknown` <a name="topic-state.apply-status.unknown"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.unknown -->

尚无已知的设备应用结果。权威端启动后重新确认设备状态之前使用此值。

#### `apply_status::pending` <a name="topic-state.apply-status.pending"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.pending -->

所需修订正在等待设备给出结果。提交成功后初始状态为待应用。

#### `apply_status::applied` <a name="topic-state.apply-status.applied"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.applied -->

设备已应用所报告的修订。成功应用报告必须提供观测到的实际值。

#### `apply_status::failed` <a name="topic-state.apply-status.failed"></a>

<!-- signature:riwo.msgbus.topic-state.apply-status.failed -->

设备未能应用该修订。可从快照的 `reason` 读取报告附带的诊断文本。

#### `snapshot` <a name="topic-state.snapshot"></a>

<!-- signature:riwo.msgbus.topic-state.snapshot -->

保存权威端发布的状态，包括所需配置、可选的观测值和设备应用状态。`state_seq` 独立于配置修订号，用来排列发布顺序。

### `snapshot` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.snapshot"></a>

#### `snapshot::version()` <a name="topic-state.snapshot.version"></a>

<!-- signature:riwo.msgbus.topic-state.snapshot.version -->

返回由 `binding.generation` 和 `config_revision` 组成的版本。以此快照为起点编辑配置时，将该版本用作基准。

#### `snapshot::operator==` <a name="topic-state.snapshot.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.snapshot.move-assignment -->

比较整个快照，包括状态序号、值和设备报告字段。

#### `commit_status` <a name="topic-state.commit-status"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status -->

表示副本提交是否被接受以及该结果是否已知。即使操作成功完成且无传输错误，也应检查此状态。

### `commit_status` 的成员 <a name="topic-state-types-store-riwo.msgbus.topic-state.commit-status"></a>

#### `commit_status::unknown` <a name="topic-state.commit-status.unknown"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.unknown -->

副本无法确认结果，例如发生超时或取消后。发起替代提交前，应先查询已保存操作的结果。

#### `commit_status::committed` <a name="topic-state.commit-status.committed"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.committed -->

权威端已保存修订和回执。后续操作依赖设备实际应用时，还需另行等待。

#### `commit_status::conflict` <a name="topic-state.commit-status.conflict"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.conflict -->

草稿的基准修订与权威端当前修订不同。再次提交前，先刷新状态并对复核后的草稿显式重设基准。

#### `commit_status::rejected` <a name="topic-state.commit-status.rejected"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.rejected -->

权威端未接受此编辑，例如配置验证或写权限检查失败。回执包含原因时应检查该字段。

#### `commit_status::operation_mismatch` <a name="topic-state.commit-status.operation-mismatch"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.operation-mismatch -->

相同的副本 ID 和操作号已用于内容不同的编辑。继续之前应核对所保存的操作与回执。

#### `commit_status::obsolete_operation` <a name="topic-state.commit-status.obsolete-operation"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.obsolete-operation -->

该操作号早于为此副本保留的最新回执。此回复无法说明旧编辑是否已经生效。

#### `commit_status::generation_mismatch` <a name="topic-state.commit-status.generation-mismatch"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.generation-mismatch -->

权威端绑定与请求绑定不同。重试或迁移副本前，应核对目标权威端与代次。

#### `commit_status::unavailable` <a name="topic-state.commit-status.unavailable"></a>

<!-- signature:riwo.msgbus.topic-state.commit-status.unavailable -->

权威端暂时无法处理编辑，例如存储失败或达到副本上限。此回复不能确认待处理操作的最终结果。

#### `commit_result` <a name="topic-state.commit-result"></a>

<!-- signature:riwo.msgbus.topic-state.commit-result -->

包含状态、操作号、版本、可选原因和可选快照。根据状态判断版本是否对应已保存的编辑，或该操作是否仍需核对。

#### `transport_options` <a name="topic-state.transport-options"></a>

<!-- signature:riwo.msgbus.topic-state.transport-options -->

配置路由前缀、配置值或实际值的大小上限、订阅选项及诊断回调。默认前缀为 `state`，值大小上限为 64 KiB。

## 使用流程 <a name="behavior"></a>

每个打开的会话使用独立存储。需要在进程重启后保留操作回执或已确认状态时，使用文件存储，并为权威端和各个副本分配独立记录路径。对于文件存储和自定义存储，会话在存储工作线程上串行调用 `load()` 和 `replace()`。包装内存存储的自定义存储也遵循这一规则。

在不同操作之间传递快照时，同时保留绑定的代次和修订号。迁移已隔离的权威端时启用编号更高的新代次。同一代次中，使用快照的 `state_seq` 排列观测到的状态更新。提交接受与设备实际应用是两个独立事件。

## 错误与取消 <a name="errors"></a>

路径或记录大小上限无效时，`make_file_store()` 会返回 `invalid_configuration`。无法取得文件锁时返回系统错误。记录超过配置上限时，`load()` 或 `replace()` 返回 `message_too_large`。新存储的 `load()` 返回空结果属正常情况。发生读写或租约失败时，应按错误处理，避免用初始数据覆盖旧记录。

## 相关文档 <a name="related"></a>

[权威端会话](topic-state-authority-api.md) · [副本会话](topic-state-replica-api.md) · [主题状态示例](topic-state-example.md)
