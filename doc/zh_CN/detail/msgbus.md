# Riwo Msgbus 内部实现

[设计与实现](README.md) · [English](../../en/detail/msgbus.md)


本文描述域和端点如何管理状态、调度操作与投递消息，以及内置后端如何收发。公开 API、发布确认语义和接入示例见[进阶手册](../advanced/msgbus.md)。

公开入口包含两层。Participant 在域上创建发布者和订阅，域持有一个后端。Topic 状态的权威端和副本复用同一套域端点，并独立保存权威记录或待确认提交。总线回执反映传输进度，Topic 状态结果确认权威写入。 [公开入口](../../../riwo/msgbus.h) · [Topic 状态实现](msgbus-topic-state.md)

## 状态所有权与并发边界

`basic_participant<Exec>` 持有 `basic_domain<Exec>`。域句柄持有 `detail::domain_state`，后者独占后端，并跟踪已绑定的发布者和已注册的订阅。发布者和订阅句柄共同持有各自的端点状态，通过域的弱引用发起操作。`publisher_state` 保存发布级别和在途请求。`subscription_state` 保存注册结果、注册取消信号及队列。`endpoint_state` 保存两种端点共用的 Topic、strand 和关闭结果。

```mermaid
flowchart TD
    Domain["domain"] --> State["detail::domain_state"]
    Endpoints["publisher / subscription"] -. 弱引用 .-> State
    State -->|独占| Backend["backend"]
    State -->|管理| Records["publisher_state<br/>subscription_state"]
    Endpoints --> Records
    State -->|按 Topic 索引| Queue["queue_state"]
    Records -->|订阅状态持有| Queue
    Backend -->|内置实现| Local["local"]
    Backend -->|内置实现| UDP["UDP"]
    Backend -->|内置实现| SHM["共享内存"]
    Backend -->|可选实现| DBus["D-Bus"]
```

域 strand 串行推进后端启动、发送、订阅注册和关闭。`m_config_mutex` 保护启动配置、启动结果与同步发布者绑定。域内订阅队列共享一个 `queue_group`，其互斥锁保护队列容量、停止标志和取消息的过程。消息回调可能在另一 executor 上执行，调用前释放队列锁。[域状态](../../../riwo/msgbus/detail/domain_state.h) · [端点状态](../../../riwo/msgbus/detail/endpoint_state.h) · [队列状态](../../../riwo/msgbus/detail/queue.h)

简化接口在进程内用域名索引域状态的弱引用。`set_domain` 替换同名登记，`unset_domain(domain)` 仅移除指向同一域状态的登记。域移动时会更新状态中指向域句柄的引用。自由函数 `publish` 用临时 `publisher` 发送一次，完成后销毁发布者。自由函数 `subscribe` 与 `participant.subscribe` 都构造并打开 `subscription` 句柄。[名称注册](../../../riwo/msgbus/simple.cpp) · [简化接口实现](../../../riwo/msgbus/detail/simple.h)

## 域启动、操作完成与取消

首次发起 `open` 时冻结后端配置，并在域 strand 上调用保存的工厂或使用显式设置的后端。`open_on_strand` 将并发等待者加入同一列表。`finish_start` 保存启动结果和能力并完成等待者。后续 `open` 直接取得该结果。后端的 `deliver` 与 `report` 入口通过域状态的弱引用回到域内。[默认配置](../../../riwo/msgbus/domain.cpp) · [域启动](../../../riwo/msgbus/detail/domain_state.cpp)

`detail::perform` 统一适配完成 token。同步模式借助 `promise` 等待结果，域 strand 内的同步调用会提前返回 `operation_would_block`。异步模式取得处理器的关联 executor、allocator 和取消槽，跟踪执行器的在途工作，并用 `post` 交付结果。等待注册的 `participant.subscribe` 持有一个临时订阅句柄，成功时移交句柄，失败时由句柄析构发起撤销。[完成适配](../../../riwo/msgbus/detail/completion.h) · [订阅适配](../../../riwo/msgbus/detail/subscription.h)

`request::finish` 取走完成处理器，确保每个请求最多完成一次。`connect_cancel` 在收到请求时先设置原子取消标记，再投递到域 strand。对域启动和订阅注册的等待，`cancel_wait` 结束该次等待，底层操作仍可完成。发布交给后端前会清除 `cancel_wait`，之后取消通过请求自身的 `cancellation_signal` 传入后端。订阅端点的关闭通过独立的 `registration_cancel` 信号取消在途注册。[请求与取消](../../../riwo/msgbus/detail/request.h) · [取消调度](../../../riwo/msgbus/detail/request.cpp) · [注册结果缓存](../../../riwo/msgbus/detail/subscription_state.cpp)

## 订阅注册与撤销

1. `subscribe_on_strand` 检查域是否已打开，验证 Topic、队列限额、回调和 executor，并按后端能力判定是否支持全域订阅。
2. `m_topics` 按订阅键记录 `topic_state`。同一键的注册与撤销通过 `busy` 和 `waiting` 排队。`"*"` 和 `"#"` 各自保留原值，并在后端维护独立的注册。
3. `register_subscription` 在首个订阅时调用 `async_subscribe`。后续同键订阅复用已成功的注册。成功时先将队列加入投递索引，再记录注册结果并唤醒等待者。
4. 单个订阅撤销时先停止该队列，再从投递索引移除。最后一个订阅离开时调用 `async_unsubscribe`。若域已开始关闭，则由后端的 `async_close` 统一清理协议资源。若注册完成前已开始关闭，注册结果转为 `operation_aborted`，必要时清除刚建立的协议注册。

精确键和两个全域键分别对应各自的订阅集合，每次 `deliver` 对同一个订阅最多投递一次。订阅失败或最后一个订阅退出后，空且未注册的 Topic 条目会被移除。[Topic 状态与注册实现](../../../riwo/msgbus/detail/domain_state.cpp)

## 发布路径与订阅队列

`make_publish_message` 在 token 实际发起之前固定载荷。可转移的字符串和字节容器由 `message` 接管，其余来源复制为字节。`message` 用指向载荷起始地址的 `shared_ptr` 共享所有权，地址和 ID 则随消息对象传递。[载荷准备](../../../riwo/msgbus/detail/publisher.h) · [载荷所有权](../../../riwo/msgbus/message.cpp)

`domain_state::publish` 为未设置截止时间的 `reliable` 请求计算默认截止时间。`prepare_publish` 在域 strand 上检查域状态、载荷上限和截止时间，然后填入逻辑地址和 ID。16 字节的 ID 由域构造时生成的 8 字节随机前缀和以大端顺序写入的 8 字节递增序号组成。`send` 把请求加入发布者的在途集合，再调用 `async_publish`。收到后端完成后移除在途请求，成功时用原 ID 和后端确认级别构造回执。[发布与 ID 分配](../../../riwo/msgbus/detail/domain_state.cpp)

`deliver` 验证域名、具体 Topic、载荷上限和截止时间，再查找精确键和两个全域键。匹配队列共享同一个不可变 `message` 对象。

| 投递级别 | 提交流程 |
| --- | --- |
| `best_effort` | 逐个尝试入队，跳过已经停止的队列。队列容量不足时递增该队列的丢弃计数并发出 `queue_full` 诊断。 |
| `reliable` | 持有共享队列锁，检查所有仍接收消息的匹配队列。缺少接收者时返回 `no_subscribers`，任何队列容量不足时返回 `queue_full`。为所有匹配队列预留缓冲槽并安排取消息任务后，再检查一次截止时间。通过后在同一临界区向所有队列提交消息。 |

`queue_state` 同时限制待处理消息数和载荷字节数。每个订阅按先进先出顺序处理消息。同步回调成批取出待处理消息，在每条回调开始时单独释放该消息的容量。`message_handler` 统一接收普通回调与协程回调，协程包装层持有消息直到协程完成。`m_running` 保证同一订阅至多运行一个回调。协程回调完成后才处理下一条，同步回调在每批结束时让出执行器。异常通过 `callback_failed` 报告。[队列实现](../../../riwo/msgbus/detail/queue.cpp) · [回调适配](../../../riwo/msgbus/detail/callback_handler.h)

## 关闭与诊断

发布者的关闭先拒绝新发布，并取消其在途请求。最后一个在途请求完成后释放该端点。订阅关闭会立即停止队列并清空待处理消息，再等待注册或注销收尾以及已开始的消息回调退出。`endpoint_state` 保存关闭结果并完成所有等待同一次关闭的调用。

域关闭先在共享队列锁下设置 `stopping`，再在 strand 上请求各端点关闭并发起后端 `async_close`。`finish_close` 等待后端关闭、已发起的启动完成、Topic 操作结束和端点集合清空，然后以记录的首个清理错误完成所有域关闭等待者。`reporter` 把诊断交给域 strand，域关闭完成后丢弃仍待交付的诊断，并隔离用户诊断回调抛出的异常。[域关闭与诊断](../../../riwo/msgbus/detail/domain_state.cpp) · [端点关闭结果](../../../riwo/msgbus/detail/endpoint_state.cpp)

## 自定义后端契约

实现 `<riwo/msgbus/backend/interface.h>` 中的 `backend` 即可接入。域在 `backend_context::exec` 指定的串行 executor 上发起操作。后端须在该 executor 上交付收到的消息与操作完成通知，每次操作完成一次。

| 接口 | 后端职责 |
| --- | --- |
| `async_start(context, done)` | 保存执行器、域名和接收入口，报告启动结果及 `capabilities`。能力字段包括 `reliable_delivery`、`max_payload_bytes` 和 `wildcard_subscriptions`。 |
| `async_publish(message, delivery, options, done)` | 按请求的确认级别和截止时间发送，处理关联取消槽的取消请求，并返回错误码和确认级别。 |
| `async_subscribe(topic, done)` / `async_unsubscribe(topic, done)` | 按需注册和注销协议订阅。默认实现直接报告成功。注册的完成处理器提供取消槽。若后端支持全域订阅，将收到 `"*"` 或 `"#"` 的原值。 |
| `async_close(done)` | 取消并收尾在途协议操作，包括尚未完成的启动，释放域的协议资源。完成后后端可以销毁。 |

后端通过 `backend_context::deliver(message, delivery, options)` 把消息交给域分派，通过 `backend_context::report` 报告协议错误。声明 `reliable_delivery` 要求兑现全部匹配订阅队列的接纳语义。`local` 将发布直接交给 `deliver`，根据发布级别返回相应确认。UDP 在报文重组后以 `best_effort` 调用 `deliver`。[后端接口](../../../riwo/msgbus/backend/interface.h) · [本地后端](../../../riwo/msgbus/backend/local.cpp) · [扩展用例](../../../test/functional/msgbus/extension.cpp)

## UDP 收发

- `udp_backend::async_start` 校验 IPv4 多播组、端口、跳数、单报文大小和资源限额。首次发布创建发送 socket，首个订阅注册时创建接收 socket 并加入多播组。最后一个接收键移除后关闭接收 socket、取消重组计时器并清空重组表。后续注册可重新打开接收 socket。
- `writer` 用 `max_pending_publishes` 限制在途发送数。同一消息的分片按序交给 `async_send_to`，每次用连续的报头缓冲区和当前载荷切片发送。截止时间由 `steady_timer` 和发送前检查执行，发布取消会传到当前 socket 发送。全部分片发送成功后返回 `backend_accepted`。关闭时等待在途发送和发送定时器的完成回调。
- `receiver` 先按报文数和字节数两套令牌桶限制入站流量，再过滤其他多播组、无效报文、其他域和未订阅 Topic。只有通过过滤的分片才进入重组表。关闭时等待接收与重组定时器的在途回调完成，后端等待读写两侧都关闭后完成自身关闭。

[UDP 配置与入口](../../../riwo/msgbus/backend/udp.cpp) · [发送实现](../../../riwo/msgbus/backend/udp/writer.cpp) · [接收实现](../../../riwo/msgbus/backend/udp/receiver.cpp)

### UDP 报文与重组

RBU/1 每个分片以 40 字节固定头开始，依次包含签名及版本（4 字节）、`message_id`（16 字节）、完整载荷长度、分片索引、IPv4 多播组（各 4 字节）、分片步长以及域名、Topic 和旧 schema 的长度（各 2 字节）。数值字段使用网络字节序。固定头之后依次为域名、Topic、旧 schema 和当前分片的载荷。发送端将旧 schema 的长度写为零，接收端校验其边界与各分片之间的一致性，重组后只交付应用载荷。

发送端按 `datagram_bytes` 减去报文元数据大小计算步长。空载荷使用一个分片。接收端从总长和步长推导分片数，检查索引和该分片应有的字节数。单分片直接构造消息，多分片按 `(发送方 UDP 端点, message_id)` 重组。重组表验证各分片地址、旧 schema、步长和总长一致，将载荷复制到目标偏移，并通过到达标记忽略在同一重组条目内重复收到的分片。收齐后将缓冲区移交给 `message` 并删除条目。

重组预算同时限制条目数，以及载荷缓冲区与分片到达标记占用的字节数。过期时间从条目创建时开始计算。单个条目完成后立即释放预算，接收计时器会定期移除过期条目。容量不足时，接收端最多每 10 ms 检查一次并回收已过期或至少 100 ms 未收到新分片的条目。配置的重组超时时间更短时使用该时限。重复分片不刷新进展时间。[报文编解码](../../../riwo/msgbus/backend/udp/wire.cpp) · [重组实现](../../../riwo/msgbus/backend/udp/reassembly.cpp)

## 共享内存映射与环形缓冲区

同名域的参加者共同映射一个固定长度的缓冲区。Windows 按域名打开会话内的命名映射和命名互斥量，取得被遗弃的互斥量后仍可检查记录。Unix 在临时目录打开按有效用户和域名区分的文件，用 `flock` 串行访问并以 `MAP_SHARED` 映射。Unix 进程退出时操作系统释放文件锁，映射文件仍留在临时目录。发布端最多等待约 20 ms 获取锁，超时返回 `queue_full`。Windows 读端发现新记录时也加入等待，避免在写入密集时持续错过锁。Unix 读端仍以非阻塞方式尝试获取锁。[Windows 映射](../../../riwo/msgbus/backend/shm/mapping_win.cpp) · [Unix 映射](../../../riwo/msgbus/backend/shm/mapping_unix.cpp)

映射头记录格式标识、槽数、载荷上限和最新提交序号。所有参加者验证同一布局，槽数为二的幂，映射总大小上限为 64 MiB。每槽保存有效标记、32 位序号、Topic 与载荷长度、16 字节消息 ID，以及 Topic 和载荷字节。写端在锁内清除旧标记、填充槽位、恢复有效标记，最后发布最新序号。写端中途退出时，读端用有效标记和期望序号识别已经被破坏的旧槽。发布成功表示记录已提交到映射，回执为 `backend_accepted`。[环形缓冲区实现](../../../riwo/msgbus/backend/shm.cpp)

每个接收域保存自己的读游标，首个订阅注册时将其设为当时的最新序号。Windows 发布端提交后触发域的命名事件。接收端据此提前执行下一次读取，保留计时器以处理合并的唤醒及旧版发布端。Windows 每批最多检查 128 槽，累计复制达到 1 MiB 后让出执行器。Unix 每批最多检查八槽。两端都在锁内复制匹配 Topic 的消息，释放锁后再交给域分派。读端落后超过槽数时，跳到仍可读取的最早槽并报告 `queue_full`。关闭域时先收尾事件等待与计时器，再释放映射。[共享内存后端](../../../riwo/msgbus/backend/shm.cpp) · [轮询计时器](../../../riwo/msgbus/backend/detail/poll_timer.h)

## D-Bus 信号与连接生命周期

每个域启动时打开私有会话或系统总线连接。首个订阅注册时安装按信号类型、接口、路径、成员和域名过滤的匹配规则，此后保留到连接关闭。纯发布连接无需接收同域广播。域内的精确 Topic 和全域订阅由 Riwo 分派。信号使用路径 `/org/riwo/Msgbus`、接口 `org.riwo.Msgbus1` 和成员 `Message`，签名 `ssayay` 依序承载域名、Topic、16 字节消息 ID 和载荷。接收端校验签名、ID 长度、域名、Topic 和载荷大小。发送端在成功提交后直接交付本域，并在接收路径跳过来自本连接的信号。[D-Bus 实现](../../../riwo/msgbus/backend/dbus/dbus_unix.cpp)

发布检查截止时间和出站积压，在 8 MiB 预算内为信号及其封装保留空间，再把信号提交给 libdbus 并尝试非阻塞读写。此时的 `backend_accepted` 确认本地提交。后端查看启用的 `DBusWatch`，只要连接仍可读写就继续排空，即使本次读到的字节还未形成完整信号。每轮最多推进 16 次 I/O、取出 32 条入站消息，达到预算后让出执行器。空闲时按配置间隔轮询。总线断开时报告 `backend_unavailable` 并停止轮询。关闭收尾计时器后释放连接，尚未发送的出站数据可能随连接关闭而丢弃。静态安装包在消费 `Riwo::msgbus` 时通过 pkg-config 解析 libdbus 依赖。[D-Bus 构建选项](../../../riwo/msgbus/CMakeLists.txt) · [安装包配置](../../../cmake/RiwoConfig.cmake.in)

## 后端压力覆盖

启用 `BUILD_TESTING` 与 `RIWO_BUILD_STRESS_TESTS` 后，`riwo.stress.msgbus.shm` 和 `riwo.stress.msgbus.dbus` 用四个并发发送端和两个独立接收域检查二进制载荷、发布回执 ID、各发送端的顺序，以及精确订阅和全域订阅的扇出。共享内存用例另行暂停接收 executor，使写入确定地覆盖环形缓冲区，检查保留记录的顺序、溢出诊断和恢复后的投递。D-Bus 压力用例在启用 D-Bus 且可用 `dbus-run-session` 时注册，运行时创建独立的会话总线。独立进程收发另由 IPC 功能测试覆盖。[压力测试](../../../test/stress/msgbus_ipc.cpp) · [跨进程功能测试](../../../test/functional/msgbus/ipc.py)

回归用例用长轮询间隔检查 Windows 事件唤醒和 D-Bus 大消息的分段读取，并反复关闭、重新注册订阅。传输层覆盖诊断与各应用订阅的队列丢弃计数分别记录。

### 跨进程饱和负载

`riwo.stress.msgbus.shm.load` 和 `riwo.stress.msgbus.dbus.load` 用八个独立进程同时发送 512 B 消息。每轮提交 `40 000 × RIWO_STRESS_SCALE` 条，按 `RIWO_STRESS_REPEAT` 重建环境。一个进程接收数据，其中一个订阅继续处理，另一个暂停回调以压满自己的队列。用例检查收到的二进制载荷、各发送端序号和重复消息，随后从新进程发送恢复探针，要求两个订阅都收到。输出包含提交速率、后端拒绝、已接纳但未交付的消息、订阅丢弃、传输覆盖和恢复耗时。恢复耗时从解除回调暂停起算，包含探针进程启动和排空在途消息的时间。饱和时允许尽力投递丢失，交付比例由报告给出。进程编排需要 Python 3.8 或更新版本。[负载接收与发送端](../../../test/stress/msgbus_ipc_load.cpp) · [进程编排与计数](../../../test/stress/msgbus_ipc_load.py)

### 性能基准

`riwo.performance.msgbus.ipc` 用相同负载测量 local 基线和共享内存，`riwo.performance.msgbus.dbus` 在独立会话总线上测量 D-Bus。共享内存和 D-Bus 测量使用同一进程内的独立 participant，各自走实际映射或总线连接，轮询间隔配置为 1 ms。负载覆盖 64 B、4 KiB、64 KiB，以及单订阅和四订阅扇出。每个窗口完成并校验所有回执 ID 后再发下一窗口。预热后取三轮中用时居中的样本，报告发布量、交付量、交付载荷带宽，以及从发布调用到最后一个订阅回调的 p50、p95 和 p99 延迟。[IPC 性能基准](../../../test/performance/msgbus_ipc.cpp) · [现有 local 和 UDP 基准](../../../test/performance/msgbus.cpp)

启用 `RIWO_BUILD_MSGBUS`、`BUILD_TESTING`、`RIWO_BUILD_STRESS_TESTS` 和 `RIWO_BUILD_PERFORMANCE_TESTS`，以 Release 构建后运行以下测试。用 `RIWO_PERFORMANCE_SCALE` 调整采样规模。D-Bus 项按构建支持和 `dbus-run-session` 的可用性注册。

```sh
ctest --test-dir build -C Release -V -R 'riwo\.(performance\.msgbus|stress\.msgbus\.(shm|dbus)\.load)'
```

## 源码导航

`Riwo::msgbus` 使用 `Riwo::core` 提供的执行器、完成 token、错误传播和字节序转换。D-Bus 后端按构建配置链接 libdbus。[模块构建](../../../riwo/msgbus/CMakeLists.txt)

| 位置 | 职责 |
| --- | --- |
| [聚合头](../../../riwo/msgbus.h)及 `riwo/msgbus/` 的公开头 | 应用入口、域和端点、简化接口、消息、回调、选项与错误类型。 |
| [`detail/`](../../../riwo/msgbus/detail/) | 公开句柄的模板实现、地址验证、域与端点状态、队列及操作调度。 |
| [`backend/`](../../../riwo/msgbus/backend/) | 后端契约和各内置后端入口。 |
| [`backend/udp/`](../../../riwo/msgbus/backend/udp/) | 多播收发、报文编解码与重组。 |
| [`backend/shm/`](../../../riwo/msgbus/backend/shm/) | Windows 命名映射、Unix 文件映射及进程间锁。 |
| [`backend/dbus/`](../../../riwo/msgbus/backend/dbus/) | 受支持 Unix 平台的 D-Bus 信号收发。 |
| [示例](../../../examples/msgbus/)与[功能测试](../../../test/functional/msgbus/) | 演示应用接入，覆盖本地投递、简化接口、异步操作、后端扩展、UDP 和同机 IPC。 |

[Topic 状态同步、提交与存储](msgbus-topic-state.md)
