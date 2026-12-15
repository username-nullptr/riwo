## 声明 <a name="declarations"></a>

本页将公开聚合类型的数据成员逐项编入索引，便于按 C++ 名称查找配置、状态和消息字段。每项声明都按项目 C++ 排版规范展示。除下文另有说明外，应在将所属值传给 `open()` 或 `make_backend()` 之前设置字段。

### `riwo::msgbus::dbus::config` <a name="riwo-msgbus-dbus-config"></a>

D-Bus 设置仅在构建了可选 D-Bus 后端时生效。`available()` 报告构建支持情况；所选总线不可达时启动仍可能失败。

#### `riwo::msgbus::dbus::config::bus` <a name="msgbus-field-dbus-config-bus"></a>

<!-- signature:riwo.msgbus.field.dbus-config-bus -->

选择会话总线或系统总线。默认连接当前用户的会话总线。

#### `riwo::msgbus::dbus::config::max_payload_bytes` <a name="msgbus-field-dbus-config-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.dbus-config-max-payload-bytes -->

限制 D-Bus 传输接受的载荷大小。实现拒绝零值和超过 4 MiB 的值。

#### `riwo::msgbus::dbus::config::poll_interval` <a name="msgbus-field-dbus-config-poll-interval"></a>

<!-- signature:riwo.msgbus.field.dbus-config-poll-interval -->

设置总线轮询间隔。该值必须大于零且不超过一秒。

### `riwo::msgbus::capabilities` <a name="riwo-msgbus-capabilities"></a>

这些值由后端启动后返回，用于描述该后端能够提供的能力。它们不会把尽力投递后端升级为可靠传输。

#### `riwo::msgbus::capabilities::reliable_delivery` <a name="msgbus-field-capabilities-reliable-delivery"></a>

<!-- signature:riwo.msgbus.field.capabilities-reliable-delivery -->

表示后端是否支持可靠投递。后端启动后应先读取该值，再决定是否请求可靠发布。

#### `riwo::msgbus::capabilities::max_payload_bytes` <a name="msgbus-field-capabilities-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.capabilities-max-payload-bytes -->

存在时给出后端载荷上限。optional 为空表示后端没有在此报告固定上限。

#### `riwo::msgbus::capabilities::wildcard_subscriptions` <a name="msgbus-field-capabilities-wildcard-subscriptions"></a>

<!-- signature:riwo.msgbus.field.capabilities-wildcard-subscriptions -->

表示后端是否接受特殊的域级通配订阅 `*` 和 `#`。

### `riwo::msgbus::backend_context` <a name="riwo-msgbus-backend-context"></a>

域在启动后端时将此 context 交给后端。直到 `async_close()` 完成前，都应将回调和执行器视为仍在使用。

#### `riwo::msgbus::backend_context::exec` <a name="msgbus-field-backend-context-exec"></a>

<!-- signature:riwo.msgbus.field.backend-context-exec -->

后端启动、完成、消息投递和诊断使用的串行执行器。仍有工作待处理时，应保持对应执行上下文运行。

#### `riwo::msgbus::backend_context::domain` <a name="msgbus-field-backend-context-domain"></a>

<!-- signature:riwo.msgbus.field.backend-context-domain -->

此后端实例服务的域名。一个后端实例只属于一个域。

#### `riwo::msgbus::backend_context::deliver` <a name="msgbus-field-backend-context-deliver"></a>

<!-- signature:riwo.msgbus.field.backend-context-deliver -->

后端收到消息时调用此处理器。回调按值接收消息，并通过 `sys_expected<void>` 报告投递失败。

#### `riwo::msgbus::backend_context::report` <a name="msgbus-field-backend-context-report"></a>

<!-- signature:riwo.msgbus.field.backend-context-report -->

报告后端诊断信息，包括错误以及可选地址和消息标识符。应在给定的串行执行器上调用。

### `riwo::msgbus::shm::config` <a name="riwo-msgbus-shm-config"></a>

共享内存仅适用于同一主机上的兼容进程。配置校验会检查槽位数和载荷能否放入 64 MiB 映射。投递为尽力模式，因此读取过慢时可能错过被覆盖的环形缓冲区条目。

#### `riwo::msgbus::shm::config::max_payload_bytes` <a name="msgbus-field-shm-config-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.shm-config-max-payload-bytes -->

设置共享内存队列槽位可存储的最大载荷。该值必须大于零且不超过 64 MiB。

#### `riwo::msgbus::shm::config::queue_messages` <a name="msgbus-field-shm-config-queue-messages"></a>

<!-- signature:riwo.msgbus.field.shm-config-queue-messages -->

设置环形缓冲区槽位数。该值必须是 2 的幂，并且与载荷和元数据一起能放入 64 MiB 映射区域。

#### `riwo::msgbus::shm::config::poll_interval` <a name="msgbus-field-shm-config-poll-interval"></a>

<!-- signature:riwo.msgbus.field.shm-config-poll-interval -->

设置接收端检查共享映射的间隔。该值必须大于零且不超过一秒。

### `riwo::msgbus::udp::config` <a name="riwo-msgbus-udp-config"></a>

UDP 多播采用尽力投递，并将较大消息拆成受限数据报。启动时会拒绝无效多播设置以及为零的资源/速率限制。超时或达到资源上限的不完整重组消息会被丢弃。

#### `riwo::msgbus::udp::config::port` <a name="msgbus-field-udp-config-port"></a>

<!-- signature:riwo.msgbus.field.udp-config-port -->

设置发布者和订阅者共同使用的 UDP 端口。零值无效。

#### `riwo::msgbus::udp::config::interface` <a name="msgbus-field-udp-config-interface"></a>

<!-- signature:riwo.msgbus.field.udp-config-interface -->

可选地指定用于多播的本地 IPv4 接口。为空时由操作系统选择接口。

#### `riwo::msgbus::udp::config::multicast_loopback` <a name="msgbus-field-udp-config-multicast-loopback"></a>

<!-- signature:riwo.msgbus.field.udp-config-multicast-loopback -->

控制本机发送的多播数据报是否回送给本机接收端。

#### `riwo::msgbus::udp::config::multicast_hops` <a name="msgbus-field-udp-config-multicast-hops"></a>

<!-- signature:riwo.msgbus.field.udp-config-multicast-hops -->

设置 IPv4 多播 TTL。超过 255 的值会被拒绝。默认值将流量限制在本地网络。

#### `riwo::msgbus::udp::config::datagram_bytes` <a name="msgbus-field-udp-config-datagram-bytes"></a>

<!-- signature:riwo.msgbus.field.udp-config-datagram-bytes -->

设置线协议使用的最大 UDP 数据报大小。该值必须大于协议头加两字节，并且不能超过传输层限制。

#### `riwo::msgbus::udp::config::max_payload_bytes` <a name="msgbus-field-udp-config-max-payload-bytes"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-payload-bytes -->

限制单条消息分片前的载荷大小。该值必须能由协议的 32 位载荷长度表示。

#### `riwo::msgbus::udp::config::max_pending_publishes` <a name="msgbus-field-udp-config-max-pending-publishes"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-pending-publishes -->

限制等待确认时保留的并发发布状态数量。该值必须大于零。

#### `riwo::msgbus::udp::config::max_reassemblies` <a name="msgbus-field-udp-config-max-reassemblies"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-reassemblies -->

限制同时保留的不完整分片消息数量。该值必须大于零。

#### `riwo::msgbus::udp::config::max_reassembly_bytes` <a name="msgbus-field-udp-config-max-reassembly-bytes"></a>

<!-- signature:riwo.msgbus.field.udp-config-max-reassembly-bytes -->

限制不完整分片消息占用的内存。该值必须大于零。

#### `riwo::msgbus::udp::config::receive_datagrams_per_second` <a name="msgbus-field-udp-config-receive-datagrams-per-second"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-datagrams-per-second -->

设置每秒数据报的持续接收速率上限。该值必须大于零。

#### `riwo::msgbus::udp::config::receive_datagram_burst` <a name="msgbus-field-udp-config-receive-datagram-burst"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-datagram-burst -->

设置高于持续速率的临时数据报突发额度。该值必须大于零。

#### `riwo::msgbus::udp::config::receive_bytes_per_second` <a name="msgbus-field-udp-config-receive-bytes-per-second"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-bytes-per-second -->

设置每秒字节数的持续接收速率上限。该值必须大于零。

#### `riwo::msgbus::udp::config::receive_byte_burst` <a name="msgbus-field-udp-config-receive-byte-burst"></a>

<!-- signature:riwo.msgbus.field.udp-config-receive-byte-burst -->

设置临时字节突发额度。该值必须不小于 `datagram_bytes`。

#### `riwo::msgbus::udp::config::multicast_group` <a name="msgbus-field-udp-config-multicast-group"></a>

<!-- signature:riwo.msgbus.field.udp-config-multicast-group -->

选择 IPv4 多播组。地址必须属于多播范围。默认值为 `239.255.71.83`。

#### `riwo::msgbus::udp::config::reassembly_timeout` <a name="msgbus-field-udp-config-reassembly-timeout"></a>

<!-- signature:riwo.msgbus.field.udp-config-reassembly-timeout -->

设置不完整消息在重组表中的保留时间。超时的部分消息会被丢弃。该值必须大于零。

### `riwo::msgbus::address` <a name="riwo-msgbus-address"></a>

地址是自有值。跨域区分主题时需同时使用两个字符串；比较操作覆盖完整的 domain/topic 对。

#### `riwo::msgbus::address::domain` <a name="msgbus-field-address-domain"></a>

<!-- signature:riwo.msgbus.field.address-domain -->

表示拥有该主题的消息总线域名。该字段以自有字符串保存。

#### `riwo::msgbus::address::topic` <a name="msgbus-field-address-topic"></a>

<!-- signature:riwo.msgbus.field.address-topic -->

表示域内主题名。该字段以自有字符串保存，并参与完整地址比较。

### `riwo::msgbus::publish_receipt` <a name="riwo-msgbus-publish-receipt"></a>

回执用于区分传输层接受和匹配的本地订阅入队。它不表示应用回调已经完成消息处理。

#### `riwo::msgbus::publish_receipt::id` <a name="msgbus-field-publish-receipt-id"></a>

<!-- signature:riwo.msgbus.field.publish-receipt-id -->

标识已发布的消息。可用它将回执与诊断信息或后续处理关联起来。

#### `riwo::msgbus::publish_receipt::confirmed` <a name="msgbus-field-publish-receipt-confirmed"></a>

<!-- signature:riwo.msgbus.field.publish-receipt-confirmed -->

表示后端确认的级别。`backend_accepted` 表示传输层接受了发布，`subscribers_enqueued` 表示匹配的订阅队列已接收消息。

### `riwo::msgbus::message` <a name="riwo-msgbus-message"></a>

源地址和标识符是自有元数据。只要底层载荷存储的所有者仍然存活，就可以通过 `bytes()` 或 `text()` 查看载荷。

#### `riwo::msgbus::message::source` <a name="msgbus-field-message-source"></a>

<!-- signature:riwo.msgbus.field.message-source -->

保存源域和源主题。消息对象拥有此地址。

#### `riwo::msgbus::message::id` <a name="msgbus-field-message-id"></a>

<!-- signature:riwo.msgbus.field.message-id -->

保存此消息的稳定标识符，发布回执会返回相同标识符。

### `riwo::msgbus::diagnostic_event` <a name="riwo-msgbus-diagnostic-event"></a>

错误不对应单次发布或订阅时，诊断事件可以不包含地址或消息 ID。

#### `riwo::msgbus::diagnostic_event::address` <a name="msgbus-field-diagnostic-event-address"></a>

<!-- signature:riwo.msgbus.field.diagnostic-event-address -->

当诊断关联到特定域和主题时，提供受影响的地址。

#### `riwo::msgbus::diagnostic_event::id` <a name="msgbus-field-diagnostic-event-id"></a>

<!-- signature:riwo.msgbus.field.diagnostic-event-id -->

存在受影响的消息标识符时提供该标识符。

#### `riwo::msgbus::diagnostic_event::error` <a name="msgbus-field-diagnostic-event-error"></a>

<!-- signature:riwo.msgbus.field.diagnostic-event-error -->

包含描述诊断情况的系统错误码。

### `riwo::msgbus::domain_options` <a name="riwo-msgbus-domain-options"></a>

回调会移动到 domain 状态中，用于接收异步操作产生的诊断事件。

#### `riwo::msgbus::domain_options::on_diagnostic` <a name="msgbus-field-domain-options-on-diagnostic"></a>

<!-- signature:riwo.msgbus.field.domain-options-on-diagnostic -->

接收后端、队列和回调的异步诊断。回调属于域的工作流程，不应阻塞其执行器。

### `riwo::msgbus::publisher_options` <a name="riwo-msgbus-publisher-options"></a>

打开 publisher 时选择可靠性模式。发布时后端可能拒绝不支持的模式。

#### `riwo::msgbus::publisher_options::delivery` <a name="msgbus-field-publisher-options-delivery"></a>

<!-- signature:riwo.msgbus.field.publisher-options-delivery -->

设置此发布者请求的发布可靠性。默认是尽力投递；后端可能拒绝不支持的模式。

### `riwo::msgbus::publish_options` <a name="riwo-msgbus-publish-options"></a>

截止时间是基于 `steady_clock` 的绝对时间，因此系统墙上时钟调整不会延长或缩短操作。

#### `riwo::msgbus::publish_options::deadline` <a name="msgbus-field-publish-options-deadline"></a>

<!-- signature:riwo.msgbus.field.publish-options-deadline -->

设置 steady clock 上的可选绝对截止时间。为空表示没有截止时间。过期工作以超时错误完成。

### `riwo::msgbus::subscribe_options` <a name="riwo-msgbus-subscribe-options"></a>

回调队列同时受消息数量和载荷字节数限制。任一上限达到时，新到消息都会被丢弃并报告诊断。

#### `riwo::msgbus::subscribe_options::executor` <a name="msgbus-field-subscribe-options-executor"></a>

<!-- signature:riwo.msgbus.field.subscribe-options-executor -->

可选地指定订阅回调的执行器。为空时使用域执行器。

#### `riwo::msgbus::subscribe_options::queue_messages` <a name="msgbus-field-subscribe-options-queue-messages"></a>

<!-- signature:riwo.msgbus.field.subscribe-options-queue-messages -->

限制此订阅的排队消息数。队列已满时会通过诊断报告 `queue_full` 并丢弃新到消息。

#### `riwo::msgbus::subscribe_options::queue_bytes` <a name="msgbus-field-subscribe-options-queue-bytes"></a>

<!-- signature:riwo.msgbus.field.subscribe-options-queue-bytes -->

限制排队载荷的总字节数。入队前会同时检查消息数量和字节数量。

### `riwo::msgbus::topic_state::apply_report` <a name="riwo-msgbus-topic-state-apply-report"></a>

驱动会将观测到的设备结果与期望状态分开报告。旧 revision 的报告仍可能更新观测到的实际值。

#### `riwo::msgbus::topic_state::apply_report::status` <a name="msgbus-field-topic-state-apply-report-status"></a>

<!-- signature:riwo.msgbus.field.topic-state-apply-report-status -->

报告请求的设备状态应用情况，可为待处理、已应用、失败或未知。已应用报告必须包含观测到的实际值。

#### `riwo::msgbus::topic_state::apply_report::actual` <a name="msgbus-field-topic-state-apply-report-actual"></a>

<!-- signature:riwo.msgbus.field.topic-state-apply-report-actual -->

包含驱动实际观测到的设备值。没有可用观测时保持为空。

#### `riwo::msgbus::topic_state::apply_report::reason` <a name="msgbus-field-topic-state-apply-report-reason"></a>

<!-- signature:riwo.msgbus.field.topic-state-apply-report-reason -->

保存应用失败或其他需要说明的结果诊断信息。

### `riwo::msgbus::topic_state::authority_options` <a name="riwo-msgbus-topic-state-authority-options"></a>

authority 拥有规范期望状态，并串行执行设备应用。存储和回调必须覆盖 `open()` 启动的工作，并在 `close()` 完成前保持有效。

#### `riwo::msgbus::topic_state::authority_options::store` <a name="msgbus-field-topic-state-authority-options-store"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-store -->

共享 authority 使用的持久化存储。为空时，`open()` 会创建新的内存存储。

#### `riwo::msgbus::topic_state::authority_options::initial_value` <a name="msgbus-field-topic-state-authority-options-initial-value"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-initial-value -->

创建新的 authority 记录时提供初始期望配置。

#### `riwo::msgbus::topic_state::authority_options::transport` <a name="msgbus-field-topic-state-authority-options-transport"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-transport -->

配置 topic state 消息前缀、载荷上限、订阅队列和诊断回调。

#### `riwo::msgbus::topic_state::authority_options::max_replicas` <a name="msgbus-field-topic-state-authority-options-max-replicas"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-max-replicas -->

限制 authority 跟踪的 replica 标识数量。默认值为 64。

#### `riwo::msgbus::topic_state::authority_options::restore_from` <a name="msgbus-field-topic-state-authority-options-restore-from"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-restore-from -->

指定受控迁移或恢复时使用的旧 binding。旧 authority 必须已被隔离，新 generation 必须更高。

#### `riwo::msgbus::topic_state::authority_options::can_write` <a name="msgbus-field-topic-state-authority-options-can-write"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-can-write -->

可选地授权传入的 writer 标识。返回 false 会拒绝该 writer 的状态修改。

#### `riwo::msgbus::topic_state::authority_options::validate` <a name="msgbus-field-topic-state-authority-options-validate"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-validate -->

可选地在接受值之前校验序列化字节。返回错误码即可拒绝该值。

#### `riwo::msgbus::topic_state::authority_options::apply` <a name="msgbus-field-topic-state-authority-options-apply"></a>

<!-- signature:riwo.msgbus.field.topic-state-authority-options-apply -->

为每个已接受的配置运行设备适配器。它可以返回 awaitable，在 authority 的设备序列上串行执行，并会使排队操作及 close 等待其完成。

### `riwo::msgbus::topic_state::view` <a name="riwo-msgbus-topic-state-view"></a>

这是 replica 状态快照。应将其作为一个一致值读取，并在提交前检查 `sync`、`has_draft` 和 `needs_review`。

#### `riwo::msgbus::topic_state::view::confirmed` <a name="msgbus-field-topic-state-view-confirmed"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-confirmed -->

包含 replica 收到的最新权威快照（如果已有）。

#### `riwo::msgbus::topic_state::view::value` <a name="msgbus-field-topic-state-view-value"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-value -->

包含 replica 当前可编辑的值，其中可能包括尚未提交的本地草稿。

#### `riwo::msgbus::topic_state::view::draft_base` <a name="msgbus-field-topic-state-view-draft-base"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-draft-base -->

记录当前本地草稿所基于的权威版本。

#### `riwo::msgbus::topic_state::view::pending_operation` <a name="msgbus-field-topic-state-view-pending-operation"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-pending-operation -->

标识正在等待权威结果的本地提交操作。

#### `riwo::msgbus::topic_state::view::last_verified` <a name="msgbus-field-topic-state-view-last-verified"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-last-verified -->

记录最近一次成功验证 authority 的 steady clock 时间。

#### `riwo::msgbus::topic_state::view::sync` <a name="msgbus-field-topic-state-view-sync"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-sync -->

表示同步仍在初始化、当前已验证或当前未验证。

#### `riwo::msgbus::topic_state::view::has_draft` <a name="msgbus-field-topic-state-view-has-draft"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-has-draft -->

表示可编辑值与已确认的 authority 状态不同。

#### `riwo::msgbus::topic_state::view::needs_review` <a name="msgbus-field-topic-state-view-needs-review"></a>

<!-- signature:riwo.msgbus.field.topic-state-view-needs-review -->

表示草稿在冲突或 authority 更新后必须先审核，才能再次提交。

### `riwo::msgbus::topic_state::replica_options` <a name="riwo-msgbus-topic-state-replica-options"></a>

replica 定时参数控制状态轮询、新鲜度验证、请求超时和重试退避。间隔无效或彼此矛盾时，`open()` 会失败。

#### `riwo::msgbus::topic_state::replica_options::store` <a name="msgbus-field-topic-state-replica-options-store"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-store -->

共享此 replica 使用的持久化存储。为空时，`open()` 会创建新的内存存储。

#### `riwo::msgbus::topic_state::replica_options::replica_id` <a name="msgbus-field-topic-state-replica-options-replica-id"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-replica-id -->

提供稳定标识，供 authority 执行授权并跟踪 replica 数量限制。

#### `riwo::msgbus::topic_state::replica_options::transport` <a name="msgbus-field-topic-state-replica-options-transport"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-transport -->

配置消息前缀、载荷上限、订阅队列和传输诊断。

#### `riwo::msgbus::topic_state::replica_options::poll_interval` <a name="msgbus-field-topic-state-replica-options-poll-interval"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-poll-interval -->

设置 replica 轮询 authority 当前状态的频率。该值必须大于零。

#### `riwo::msgbus::topic_state::replica_options::verification_window` <a name="msgbus-field-topic-state-replica-options-verification-window"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-verification-window -->

成功同步后，在此时间段内保持已验证状态。该值必须不小于轮询间隔。

#### `riwo::msgbus::topic_state::replica_options::request_timeout` <a name="msgbus-field-topic-state-replica-options-request-timeout"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-request-timeout -->

设置一轮状态请求的期限。该值必须大于零。

#### `riwo::msgbus::topic_state::replica_options::retry_initial` <a name="msgbus-field-topic-state-replica-options-retry-initial"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-retry-initial -->

设置失败请求首次重试前的延迟。该值必须大于零。

#### `riwo::msgbus::topic_state::replica_options::retry_max` <a name="msgbus-field-topic-state-replica-options-retry-max"></a>

<!-- signature:riwo.msgbus.field.topic-state-replica-options-retry-max -->

限制指数退避重试延迟的最大值。该值必须不小于 `retry_initial`。

### `riwo::msgbus::topic_state::binding` <a name="riwo-msgbus-topic-state-binding"></a>

binding 是 topic state 的持久身份。受控接管时增加 `generation` 可以隔离较早的 authority 实例。

#### `riwo::msgbus::topic_state::binding::topic` <a name="msgbus-field-topic-state-binding-topic"></a>

<!-- signature:riwo.msgbus.field.topic-state-binding-topic -->

指定其状态由 authority 管理的主题。

#### `riwo::msgbus::topic_state::binding::authority_id` <a name="msgbus-field-topic-state-binding-authority-id"></a>

<!-- signature:riwo.msgbus.field.topic-state-binding-authority-id -->

选择 authority 标识。为空时选择该主题的默认 authority。

#### `riwo::msgbus::topic_state::binding::generation` <a name="msgbus-field-topic-state-binding-generation"></a>

<!-- signature:riwo.msgbus.field.topic-state-binding-generation -->

用于隔离旧 authority 实例。替换 authority 时必须使用更大的 generation。

### `riwo::msgbus::topic_state::version` <a name="riwo-msgbus-topic-state-version"></a>

版本先比较 authority generation，再比较配置 revision。仅状态报告可以推进 `state_seq` 而不改变此版本。

#### `riwo::msgbus::topic_state::version::generation` <a name="msgbus-field-topic-state-version-generation"></a>

<!-- signature:riwo.msgbus.field.topic-state-version-generation -->

标识生成该版本的 authority generation。

#### `riwo::msgbus::topic_state::version::revision` <a name="msgbus-field-topic-state-version-revision"></a>

<!-- signature:riwo.msgbus.field.topic-state-version-revision -->

标识该 generation 内的配置 revision。

### `riwo::msgbus::topic_state::snapshot` <a name="riwo-msgbus-topic-state-snapshot"></a>

快照是 authority 发布的记录。`config_revision` 跟踪期望配置修改，`state_seq` 跟踪每次状态发布，`applied_revision` 将设备观测结果关联到已应用的期望配置。

#### `riwo::msgbus::topic_state::snapshot::domain` <a name="msgbus-field-topic-state-snapshot-domain"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-domain -->

表示承载权威状态的消息总线域名。

#### `riwo::msgbus::topic_state::snapshot::binding` <a name="msgbus-field-topic-state-snapshot-binding"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-binding -->

标识此快照对应的主题、authority 和 generation。

#### `riwo::msgbus::topic_state::snapshot::config_revision` <a name="msgbus-field-topic-state-snapshot-config-revision"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-config-revision -->

在 binding generation 内为期望配置变更排序。

#### `riwo::msgbus::topic_state::snapshot::state_seq` <a name="msgbus-field-topic-state-snapshot-state-seq"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-state-seq -->

为所有已发布状态变化排序，包括不改变配置 revision 的设备报告。

#### `riwo::msgbus::topic_state::snapshot::desired` <a name="msgbus-field-topic-state-snapshot-desired"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-desired -->

包含 authority 所有者请求的配置。

#### `riwo::msgbus::topic_state::snapshot::actual` <a name="msgbus-field-topic-state-snapshot-actual"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-actual -->

包含设备上观测到的可选实际配置。

#### `riwo::msgbus::topic_state::snapshot::applied_revision` <a name="msgbus-field-topic-state-snapshot-applied-revision"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-applied-revision -->

标识设备已报告应用的期望 revision。

#### `riwo::msgbus::topic_state::snapshot::apply_status` <a name="msgbus-field-topic-state-snapshot-apply-status"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-apply-status -->

报告当前期望 revision 的设备应用状态。

#### `riwo::msgbus::topic_state::snapshot::reason` <a name="msgbus-field-topic-state-snapshot-reason"></a>

<!-- signature:riwo.msgbus.field.topic-state-snapshot-reason -->

保存与当前设备应用状态相关的诊断原因。

### `riwo::msgbus::topic_state::commit_result` <a name="riwo-msgbus-topic-state-commit-result"></a>

应先检查 `status`。冲突或 generation 不匹配时，结果可能附带当前 authority 快照，供 replica 刷新或 rebase。

#### `riwo::msgbus::topic_state::commit_result::status` <a name="msgbus-field-topic-state-commit-result-status"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-status -->

分类提交结果，包括冲突、校验拒绝、过期 generation 和不可用 authority。

#### `riwo::msgbus::topic_state::commit_result::operation` <a name="msgbus-field-topic-state-commit-result-operation"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-operation -->

返回操作标识符，使客户端能将响应与待处理提交对应起来。

#### `riwo::msgbus::topic_state::commit_result::version` <a name="msgbus-field-topic-state-commit-result-version"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-version -->

报告与此结果相关的 authority 版本。

#### `riwo::msgbus::topic_state::commit_result::reason` <a name="msgbus-field-topic-state-commit-result-reason"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-reason -->

当 authority 提供原因时，说明操作被拒绝或无法完成的原因。

#### `riwo::msgbus::topic_state::commit_result::snapshot` <a name="msgbus-field-topic-state-commit-result-snapshot"></a>

<!-- signature:riwo.msgbus.field.topic-state-commit-result-snapshot -->

可选地返回权威快照，以便在冲突后检查状态或执行 rebase。

### `riwo::msgbus::topic_state::transport_options` <a name="riwo-msgbus-topic-state-transport-options"></a>

这些设置会复制到 topic-state session，并应用于消息传输和订阅。

#### `riwo::msgbus::topic_state::transport_options::prefix` <a name="msgbus-field-topic-state-transport-options-prefix"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-prefix -->

为 topic-state 协议主题添加前缀。同一域承载多个状态协议时可使用不同前缀。

#### `riwo::msgbus::topic_state::transport_options::max_value_bytes` <a name="msgbus-field-topic-state-transport-options-max-value-bytes"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-max-value-bytes -->

限制单个序列化状态值的大小。超过该上限的值会在传输前被拒绝。

#### `riwo::msgbus::topic_state::transport_options::subscription` <a name="msgbus-field-topic-state-transport-options-subscription"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-subscription -->

设置接收协议消息时使用的执行器和有界队列。

#### `riwo::msgbus::topic_state::transport_options::on_diagnostic` <a name="msgbus-field-topic-state-transport-options-on-diagnostic"></a>

<!-- signature:riwo.msgbus.field.topic-state-transport-options-on-diagnostic -->

接收与 topic-state 通信有关的传输和协议错误。

## 行为与使用 <a name="behavior"></a>

这些字段的使用入口见对应值类型页面。后端配置会在后端启动时校验。domain 和订阅选项在句柄打开时生效。topic-state authority 与 replica 选项会复制到 session，之后定时器、回调、存储和传输工作遵循所属对象的执行器及关闭顺序。提供的回调及其引用的设备状态应保持有效，直到所属对象的 close 操作完成。

## 错误与限制 <a name="errors"></a>

无效的 UDP、共享内存或 D-Bus 设置会在后端启动时以 `invalid_configuration` 报告。UDP 采用尽力投递，不完整重组可能在超时或达到资源上限时被丢弃。共享内存读取端可能错过被有界环形缓冲区覆盖的条目。订阅队列溢出会报告 `queue_full` 并丢弃新到消息。topic-state 的 `open()` 会校验存储、binding 和时间限制；提交失败通过 `commit_result::status` 以及可选原因或快照说明。

## 相关文档 <a name="related"></a>

- [后端](backends-api.md)
- [消息值与发布回执](messaging-api.md)
- [选项、回调与错误](options-callback-errors-api.md)
- [Topic state 类型与存储](topic-state-types-store-api.md)
- [Topic state authority](topic-state-authority-api.md)
- [Topic state replica](topic-state-replica-api.md)
