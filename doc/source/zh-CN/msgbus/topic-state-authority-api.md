权威端管理一个主题状态绑定的所需配置，并记录设备已经应用的状态。

## 声明 <a name="declarations"></a>

#### `apply_report` <a name="topic-state.apply-report"></a>

<!-- signature:riwo.msgbus.topic-state.apply-report -->

携带设备应用状态、可选的观测值和诊断原因。报告应用成功时，必须提供从设备观测到的实际值。

#### `apply_handler_t` <a name="topic-state.apply-handler-t"></a>

<!-- signature:riwo.msgbus.topic-state.apply-handler-t -->

设备回调签名，接收配置版本和借用的所需配置字节。它可以直接返回 `apply_report`，也可以通过可等待对象返回，并等待设备 I/O。

#### `authority_options` <a name="topic-state.authority-options"></a>

<!-- signature:riwo.msgbus.topic-state.authority-options -->

配置存储、初始所需值、传输、副本上限以及写权限、验证和设备回调。只有在受控恢复时才设置 `restore_from`，源权威端须属于同一主题、代次更低，且已被隔离。

权威端为每个写入副本 ID 保留最近一次操作的回执，以便在重启后逐字节核对重试内容。请复用稳定的副本 ID。`max_replicas` 默认允许保存 64 个不同 ID 的回执，副本断开连接时仍保留回执。

权威端可读取 RMA1 和 RMA2 记录。写入含回执的记录时使用 RMA2。与当前所需值相同的内容只保存一次，长度相同且仅局部变化的内容可只保存变化的块。差异编码无法节省空间时保存原文。每条记录都能独立恢复。网络协议和副本记录格式保持不变。

仅支持 RMA1 的旧版本无法读取 RMA2。打开已有记录时，重置设备应用状态也可能触发写入。如果需要回退，请在升级前关闭会话并备份相关记录。

#### `basic_authority<Exec>` <a name="topic-state.basic-authority"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority -->

单个绑定权威端的仅可移动句柄。它接收基于修订的编辑、保存回执，并发布更新后的配置和设备状态。

### `basic_authority` 的成员 <a name="topic-state-authority-riwo.msgbus.topic-state.basic-authority"></a>

#### `executor_type` <a name="topic-state.basic-authority.executor-type"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.executor-type -->

表示 `Exec` 指定的执行器类型。`open()` 所接收的域也使用此类型。

#### `executor_t` <a name="topic-state.basic-authority.executor-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.executor-t -->

`executor_type` 的简写，也是 `get_executor()` 的返回类型。

#### `domain_t` <a name="topic-state.basic-authority.domain-t"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.domain-t -->

表示 `basic_domain<executor_type>`。权威端使用此已打开的 Msgbus 域接收编辑并发布更新。

#### `basic_authority()` <a name="topic-state.basic-authority.basic-authority"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.basic-authority -->

构造尚未连接的权威端。报告或执行设备操作前，应先调用 `open()` 将其绑定到已打开的域。

#### `~basic_authority()` <a name="topic-state.basic-authority.-basic-authority"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.-basic-authority -->

句柄释放实现时请求关闭会话。如需等待设备队列和会话清理结束，请调用 `close()` 并等待完成。

#### `basic_authority(basic_authority&&)` <a name="topic-state.basic-authority.basic-authority.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.basic-authority.overload-2 -->

转移权威端会话句柄，并将源对象重置为未连接状态。

#### `operator=(basic_authority&&)` <a name="topic-state.basic-authority.move-assignment"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.move-assignment -->

替换会话句柄。已有旧会话时会请求关闭，源对象则变为未连接状态。

#### `open(domain, binding, options)` <a name="topic-state.basic-authority.open"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.open -->

绑定存储并恢复与所选绑定匹配的记录，或用 `initial_value` 初始化新记录，然后订阅副本请求。配置了应用回调时，打开会话会安排应用设备配置。

#### `open(domain, binding)` <a name="topic-state.basic-authority.open.overload-2"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.open.overload-2 -->

使用默认权威端选项打开会话，包括新建内存存储、空的初始所需值以及空应用回调。

#### `close()` <a name="topic-state.basic-authority.close"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.close -->

停止接收权威端工作，在当前设备回调和会话资源清理结束后完成。存储记录仍可供后续恢复。

#### `report(version, result)` <a name="topic-state.basic-authority.report"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.report -->

记录指定版本的设备结果。较早修订只要不早于已记录的应用修订，就可以更新观测状态。当前修订的报告还会更新其应用状态和原因。

#### `execute(version, command)` <a name="topic-state.basic-authority.execute"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.execute -->

只有指定版本仍与当前已成功应用的配置一致时才执行命令。校验与命令都在设备操作序列中运行。命令应包含依赖该配置的设备操作，或在命令内完成设备预留。

#### `get_executor()` <a name="topic-state.basic-authority.get-executor"></a>

<!-- signature:riwo.msgbus.topic-state.basic-authority.get-executor -->

返回打开会话时从域中取得的执行器。尚无端点时，默认执行器类型返回空 `asio::any_io_executor`，具体执行器特化则会终止程序。

#### `authority` <a name="topic-state.authority"></a>

<!-- signature:riwo.msgbus.topic-state.authority -->

`basic_authority<asio::any_io_executor>` 的别名，可与默认 Msgbus 域类型配合使用。

## 使用流程 <a name="behavior"></a>

选择权威端 ID 和代次，并为会话提供专用存储。在权威端替换所需配置之前验证写入。恢复时，存储保留已提交的配置和副本回执。收到新的设备报告之前，权威端将设备应用状态视为未知。

配置 `apply` 后，设备处理器在权威端的设备操作序列中运行。没有配置该处理器时，应串行写入设备，并按完成顺序调用 `report()`。仅在实际观察到值后报告该值。已提交修订可开始设备应用，`execute()` 则要求同一修订既是当前修订，又已成功应用。仍在运行的设备操作可能使用相关资源，应等待 `close()` 完成后再释放。

## 错误与取消 <a name="errors"></a>

绑定、值大小限制或恢复来源无效时，`open()` 可能返回 `invalid_configuration`。报告的代次不匹配时返回 `state_generation_mismatch`，报告早于已记录的应用修订时返回 `state_superseded`。指定的修订已不再是当前修订，或尚未应用时，`execute()` 返回 `state_version_unavailable`。命令抛出异常时返回 `callback_failed`。报告或命令在轮到执行之前被取消时，返回 `operation_aborted`。

## 相关文档 <a name="related"></a>

[主题状态类型与存储](topic-state-types-store-api.md) · [副本会话](topic-state-replica-api.md) · [主题状态示例](topic-state-example.md)
