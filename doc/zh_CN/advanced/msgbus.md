# 消息投递与 Topic 状态

[进阶手册](README.md) · [English](../../en/advanced/msgbus.md)

Msgbus 按域和 Topic 投递字节消息。每个域独占一个后端，Topic 状态层以普通端点为基础增加值复制和提交确认。进程内用共享的 local 域，跨进程可选 UDP、共享内存或 D-Bus。 [模块入口](../../../riwo/msgbus.h) · [设计](../detail/msgbus.md)

## 打开域后绑定端点

1. 用持续运转的 Asio 上下文或执行器构造 `participant`，省略调度器时使用 `riwo::get_executor()`。省略名称使用进程默认值，初始为 `default`。`set_default_domain` 影响后续未命名的构造以及简化接口查找。无效名称或执行器在构造时报错。
2. 在首次 `open` 前选择后端。内置工厂为每个域创建独立 local 后端。`set_default_backend(factory)` 修改随后构造的域所保存的工厂。`participant.set_backend` 则将显式后端交给单个域。空工厂和空后端会被拒绝，应检查设置结果。工厂抛异常或返回空对象时，打开报告 `backend_unavailable`。
3. 等待 `open` 完成。并发打开共享启动结果。失败或关闭后可构造新域。启动完成前打开端点报告 `not_connected`。
4. 绑定发布者并注册订阅。可借用 `participant.domain()` 或直接持有域，用端点的 `open` 独立绑定。对已打开端点再次打开会得到 `already_open`，关闭后可重新绑定。移动转移端点状态及收尾责任，已经取得域状态的延迟操作仍使用该状态。

默认别名采用 `asio::any_io_executor`，有效的域端点返回类型擦除后的 strand。需要具体执行器时，各 `basic_*` 句柄使用匹配的执行器类型，后端操作仍由域 strand 执行。 [Participant](../../../riwo/msgbus/participant.h) · [域](../../../riwo/msgbus/domain.h) · [启动实现](../detail/msgbus.md#域启动操作完成与取消)

## 选择地址、载荷和投递级别

域名为 1 至 128 字节，允许小写 ASCII 字母、数字、点、下划线和连字符。Topic 最长 1024 字节，由斜杠分隔的非空段组成，段内额外允许大写字母。发布用具体 Topic，精确订阅匹配完整 Topic。后端支持时，`*` 或 `#` 作为整个订阅键选择当前域的所有 Topic。`participant.subscribe` 省略 Topic 时用 `*`，显式传空字符串会失败。

需要进程级名称路由时，可用 `set_domain` 和自由函数。注册表保存弱引用，应用仍负责打开、持有和关闭域。地址域名为空时选择当前默认域，整个订阅地址省略时选择该域全部 Topic。不再使用注册时调用 `unset_domain`。 [简化接口示例](../../../examples/msgbus/simple.cpp)

收到的消息携带 `message::source`、消息 ID 和共享的不可变字节。发布操作接管可移动的字符串或字节向量，也会在调用返回前复制支持的借用输入，延迟发起同样适用。`text()` 和 `bytes()` 返回视图，保留消息副本或有所有权的 payload，才能继续使用这些视图。包含零字节时传带长度的字符串或字节缓冲区，各端约定字符编码和二进制布局。Core codec 可直接产生用于发布的字节。

| 配置 | 成功与容量 |
| --- | --- |
| Local 尽力投递 | 尝试入队后返回 `backend_accepted`。没有订阅者也可成功。单个队列满时只影响该队列。 |
| Local 可靠投递 | 所有接收队列均入队后返回 `subscribers_enqueued`。`no_subscribers` 或 `queue_full` 表示整组入队失败。 |
| UDP 尽力投递 | `backend_accepted` 确认本地套接字发送，远端仍可能丢包、重复和乱序。两端使用相同的多播组、端口和域名，并选择合适的网卡。 |
| UDP 可靠投递 | 打开发布者时报告 `qos_not_supported`，需要时由业务建立回执。 |
| 自定义后端 | 根据 capabilities 检查载荷上限、全域订阅及可靠级别。UDP 还会拒绝超出单报文预算的地址元数据。 |

每个订阅默认最多 256 条待处理消息及 4 MiB，开始处理消息时释放相应容量。通过 `dropped_messages()` 和 `domain_options::on_diagnostic` 观察丢弃及回调错误。可靠发布默认从实际发起起算五秒截止时间，使用 steady clock。超时或取消可和在途发送发生竞争，业务处理结果需要独立确认。

[Local 与 UDP 示例](../../../examples/msgbus/backends.cpp) · [UDP 配置](../../../riwo/msgbus/backend/udp.h) · [队列实现](../detail/msgbus.md#发布路径与订阅队列)

## 同机跨进程后端

引入 `<riwo/msgbus/backend/shm.h>`，在两端打开 participant 前调用 `participant.set_backend(riwo::msgbus::shm::make_backend()).value()`。两端使用相同域名、`queue_messages` 和 `max_payload_bytes`。Windows 进程在同一会话内使用命名映射。Unix（含 macOS）进程以相同有效用户运行，并使用相同的临时目录。Unix 的映射文件位于该目录，名为 `riwo-msgbus-shm-v1-<uid>-<domain>`。变更队列配置时，先关闭该域的所有进程，再删除旧映射文件。

共享内存默认保留最近 16 条消息，单条载荷上限为 1 MiB。接收进程开始订阅时从当前写入位置继续读取。环形缓冲区覆盖未读消息时，接收域通过 `on_diagnostic` 报告 `queue_full`。

使用 D-Bus 时引入 `<riwo/msgbus/backend/dbus.h>`，并选择 `riwo::msgbus::dbus::make_backend()`。两端使用相同域名并连接同一会话总线，或通过 `dbus::config::bus` 选择系统总线。系统总线需要允许相应信号的策略。CMake 的 `RIWO_MSGBUS_DBUS_SUPPORT` 默认为 `AUTO`，在有 `dbus-1` 开发包的受支持 Unix 平台上启用。也可设为 `ON` 强制检查依赖，或设为 `OFF`。用 `dbus::available()` 检查编译支持，未启用时工厂返回空指针。域打开时还会检查总线是否可用。

两个后端都支持精确订阅及 `*`、`#` 全域订阅，发布成功返回 `backend_accepted`。需要确认远端处理完成时，由应用发送回执。 [共享内存配置](../../../riwo/msgbus/backend/shm.h) · [D-Bus 配置](../../../riwo/msgbus/backend/dbus.h)

## 将可丢失的采样转成可靠的本地告警

~~~mermaid
flowchart LR
    Sensor["telemetry 域的传感器"] -->|尽力投递采样| Gateway["网关"]
    Gateway -->|可靠本地告警| Panel["control 域的面板"]
~~~

1. 运行 `backends local`，在单进程观察完整流程。面板应依次显示 `raised` 和 `cleared`。网关只在读数跨过阈值时发布告警。
2. 运行 `backends udp`，遥测改由两个组播 participant 传送，控制域仍使用本地后端。示例运行时选择端口，组播跳数为零。部署时明确约定 `udp::config.multicast_group`、`port` 和域名，多网卡主机还应选择 `interface`。按实际流量配置待发布量、重组量和数据报容量。
3. 先等订阅注册完成，再发送第一条可靠告警。`reliability::reliable` 发布在目标缺席时可能返回 `no_subscribers`，接收队列容量不足时可能返回 `queue_full`。需要重试时，以应用时限为限控制次数。如果发送方需要知道告警何时处理完毕，由应用设计确认消息。

[后端示例](../../../examples/msgbus/backends.cpp) · [网关实现](../../../examples/msgbus/backends/gateway.cpp) · [UDP 选项](../../../riwo/msgbus/backend/udp.h)

## 完成与关闭边界

| 操作 | 完成时点 |
| --- | --- |
| Participant 或域的 `open(token)` | 后端启动完成。 |
| `publisher(topic, options)` 或 `publisher.open(domain, ...)` | 同步校验和绑定完成，需要检查 expected 结果。 |
| 使用默认 detached 的 `subscribe(...)` | 返回句柄，注册可能仍在途中。 |
| 传结果 token 的 `subscribe(..., token)` 或 `wait_registered` | 交付注册结果。注册一成功就可能收到消息，发起前须准备好回调所用状态。 |
| `publish(..., token)` | 达到约定的投递级别，或返回错误。 |
| `close(token)` | 对象负责的操作及资源完成收尾。订阅和域还会等有关在途回调退出。 |

多数 token 操作默认同步，同步等待期间需要有其他线程驱动执行器。在域 strand 中同步调用需要等待的操作会报告 `operation_would_block`，此时可使用协程或回调。每个订阅一次运行一个普通或协程回调，可显式指定回调执行器。回调派生的新任务需要保留自身引用的数据直到完成。

取消启动或注册等待后，共享的启动和注册操作仍可继续。发布在途取消会传递到后端。`subscription.cancel` 发起撤销并清空待处理消息，`detach` 允许句柄销毁后保留订阅直到域关闭。发布者和域的 `shutdown` 发起清理。需要确认清理时，在停止总线和回调执行器前等待 `close`。要求处理完已排队的业务消息时，在关闭前先由业务确认排空。

[回调适配](../../../riwo/msgbus/callback_handler.h) · [执行器收尾](io-model.md) · [本地示例](../../../examples/msgbus/local.cpp)

## 提交副本状态

每个 Topic 和代次有一处权威端。须共同校验及应用的字段放在同一个值里。通过已打开 participant 的 `authority_state` 和 `replica_state` 创建端点，也可直接绑定相容的域。空权威端 ID 选择 `default`，代次默认 1。各副本使用独立且稳定的 ID。需要跨重启保存记录时，为每份记录分配独立的持久化路径。默认存储随打开会话存活。

~~~mermaid
sequenceDiagram
    participant R as 副本
    participant A as 权威端
    participant D as 应用回调
    R->>A: 提交草稿和基准版本
    A-->>R: 确认提交版本
    A->>D: 向设备应用该版本
    D-->>A: 报告实值或失败
    A-->>R: 投递更新后的快照
~~~

| 副本接口 | 调用方可依赖的行为 |
| --- | --- |
| `open`、`refresh`、`snapshot` | 打开建立通信端点，刷新向权威端核对，快照读取缓存视图及其核对状态。 |
| `set`、`get`、`rollback` | 草稿立即可读。撤销丢弃草稿，显示在途提交值或已确认值。 |
| `commit`、`resolve_commit`、`rebase` | 提交冻结草稿和基准版本，核对操作取得原请求结果，重建基准时显式选择当前版本。 |
| `on_changed`、`wait_changed`、`on_snapshot` | 观察可见值或完整视图。快照观察先交付初始视图，每类回调独立有序交付，可替换或解绑。 |
| `wait_applied(version)` | 等副本观察到指定配置版本的设备应用结果。按设备行为设置等待预算。 |

运行 `topic_state local`。面板 A 与面板 B 基于同一已确认版本开始编辑。A 提交 45%，B 收到新的已确认视图并保留自己的 60% 草稿。B 第一次提交冲突，选择当前版本重建基准后再次提交 60%。晚加入面板也能读取这个值。 [运行说明及 UDP 角色](../../../examples/README.md#msgbus) · [本地驱动程序](../../../examples/msgbus/topic_state/operator.cpp)

区分已提交和已应用。`committed` 表示权威记录已提交，设备结果由权威端的 apply 回调或 `report` 单独更新。`conflict` 时保留草稿并查看返回的快照，由调用方决定合并与重建基准。`unknown` 时先用 `resolve_commit` 核对原请求。撤回已确认的配置时，以当前版本为基准重新提交期望恢复的值。

依赖指定已应用配置的指令使用权威端的版本校验 `execute`，在实际执行前验证归属代次、已提交版本和应用状态。未核对视图按缓存处理。迁移或恢复旧备份时隔离旧权威端，再提升代次。跨信任边界的身份和报文完整性由应用负责。

[权威端](../../../riwo/msgbus/topic_state/authority.h) · [副本](../../../riwo/msgbus/topic_state/replica.h) · [状态协议与持久化](../detail/msgbus-topic-state.md)

### 在多个进程运行状态提交

在组播可用的主机上，分别打开终端运行 `topic_state device` 和 `topic_state panel desk-a`。确认面板收到初始快照，再输入 `set 45` 和 `commit`。设备打印已应用的转速，面板显示版本和实值。用两个面板时，先分别创建草稿，再由其中一个先提交。第二次提交可能冲突，草稿仍可见。核对新确认值后输入 `rebase` 和 `commit`。提交结果不确定且操作仍在等待确认时可用 `resolve`。用 `quit` 退出面板，然后停止设备。

需要持久化时，用 `make_file_store(path)` 创建存储，检查结果后传给 `authority_options.store` 或 `replica_options.store`。各记录使用独立路径，正常重启沿用绑定和副本 ID，以便解析待确认的操作。`topic_state local` 可在单进程重现冲突和变基流程。

[交互面板](../../../examples/msgbus/topic_state/panel.cpp) · [设备](../../../examples/msgbus/topic_state/device.cpp) · [文件存储](../../../riwo/msgbus/topic_state/store.h)

## 迁移既有接入

- 将旧域端点工厂改为 `participant` 或端点显式 `open`，用 `wait_registered` 替换订阅注册的旧 `reply`。
- 用进程默认工厂或域后端对象承接原 fallback。同一域上不同 Topic 使用不同后端的部署可按后端拆为多域。
- 保留原来的应用编解码，直接发布字节。原分离的 backend writer、reader 和订阅 sink 可通过域的统一交付接口实现。UDP 保留 RBU/1 线格式以兼容旧字节和文本节点，依赖线格式 schema 匹配的节点需要协调升级。

[后端契约](../detail/msgbus.md#自定义后端契约) · [功能覆盖](../../../test/functional/msgbus/)
