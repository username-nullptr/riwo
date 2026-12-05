# Riwo Msgbus 设计总览

Riwo Msgbus 按域和 Topic 收发字节消息。应用通过 `riwo::msgbus::participant` 打开域、创建发布者和注册订阅。每个域独占一个后端，域内的端点共享该后端。内置的 `local` 后端用于同一域对象内的通信，UDP 后端用于 IPv4 多播。载荷格式由收发双方约定。

应用从 `<riwo/msgbus.h>` 引入公开 API，构建时启用 `RIWO_BUILD_MSGBUS`，通过 CMake 目标 `Riwo::msgbus` 链接。[公开入口](../msgbus.h) · [Msgbus 示例](../../examples/README.md#msgbus)

本文是 Msgbus 的总体设计和应用接入入口。域状态、队列及后端见 [Core 实现](msgbus.core.md)，配置提交、同步协议及持久化见 [Topic 状态实现](msgbus.state.md)。

```mermaid
flowchart TD
    App["应用"] --> Header["riwo/msgbus.h"]
    Header --> Participant["participant"]
    Header --> State["topic_state::replica<br/>topic_state::authority"]
    Participant -->|创建| Endpoints["publisher / subscription"]
    State -->|复用| Endpoints
    State -- 持久化配置或待确认请求 ---> Store["topic_state::store"]
    Participant -->|持有| Domain["domain"]
    Endpoints -->|绑定| Domain
```

## Topic 状态同步

### 数据归属与部署

状态层用于设备参数、应用配置等需要跨端读取当前值的数据。每组数据用 `(domain, topic)` 标识，由一个业务归属端决定提交顺序并保存权威版本。状态副本 `topic_state::replica` 管理本地草稿和权威快照，权威端 `topic_state::authority` 接收写入、持久化配置，并报告设备应用进度。状态层的公开接口也可以通过 [`<riwo/msgbus/topic_state.h>`](topic_state.h) 引入。

数据 A 和 B 可以分别由端 A 和端 B 管理。拥有写权限的副本可以编辑任一组数据，提交发送到该组数据的归属端。设备控制进程、网关或共享配置服务都可以承担该角色。必须一起校验或应用的参数放在同一个 Topic，由一次提交更新整组值。

当前部署采用固定归属和显式换代。权威端正常重启沿用原归属代次。迁移归属或从旧备份恢复时，先隔离旧权威端，再配置较高的新代次。状态协议面向可信局域网部署。跨不受信网络时，宿主须提供发送方身份验证和报文完整性。 [归属换代与存储](msgbus.state.md#73-存储接入与换代)

### 本地编辑与提交结果

| 接口 | 应用可依赖的行为 |
| --- | --- |
| `open()`、`close()` | 打开完成表示通信端点已就绪，首份快照通过刷新或观察取得。关闭结束等待，可能已经发出的提交留待恢复。 |
| `set()`、`get()`、`rollback()` | 写入立即成为本地可见值。`get()` 返回 `optional<msgbus::payload>`。撤销丢弃未提交的草稿，回到在途提交的值或最近的权威值。 |
| `commit()`、`resolve_commit()` | 提交当前草稿的固定版本，或者核对上一笔在途请求的结果。网络等待期间可以继续编辑下一份草稿。 |
| `snapshot()`、`refresh()` | 查询最近观察到的权威快照与本地同步状态，或主动向权威端请求快照。 |
| `rebase()` | 用户确认差异后，以最新权威版本重新建立草稿基准。 |
| `on_changed()`、`wait_changed()` | 观察可见值变化。`on_changed()` 回调收到旧值和新值，可用 `unbind_changed()` 解绑。 |
| `on_snapshot()` | 先收到当前视图，之后在完整视图变化时收到通知，包括提交进度、设备应用和连接状态变化。可用 `unbind_snapshot()` 解绑。 |

`on_changed()` 和 `on_snapshot()` 支持普通回调和返回 `riwo::awaitable<T>` 的协程回调。每类通知各自在域 strand 按顺序交付，等待当前回调完成后再交付下一条。协程返回值会被丢弃，异常会触发 `callback_failed` 诊断。关闭副本时会丢弃待交付的通知，并等待已开始的回调完成。

提交使用首次编辑时看到的配置版本。若 A、B 都基于 `41` 编辑，先通过校验的一方提交为 `42`，另一方收到 `conflict` 并保留草稿。若 B 在看到 `42` 后开始编辑，且提交时权威版本仍为 `42`，B 可以提交为 `43`。远端更新到达时，已有草稿保留原基准，应用可以提示用户查看差异。

- `committed` 表示配置和本次操作结果已在权威端持久化，返回该次提交的版本。
- `conflict` 表示基准版本过期，可用返回的最新快照进行核对。`rejected` 表示该次写入已被明确拒绝。
- `unknown` 表示请求可能已经生效，例如权威端写入成功但回复丢失。用 `resolve_commit()` 恢复原请求的结果。同一请求的重试只推进一次配置版本。

传输回执和状态提交各有自己的完成条件。`backend_accepted` 或 `subscribers_enqueued` 表示消息到达传输路径的相应阶段。应用以权威端的 `topic_state::commit_result` 确认状态提交。要撤回已确认的配置，读取当前版本后提交期望恢复的值。 [发布确认与队列](#发布确认与队列) · [副本接口](topic_state/replica.h)

### 多端同步与设备执行

副本在启动和重连时订阅更新并请求当前快照。后续通过推送缩短传播延迟，并用周期性核对补齐丢失的更新。超过核对时限时，界面可保留最近快照并标为未验证，用户仍可编辑本地草稿。

权威快照分别表示已提交的期望配置和设备报告的实际值。`wait_applied(version)` 等待设备确认应用指定版本。依赖该配置的操作由执行端使用 `execute(version, command)` 核验归属代次、已提交版本和已应用版本，再启动操作。如果面板只看到 `41`，而设备的权威配置已到 `42`，基于 `41` 的操作会被拒绝，调用方可刷新后再决定。 [权威端接口](topic_state/authority.h) · [设备执行实现](msgbus.state.md#6-设备应用与执行门槛)

## 应用接入

### 创建并打开域

- `participant(scheduler, name, options)` 接受兼容的 Asio executor 或 execution context。省略调度器时使用 `riwo::get_executor()`。无效域名或空执行器会使构造抛出携带 `invalid_configuration` 的 `riwo::system_error`。
- 省略名称时使用当前的进程默认域名，初始为 `default`。`default_domain()` 返回名称的副本。`set_default_domain(name)` 影响此后省略名称的构造，非法名称会抛出 `riwo::invalid_argument`。
- `open(token)` 启动后端。初始化尚未完成时，打开端点会报告 `asio::error::not_connected`。同一域的多个 `open` 调用共享一次初始化及其结果。启动失败或域关闭后，可以构造新域重新打开。

以下片段在默认配置下通过 `local` 发布一条状态消息。协程先确认订阅注册成功，再发布消息。`receipt.id` 与收到的消息 ID 对应，`receipt.confirmed` 此时为 `subscribers_enqueued`。

```cpp
#include <riwo/msgbus.h>

// 在由 io 驱动的协程中执行。
namespace rb = riwo::msgbus;

rb::participant bus(io, "telemetry");
co_await bus.open(riwo::use_awaitable);
auto sub = co_await bus.subscribe("sensor/status", [](rb::message msg) {
    consume_text(msg.text());
}, riwo::use_awaitable);
auto pub = bus.publisher("sensor/status", {.delivery = rb::reliability::reliable}).value();
auto receipt = co_await pub.publish("ready", riwo::use_awaitable);
```

保持 `sub` 存活直至业务接收结束。如果需要等待回调处理这条消息，由回调通知应用，然后再关闭域。[本地示例](../../examples/msgbus/local.cpp)演示操作、设备、仪表盘和审计任务如何通过总线协作。[后端示例](../../examples/msgbus/backends.cpp)演示传感器、网关和告警面板如何用协程跨域协作。

### 选择后端

| 配置 | 生效时点和范围 |
| --- | --- |
| 内置默认工厂 | 为使用默认配置的每个域创建一个独立的 `local` 后端。 |
| `set_default_backend(factory)` | 更新进程默认工厂。此后构造的域各自保存该工厂，在首次打开时调用。 |
| `bus.set_backend(std::move(backend))` | 在首次发起 `open` 前为此域交付一个后端对象，替代其保存的工厂。 |

工厂类型为 `std::function<std::unique_ptr<backend>()>`。传入空工厂、空后端对象或在首次发起 `open` 后替换后端时，设置接口返回 `invalid_configuration`。工厂抛出异常或返回空对象时，`open` 报告 `backend_unavailable`。

只给一个域启用 UDP 时，可在 `open` 前为其调用 `bus.set_backend(rb::udp::make_backend(config)).value()`。`udp::config` 集中配置多播组、端口、网卡和传输限额。UDP 在首个订阅注册时创建接收 socket，在首次发布时创建发送 socket。配置两种后端的完整用法见 [后端示例](../../examples/msgbus/backends.cpp)和[UDP 配置](backend/udp.h)。

### 直接管理域和端点

`participant` 持有一个 `domain`。需要独立管理端点时，可以通过 `participant.domain()` 借用该域，也可以自行构造和打开 `domain`。`publisher` 和 `subscription` 均可先构造为空句柄，再通过各自的 `open(domain, topic, ...)` 绑定到已打开的域。发布者的 `open` 直接返回 `sys_expected<void>`，订阅的 `open` 通过 token 交付注册结果。对仍打开的端点再次调用 `open` 返回 `asio::error::already_open`。端点完成关闭后可绑定到处于打开状态的域。

默认别名 `participant`、`domain`、`publisher` 和 `subscription` 使用 `asio::any_io_executor`，其有效句柄的 `get_executor()` 返回类型擦除后的域 strand。需要具体 executor 类型时，使用 `basic_participant<Exec>` 或 `basic_domain<Exec>`，对应端点也使用同一个 `Exec`。具体类型的 `get_executor()` 返回构造域时选定的执行器。域的后端操作仍使用域 strand。[Participant 接口](participant.h) · [域接口](domain.h) · [发布者接口](publisher.h) · [订阅接口](subscription.h)

移动会把运行状态及其关闭责任交给目标对象。源对象保留原来的执行器，发布者和订阅可以重新绑定，域可以接收新的移动赋值。发起前已取得域状态的延迟操作仍使用原来的状态。

### 按名称使用已注册的域

应用可用 `set_domain(bus)` 注册已有的 `participant` 或 `domain`，然后通过自由函数 `publish(address, ...)` 和 `subscribe(address, ...)` 操作该域。域仍由调用方持有、打开和关闭。省略地址的域名时使用 `default_domain()`。`subscribe` 省略整个地址时订阅默认域的全部 Topic。`unset_domain` 移除注册。[简化接口](simple.h) · [简化接口示例](../../examples/msgbus/simple.cpp)

### 编辑并提交 Topic 配置

`topic_state::authority` 和 `topic_state::replica` 默认使用 `asio::any_io_executor`。使用具体执行器时，`topic_state::basic_authority<Exec>` 和 `topic_state::basic_replica<Exec>` 通过 `open()` 绑定同类型的 `basic_domain<Exec>`。绑定后，`get_executor()` 返回域提供的执行器，状态操作在域 strand 上执行。`on_changed()` 和 `on_snapshot()` 各保留一个回调，重复注册会覆盖同类回调。

设备侧和面板各自使用已打开的域。跨进程使用 UDP 时，两侧使用相同的域名和多播配置。同一 Topic 的各个副本使用独立的 `replica_id`。使用文件存储时，每个端点使用独立路径，并在重启后沿用原身份和路径。

`participant.authority_state(binding, options)` 和 `participant.replica_state(binding, options)` 在已打开的域上创建状态端点。默认同步返回句柄，也可传入完成 token，在端点打开后取得句柄。

`binding` 只需提供 Topic。打开权威端或副本时，空的 `authority_id` 按 `"default"` 处理。省略 `generation` 时使用 `1`，显式传入 `0` 会报 `invalid_configuration`。

`authority_options::store` 或 `replica_options::store` 为空时，每次打开都会创建独立的内存存储。需要跨重启恢复配置或待确认提交时，传入文件存储或宿主提供的持久化存储。

```cpp
#include <riwo/msgbus.h>

namespace ts = riwo::msgbus::topic_state;
const ts::binding config {"pump/config"};

// 在设备控制进程的协程中执行。
ts::authority_options owner_options;
owner_options.store = ts::make_file_store("pump-authority.state").value();
const std::array initial {std::byte{10}};
owner_options.initial_value = ts::value_t(initial);
auto owner = co_await device_bus.authority_state(config, std::move(owner_options), riwo::use_awaitable);

// 在面板进程的协程中执行。
ts::replica_options panel_options;
panel_options.replica_id = "panel-a";
panel_options.store = ts::make_file_store("pump-panel-a.state").value();
auto panel = co_await panel_bus.replica_state(config, std::move(panel_options), riwo::use_awaitable);
(void)co_await panel.refresh(riwo::use_awaitable);
const std::array edited {std::byte{11}};
panel.set(edited).value();
const auto result = co_await panel.commit(riwo::use_awaitable);
```

`msgbus::payload` 提供 `bytes()` 和 `text()` 两种视图。应用可对文本配置使用 `text()` 读取原始字符，或对二进制配置使用 `bytes()` 解码。`message` 通过 `payload()` 提供同一类型，复制数据对象时共享底层存储。 [数据接口](payload.h) · [消息接口](message.h)

设备侧可以在 `apply` 回调中直接返回 `apply_report`，也可以返回 `riwo::awaitable<apply_report>`，等待设备写入和读回之后再 `co_return` 实际结果。由宿主管理的驱动也可在完成后调用 `report()`。面板取得 `committed` 后可根据业务需要等待 `wait_applied()`，并通过 `riwo::redirect_time` 指定等待时限。 [权威端接口](topic_state/authority.h) · [存储接口](topic_state/store.h) · [状态同步功能测试](../../test/functional/msgbus/topic_state.cpp)

需要取得回调结果时，可用 `msgbus::callback_handler<Result(Args...)>` 封装同步或协程回调，并通过 `co_await handler(args...)` 获得 `Result`。回调对象需要存活到等待完成。 [回调接口](callback_handler.h)

## 地址与载荷

消息的逻辑地址由 `message.address.domain` 和 `message.address.topic` 组成，域名取自域对象，Topic 取自发布者。

- 域名长度为 1 至 128 字节，允许小写 ASCII 字母、数字、`.`、`_` 和 `-`。
- Topic 长度为 1 至 1024 字节，区分大小写。`/` 分隔非空段，段内在域名字符之外还允许大写 ASCII 字母。
- 精确订阅按完整 Topic 匹配。`"*"` 和 `"#"` 作为完整的订阅参数均匹配当前域的所有 Topic，包括之后出现的 Topic。`participant.subscribe` 省略 Topic 时使用 `"*"`，显式传入空字符串会报告 `invalid_topic`。发布端使用具体 Topic，消息保留实际发布地址。

| 后端 | 逻辑地址如何映射到传输 |
| --- | --- |
| `local` | 在同一个域对象内匹配订阅。两个独立的 `local` 域即使同名也相互隔离。 |
| UDP | 发送到配置的 IPv4 多播组和端口。收发双方使用相同的组、端口和域名，并按各自部署选择网卡。接收端依据报文中的域和 Topic 过滤，再重组并投递。多个域可以共用组和端口。 |

后端可进一步限制载荷大小和地址所占的报文元数据长度。超出 UDP 的载荷或报文元数据限制时，相应的发布或订阅会报告 `message_too_large`。`local` 和 UDP 均支持全域订阅。自定义后端须声明 `wildcard_subscriptions`，否则全域订阅注册会返回 `std::errc::operation_not_supported`。

### 字节表示和所有权

每次发布准备发送时，域分配一个新的 `message_id`。`message` 携带地址、ID 和不可变载荷。应用可按业务流划分 Topic，并为同一 Topic 上的不同消息结构约定类型和版本字段。应用负责序列化、解析和处理解析错误。

- 字符串、字符串视图、字符指针、字符数组，以及可转为 `std::span<const std::byte>` 的输入，可以直接传给 `publish`。借用的数据在调用返回前完成复制。右值 `std::string` 和右值 `std::vector<std::byte>` 会把容器所有权移交给消息。使用延迟发起的 token 时，载荷也在接口返回前取得所有权。
- `message::text()` 和 `message::bytes()` 分别返回 `std::string_view` 和 `std::span<const std::byte>`，都保留载荷长度和嵌入的空字节。视图的有效期由持有同一份载荷的 `message` 决定，复制消息会共享这份载荷。
- 需要发送嵌入的空字符时，使用带长度的字符串或字符串视图。字符载荷按代码单元的原始字节发送，使用宽字符时由收发双方约定字符宽度、编码和字节序。
- 应用可直接发布 `riwo::streamer<T>::encode(value)` 产生的字节容器。使用 Core 中接收 `const std::vector<std::byte>&` 的 `decode` 时，先从收到的 `bytes()` 构造该容器。[Core 序列化实现](../core/serialization/detail/codec_custom.h)

## 发布确认与队列

`publisher_options::delivery` 决定该发布者采用的确认语义。同一 Topic 上可以有采用不同级别的发布者。

| 发布级别 | 成功回执 | 成功的含义 |
| --- | --- | --- |
| `best_effort`（默认） | `backend_accepted` | `local` 已尝试投递到当前匹配的队列，即使没有匹配订阅者也可成功。UDP 已完成全部分片的本地 socket 发送，接收端仍可能丢失、重复或乱序。 |
| `reliable` | `subscribers_enqueued` | 存在仍接收消息的匹配订阅者，且消息在截止时间前进入该集合中的全部队列。内置后端中，`local` 提供该级别。 |

队列按订阅分别设置，默认容纳 256 条待处理消息和 4 MiB 待处理载荷。回调开始处理消息时，该消息即释放占用的队列容量。精确订阅和全域订阅均参与投递。

- `best_effort` 下，容量不足的订阅队列丢弃本次投递，并递增该订阅的 `dropped_messages()`。其他匹配队列继续接收。
- `reliable` 下，域在一次提交中检查并接纳整组投递。没有匹配订阅者时返回 `no_subscribers`。任一匹配队列容量不足时立即返回 `queue_full`。两种失败都不会向任何队列提交本次消息。
- UDP 在打开请求 `reliable` 的发布者时报告 `qos_not_supported`。

`publish_options::deadline` 使用 `steady_clock` 的绝对时间。`reliable` 默认采用从操作实际发起算起的 5 秒截止时间。发布回执只在成功时有效，包含 `id` 和 `confirmed`。需要确认应用处理结果时，可由订阅方另行发送带关联标识的业务回执。已经开始的网络发送可能在取消或超时前发出部分分片。[发布选项](options.h) · [消息和回执](message.h)

## 执行与生命周期

### 操作完成边界

| 操作 | 完成签名或返回类型 | 完成时点 |
| --- | --- | --- |
| 域或 participant 的 `open(token)` | `void(error_code)` | 后端启动成功或失败。 |
| `participant.publisher(topic, options)` / `publisher.open(domain, topic, options)` | `sys_expected<publisher_t>` / `sys_expected<void>` | 同步校验并绑定发布端点。 |
| `participant.subscribe(..., riwo::detached)` | `subscription_t` | 提交注册并立即返回句柄。省略 token 时采用这种形式。 |
| `participant.subscribe(..., token)`（等待结果） | `void(error_code, subscription_t)` | 注册结束，成功时交付句柄。 |
| `subscription.open(domain, topic, ..., token)` / `subscription.wait_registered(token)` | `void(error_code)` | 取得该句柄的注册结果。`open` 也接受 `riwo::detached`，`wait_registered` 要求能接收结果的 token。 |
| `publisher.publish(payload, options, token)` | `void(error_code, publish_receipt)` | 达到请求的确认级别或操作失败。 |
| 域、participant、发布者或订阅的 `close(token)` | `void(error_code)` | 该对象负责的操作及资源收尾完成。订阅和域的关闭也等待相关在途消息回调退出。 |

订阅注册成功后即可接纳消息，消息回调可能先于注册完成通知执行。发起订阅前应准备好回调需要的状态。`wait_registered` 可以重复查询同一次注册的结果。使用延迟发起的 token 调用 `subscription.open` 时，句柄须在操作实际发起前保持有效。

### 同步、调度与取消

- 除 `participant.subscribe` 外，带 token 的操作默认使用 `riwo::use_sync`。同步调用阻塞调用线程，失败时抛出异常。也可传入错误码，或用 `riwo::as_expected(riwo::use_sync)`、`riwo::as_tuple(riwo::use_sync)` 接收结果。
- 异步操作可使用 `riwo::use_awaitable`、回调、`riwo::use_future` 或 `riwo::deferred`。完成通知按处理器的关联 executor 调度，缺省使用域 strand。
- `participant.subscribe` 和 `subscription.open` 接受普通消息回调，也接受返回 `riwo::awaitable<T>` 的协程回调。每个订阅等待当前回调完成后再交付下一条消息。回调缺省使用域 strand，可通过 `subscribe_options::executor` 调整。协程的返回值会被丢弃，异常会触发 `callback_failed` 诊断。
- 同步等待要在域 strand 外进行，等待期间由其他线程推进有关 executor。在域 strand 中同步发起需要等待的操作会报告 `std::errc::operation_would_block`。等待 `close` 或 Future 时，也要让完成所依赖的消息回调及 executor 继续运行。同一个句柄的操作发起、移动与析构由调用方协调。
- 异步的 `open`、`wait_registered`、等待结果的 `participant.subscribe` 和 `publish` 支持关联取消槽及 `riwo::redirect_time`。对域 `open`、直接打开订阅的 `subscription.open` 或 `wait_registered` 取消等待时，已经开始的初始化或注册仍可继续。等待结果的 `participant.subscribe` 失败时，其内部句柄会发起撤销。发布进行中收到取消请求时，域将请求传给后端。发布截止时间和 token 上的超时设置各自生效。

[Riwo I/O 模型](../../doc/zh_CN/io-model.md)

### 关闭顺序

- `subscription.cancel()` 停止接纳新消息，清空待处理队列，并发起撤销。注册仍在进行时，撤销会请求取消注册。`close(token)` 还会等待注册或注销收尾及在途回调退出。析构默认发起撤销。`subscription.detach()` 让域在句柄销毁后继续持有订阅，直到域关闭。在句柄仍有效时，应用可以显式调用 `cancel()` 或 `close(token)`。
- `publisher.shutdown()` 停止接纳新的发布，并发起取消在途发送。域或 participant 的 `shutdown()` 停止整个域接纳新操作和消息，并发起端点及后端的收尾。这些操作可重复调用，析构也会发起同样的收尾。
- 需要确认收尾时，在停止 executor 或销毁回调所用状态之前等待相应的 `close(token)`。`shutdown()` 后仍可通过 `close` 等待同一次关闭。关闭会清理待处理订阅消息。需要排空业务消息时，先由应用确认处理完成，再关闭。

`domain_options::on_diagnostic` 可接收后端错误、队列丢弃和消息回调异常等诊断。诊断在域 strand 上调度，事件可携带逻辑地址和消息 ID。

## 扩展后端

实现 `<riwo/msgbus/backend/interface.h>` 中的 `backend` 后，可通过默认工厂或 `set_backend` 接入。每个后端对应一个域，通过统一的 `deliver` 入口接收消息，并在启动时声明可靠投递、载荷上限和全域订阅能力。[后端契约](msgbus.core.md#自定义后端契约)

## 迁移与验证

- 原先通过 `domain.publisher()` 或 `domain.subscribe()` 创建端点的代码改用 `participant`。需要继续独立管理域时，可用端点的 `open(domain, ...)`。订阅的 `reply(token)` 改为 `wait_registered(token)`，也可直接把 token 传给 `participant.subscribe`。
- 原先的总线 fallback 对应进程默认后端工厂，域 fallback 对应显式后端对象。原先为不同 Topic 配置不同后端的用法可按通信范围拆为多个域。可靠性通过发布者选项指定。
- 使用 `topic_spec<T>`、`typed_publisher<T>`、`message_codec<T>` 或 `schema_id` 的调用方，可沿用应用的编码逻辑并直接发布字节。原先的 `backend_writer`、`backend_reader` 和每订阅 `delivery_sink` 可改为后端内部资源和域统一的 `deliver` 入口。
- UDP 保留 RBU/1 报文布局。旧版原始字节和文本节点可按相同的传输配置互通。依赖旧 schema 匹配的节点需协调升级并对齐应用载荷格式。[UDP 报文与重组](msgbus.core.md#udp-报文与重组)
- 旧版 Utilities SBUS 仍通过原有入口使用。[Utilities SBUS](../utils/sbus.h)

功能测试覆盖域配置与隔离、全域订阅、端点直接打开、载荷所有权、发布确认、取消与关闭、自定义后端及 UDP 多播重组。[Msgbus 功能测试](../../test/functional/msgbus/main.cpp)
