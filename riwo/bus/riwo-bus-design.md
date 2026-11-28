# Riwo Bus 模块设计

`riwo::bus::domain` 是一条独立的总线，也是发布订阅的入口和生命周期的根。应用直接打开一个域，在该域内按 Topic 收发消息。每个域默认使用内置的进程内 `local` 后端。应用可以设置新域的默认后端工厂，也可以给某个域传入具体的后端对象。

每个域持有 executor、后端、队列、消息 ID 与关闭状态，应用可独立打开和关闭多个域。参见[域接口](domain.h)和[后端接口](backend/interface.h)。

## 打开域与选择后端

`basic_domain<Exec>(scheduler, name, options)` 直接构造域对象。`scheduler` 可以是兼容的 Asio executor 或 execution context。`domain`、`publisher` 和 `subscription` 是使用 `asio::any_io_executor` 的默认别名。`domain(name, options)` 使用 `riwo::get_executor()`。`domain_options` 提供可选的诊断回调。无效的域名或空执行器会抛出携带 `invalid_configuration` 的 `riwo::system_error`。每个域对象可移动，拥有独立状态，同一域的所有发布者和订阅者共用后端。

省略域名时，构造函数读取进程内的默认域名，初始值为 `default`。`riwo::bus::default_domain()` 返回当前域名的副本。`riwo::bus::set_default_domain(name)` 校验并复制域名，仅影响之后省略域名的构造。传入非法域名时抛出 `riwo::invalid_argument`。

| 配置 | 生效范围 |
| --- | --- |
| 内置 `local` 工厂 | 进程启动时的默认工厂，为每个采用它的域创建独立的后端 |
| `riwo::bus::set_default_backend(factory)` | 设置进程内默认工厂，之后构造的域取得该工厂 |
| `domain.set_backend(std::move(backend))` | 将后端对象的独占所有权交给指定域，优先于该域取得的默认工厂 |

设置接口返回 `result<void>`，传入空工厂或空对象返回 `invalid_configuration`。默认工厂的类型是 `std::function<std::unique_ptr<backend>()>`。域构造时记录工厂，调用 `domain.open(token)` 后在串行 executor 上启动后端。域已经接管后端对象时直接启动该对象，否则先调用记录的工厂。后端可在启动、订阅或发送时建立协议资源。

首次发起 `open` 时锁定后端配置，之后调用 `set_backend` 返回 `invalid_configuration`。同一域上的 `open` 共享一次初始化和结果。工厂返回空对象或抛出异常时，`open` 报告 `backend_unavailable`。应用应等待 `open` 成功再创建端点。域还在等待初始化时，`publisher` 的结果和 `subscription.reply` 报告 `asio::error::not_connected`。域保留初始化错误，需要用新配置启动时可构造另一个域。

下面设置 UDP 为新域的默认后端，让 `control` 域单独使用 `local`。

```cpp
#include <riwo/bus.h>
#include <riwo/bus/backend/local.h>
#include <riwo/bus/backend/udp.h>

namespace rb = riwo::bus;

rb::udp::config lan;
lan.multicast_group = asio::ip::make_address_v4("239.255.71.83");
lan.port = 57183;
rb::set_default_backend([lan] { return rb::udp::make_backend(lan); }).value();

rb::domain telemetry(executor, "telemetry");
rb::domain control(executor, "control");
control.set_backend(rb::local::make_backend()).value();
co_await telemetry.open(riwo::use_awaitable);
co_await control.open(riwo::use_awaitable);
```

只给 `telemetry` 域启用 UDP 时，可在内置默认配置下直接调用 `telemetry.set_backend(rb::udp::make_backend(lan))`。

## 消息如何序列化与反序列化

Topic 是域中的消息流名称。发布者与订阅者按名称建立，所有消息共用同一套字节收发接口。`message` 持有逻辑地址、消息 ID 和不可变载荷。应用发送前按需要编码，接收后按约定解析。Bus 从报文中取出载荷并原样交付，发布回执涵盖传输或队列接纳，解析失败由应用处理。

Topic 按业务消息流划分。同一 Topic 可以承载多种结构体的编码结果，例如采集值、状态变化和故障事件都可以发往 `device/events`。该流采用多种消息时，收发双方在应用协议中约定稳定的消息类型和版本标识，接收方据此选择解析逻辑。类型单一的消息流可以直接采用双方约定的载荷格式。结构体的数量与 Topic 的数量独立。

### 载荷与所有权

| 发布输入 | 传入方式 |
| --- | --- |
| Core `any_string_p` 支持的字符串、字符串视图、字符指针与字符数组 | 直接传给 `publish`。借用的输入在返回前按字节复制。 |
| `std::span<const std::byte>` | 直接传给 `publish`，接口在返回前复制视图内的字节。 |
| 右值 `std::string`、右值 `std::vector<std::byte>` | 将容器移交给 `publish`。载荷持有原容器，无需转成另一种容器。 |

订阅回调接收 `message`。文本用 `message::text()` 取得 `std::string_view`，二进制用 `message::bytes()` 取得 `std::span<const std::byte>`。两个视图都指向原载荷，保留显式长度及其中的空字节。复制 `message` 时共享其不可变载荷。需要保留视图时，同时保留一份消息。发布的复制或所有权转移在 API 返回之前完成，也适用于延迟启动的 CompletionToken。

所有字符类型都按原始代码单元的字节表示发送。使用宽字符时，收发双方约定字符宽度、编码与字节序。`text()` 提供原始字节的 `char` 视图。

### 使用已有的序列化接口

- **纯文本**直接调用 `pub.publish("ready", token)`，接收回调读 `msg.text()`。字符编码由双方约定。文本含嵌入的空字符时，使用具有显式长度的 `std::string_view` 或 `std::string`。
- **二进制**直接传入字节容器或视图，接收回调读 `msg.bytes()`。参见 [二进制收发示例](../../examples/bus/binary.cpp)。
- **Core stream** 可以直接将 `riwo::streamer<T>::encode(value)` 产出的字节容器交给 `publish`。当前 Core 的 `decode` 接收 `const std::vector<std::byte>&`。要直接从收到的视图解码，可在 Core 增加接受 `std::span<const std::byte>` 的入口，并保留现有调用方式。参见 [Core streamer 接口](../core/serialization/codec.h)和[现有结构体编解码实现](../core/serialization/detail/codec_custom.h)。
- **Protobuf** 可以用 `SerializeToString` 写入 `std::string`，成功后用 `std::move` 交给发布接口。接收时从字节视图取地址和长度，确认长度可表示为 `int` 后直接调用 `ParseFromArray`。参见 [Protobuf C++ MessageLite](https://protobuf.dev/reference/cpp/api-docs/google.protobuf.message_lite/)。

应用可以把重复的编解码与分派逻辑封装成普通函数或模板，继续使用同一套发布订阅句柄。

## 消息发往何处，从哪接收

域打开后，使用 `domain.publisher(topic, options)` 创建发布者，用 `domain.subscribe(topic, options, on_message)` 发起订阅。应用在域对象上指定精确的 Topic，跨进程通信时双方还要约定域名，例如 `("telemetry", "sensor/reading")`。Topic 中的 `/` 用于组织名称。

域名由小写 ASCII 字母、数字、点、下划线和连字符组成，最多 128 字节。Topic 区分大小写，由 `/` 分隔的非空段组成，最多 1024 字节，段内额外允许大写 ASCII 字母。后端可进一步限制报文元数据和载荷大小，超限时由订阅或发布操作返回 `message_too_large`。

| 后端 | 发布目的地 | 订阅来源 |
| --- | --- | --- |
| `local` | 当前域对象中匹配 Topic 的订阅队列。 | 通过当前域对象向该 Topic 发布的消息。两个独立打开的 `local` 域即使同名也相互隔离。 |
| UDP | 后端配置的 IPv4 多播组与端口，经配置的出站网卡发送。 | 在配置的网卡上加入该多播组、监听对应端口，重组报文后按域与 Topic 交付。 |

UDP 两端需使用相同的多播组、端口、逻辑地址和兼容的报文与载荷格式。网卡由各节点按部署选择。多个域可共用组与端口，报文中的域字段提供隔离。发送和接收的网络参数由域所用后端统一配置，打开 Topic 时只填写消息流名称。原始消息的 `message.address` 提供逻辑地址。

## 通信可靠性

可靠性通过 `publisher(topic, options)` 中的 `publisher_options::delivery` 选择。省略发布者选项时采用 `best_effort`。订阅者配置自己的队列容量，接收匹配地址的消息。同一个 Topic 上的发布者可以请求不同的确认级别。

| 选项 | 成功回执 | 成功保证 |
| --- | --- | --- |
| `best_effort`（默认） | `backend_accepted` | `local` 已完成对当前匹配队列的投递尝试。UDP 已完成该消息所有分片的本地 socket 发送，网络接收仍可能出现丢失、重复或乱序。 |
| `reliable` | `subscribers_enqueued` | 发布时存在匹配且仍接收消息的订阅者，消息在截止时间前进入该集合中的每个订阅队列。应用在订阅回调中按需解析和处理载荷。 |

`local` 支持两种级别。`best_effort` 下，即使没有匹配订阅者，发布也可以成功。订阅队列满时，丢弃发往该队列的新到消息并计数，其他匹配队列继续接收。`reliable` 下，由域一次检查并提交整组匹配队列。没有匹配订阅者时返回 `no_subscribers`，任一队列容量不足时立即返回 `queue_full`，两种情况下均无队列接纳该消息。UDP 支持 `best_effort`，请求 `reliable` 时在打开发布者阶段返回 `qos_not_supported`。

`publish_options::deadline` 可传入基于 `steady_clock` 的截止时间。`reliable` 缺省使用从操作发起算起的 5 秒。`publish` 的回执在成功时有效，含本次发布的消息 ID 和确认级别。再次发布会获得新的消息 ID。超时或取消可能发生在传输已经开始之后，尤其是 UDP 部分分片已经交给 socket 的情况。需要确认业务处理结果时，应用在消息协议中定义处理回执和关联标识。

## API 的阻塞与非阻塞行为

应用通过完成 token 选择 I/O 操作的完成方式。`open`、`reply`、`publish` 和 `close` 省略 token 时使用 `riwo::use_sync`。域创建的端点分别是 `basic_publisher<Exec>` 和 `basic_subscription<Exec>`。指定具体 `Exec` 时，三个类型的 `get_executor()` 都返回构造域时选定的执行器，须在有效句柄上调用。默认别名返回类型擦除后的域 strand。`subscribe_options::executor` 控制订阅消息回调的调度。参见 [Riwo I/O 模型](../../doc/zh_CN/io-model.md)。

| 操作 | 回调完成签名 | 完成边界 |
| --- | --- | --- |
| `domain.open(token)` | `void(riwo::error_code)` | 后端初始化结束，域取得后端能力或启动错误。 |
| `domain.publisher(topic, options)` | 直接返回 `result<publisher>` | 校验域状态、Topic 与 QoS 后创建本地发布句柄。 |
| `domain.subscribe(topic, options, on_message)` | 直接返回 `subscription` | 已提交订阅请求。 |
| `subscription.reply(token)` | `void(riwo::error_code)` | 返回该订阅的注册结果。成功时订阅已可接纳消息。 |
| `publisher.publish(payload, options, token)` | `void(riwo::error_code, publish_receipt)` | 发布已达到所选确认级别，或返回错误。 |
| `publisher.close(token)`、`subscription.close(token)`、`domain.close(token)` | `void(riwo::error_code)` | 对象所负责的协议操作、回调及资源已完成收尾。 |
| `publisher.shutdown()`、`domain.shutdown()` | 直接返回 `void` | 已停止接纳相关新操作。取消与资源释放由 executor 推进。 |

表中带 `options` 的操作可省略选项。订阅句柄保存注册结果，可多次调用 `reply`。注册完成后立即生效，消息回调可以先于 `reply` 的完成通知运行。`subscription.cancel()` 发起撤销，停止接纳新消息并清理排队消息。`subscription.close(token)` 等待注册或注销收尾及在途回调退出。

### 同步与异步 token

| token | 调用方获得的结果 |
| --- | --- |
| 省略或 `riwo::use_sync` | 阻塞调用线程，完成后返回值或 `void`。失败抛出 `std::system_error`。 |
| `riwo::error_code&` 或 `std::error_code&` | 同步完成，通过传入的错误码报告失败。 |
| `riwo::as_expected(riwo::use_sync)` 或 `riwo::as_tuple(riwo::use_sync)` | 同步返回 `riwo::sys_expected<T>` 或错误码与结果的元组。 |
| `riwo::use_awaitable` | 返回 `riwo::awaitable<T>`，`co_await` 挂起协程，失败以异常交付。 |
| 回调、`riwo::use_future`、`riwo::deferred` | 分别提供完成回调、Future 或延迟发起操作。支持项目现有的错误重定向和结果适配器。 |

`open`、`publish` 和 `close` 接受 `riwo::detached`。`reply` 只接受能接收结果的 token。异步的 `open`、`reply` 和 `publish` 支持关联取消槽及 `riwo::redirect_time`。取消或超时会结束对应的 `open` 或 `reply` 等待，已经开始的域初始化和订阅注册会继续。订阅尚在注册时，`cancel()` 或 `close(token)` 会请求取消注册。发布同时指定 `publish_options::deadline` 时，两项时间限制都生效。关闭一经发起，完成通知以资源实际收尾为准。

异步结果按完成处理器的关联 executor 调度。同一域的后端状态与协议操作在该域的 strand 上串行化。不同域可以并发使用，同一对象的发起、取消、关闭、移动和析构应按项目规则串行化。参见 [Core token 约束](../core/operation/token_concepts.h)和 [I/O 发起接口](../core/async_expected.h)。

### 线程与关闭

同步 token 从调用线程等待同一个域操作的结果。Bus 的后端接口只需实现一套异步协议操作。同步调用须从域 strand 外发起，等待期间由其他线程驱动相关 executor。完成依赖订阅回调退出时，等待方也须在该回调之外。可识别的同 strand 同步重入返回 `std::errc::operation_would_block`，需要在 executor 上等待时使用异步 token。对 `use_future` 返回的 Future 调用 `get()` 时，同样要保证相关 executor 能继续运行。

订阅的消息回调在其配置的 executor 上串行执行，缺省使用域的 executor。回调所需状态应在发起订阅前准备好。队列同时限制消息数和载荷字节数。域的诊断回调可报告协议错误、队列丢弃和回调异常。

订阅句柄析构时自动发起撤销。调用 `subscription.detach()` 后，订阅由域继续持有，原句柄还可以显式调用 `cancel()` 或 `close(token)`。句柄销毁后，订阅保持有效直到所在域关闭，回调所需状态须覆盖这段生命周期。

`publisher.shutdown()` 立即停止该发布者接纳新发布，并发起取消在途发布。`domain.shutdown()` 立即停止整个域接纳新操作及消息，并发起撤销端点、取消在途操作及关闭后端。两者都可以重复调用，也可从该域的回调中调用。正在运行的回调可以执行完，后端和取消完成仍由 executor 推进。发布者和域析构时发起相同的关闭流程。

`close(token)` 适用于需要确认所有相关操作和回调都已收尾的场景。`shutdown()` 后仍可调用 `close(token)`，它等待同一次关闭并报告结果。应用在停止 executor 或销毁回调使用的对象前，应先确认相应的收尾已完成。

下面的协程在使用 `local` 的域中订阅和发布文本。`consume_text` 接收 `std::string_view`。

```cpp
co_await domain.open(riwo::use_awaitable);
auto sub = domain.subscribe("status", [](rb::message msg) { consume_text(msg.text()); });
co_await sub.reply(riwo::use_awaitable);
auto pub = domain.publisher("status", {.delivery = rb::reliability::reliable}).value();
auto receipt = co_await pub.publish("ready", riwo::use_awaitable);
```

此处 `receipt.confirmed` 为 `subscribers_enqueued`，表示 `"ready"` 已进入匹配的订阅队列。从同步调用线程发布同一条消息时，使用 `pub.publish("ready")` 或 `pub.publish("ready", riwo::as_expected(riwo::use_sync))`。订阅句柄应留存到接收结束，析构会发起撤销。

## 自定义后端

自定义传输只需派生一个 `backend`，可直接把对象交给域，也可通过工厂让各域创建。发布者与订阅句柄由域创建。同一域的发布者都调用该后端的 `async_publish`，收到的消息统一交回域验证和投递。后端可以在内部按需维护 socket、会话和协议注册。

```cpp
struct capabilities {
    bool reliable_delivery = false;
    std::optional<std::size_t> max_payload_bytes;
};

using status_handler = asio::any_completion_handler<void(error_code)>;
using start_handler = asio::any_completion_handler<void(error_code, capabilities)>;
using send_handler = asio::any_completion_handler<void(error_code, acknowledgement)>;

struct backend_context {
    asio::any_io_executor executor;
    std::string domain_name;
    std::function<result<void>(message, reliability, publish_options)> deliver;
    backend_diagnostic report;
};

class backend {
public:
    virtual ~backend() = default;
    virtual void async_start(backend_context, start_handler) = 0;
    virtual void async_publish(message, reliability, publish_options, send_handler) = 0;
    virtual void async_close(status_handler) = 0;

    virtual void async_subscribe(std::string topic, status_handler);
    virtual void async_unsubscribe(std::string topic, status_handler);
};
```

- `async_start` 接收域的串行 executor 和接收入口，完成时返回错误码和 `capabilities`。域根据能力校验发布者的可靠性要求和消息载荷大小。
- `async_publish` 按指定的可靠性和截止时间执行发送，支持完成处理器的关联取消槽。完成时返回错误码和确认级别，域使用发起时分配的消息 ID 生成发布回执。
- `async_close` 取消并收尾该对象的在途协议操作，包括尚未完成的初始化。关闭完成后后端可以销毁。每个后端操作完成一次，后端在域的串行 executor 上交付完成通知及收到的消息。
- `async_subscribe` 和 `async_unsubscribe` 默认直接成功。需要协议订阅的后端可以覆盖两者。域在该 Topic 的首个订阅者打开和最后一个订阅者撤销时调用，串行处理同一 Topic 的注册与注销。注册成功后订阅才开始接收消息，同一 Topic 的多个应用订阅共享一份协议注册。后端可通过 `async_subscribe` 完成处理器的关联取消槽接收取消请求。

`deliver` 由域提供。它校验收到的域名、Topic 和载荷长度，再按所请求的级别提交给匹配的订阅队列。`local` 直接把待发布的消息传给 `deliver`，用其结果生成回执。`reliable` 的全队列容量检查与提交都由域完成。UDP 在收到完整报文后用 `best_effort` 调用 `deliver`，可通过订阅钩子仅在存在订阅时启用接收资源。自定义后端只有在能兑现各匹配订阅队列接纳的承诺时才声明支持 `reliable`。

## 实现边界与迁移

- 公开入口保持为 `<riwo/bus.h>`，构建开关为 `RIWO_BUILD_BUS`，安装目标为 `Riwo::bus`。适配器的配置和扩展接口位于 [backend/](backend/)。
- 构造 `domain` 后调用成员 `open(token)` 启动后端。总线和域的 `fallback` 分别迁移到默认工厂与域后端对象。配置了不同后端的 Topic 按通信范围拆到相应的域，规则中的可靠性迁移到发布者选项。
- 发布句柄通过 `domain.publisher` 创建。订阅通过 `domain.subscribe` 发起，通过 `subscription.reply(token)` 取得注册结果。自定义后端的虚函数继续采用异步完成处理器。
- 移除公开 Bus API 中的 `topic_spec<T>`、`typed_publisher<T>`、`message_codec<T>`、`schema_id` 和首次打开 Topic 时绑定模式的逻辑。现有类型化调用由应用直接调用原有的序列化逻辑，再用同一个发布接口发送结果。
- UDP 继续使用当前 RBU/1 报文布局。发送时将旧模式字段长度设为零，接收时在协议层校验该字段的长度和分片间一致性，重组后只交付载荷字节。这样现有的 UDP 原始字节与文本节点可继续互通。使用旧模式匹配的类型化节点在通信双方对齐应用载荷格式后共同切换。参见 [当前 UDP 报文实现](backend/udp/wire.cpp)。
- 公开扩展面收敛到 `backend`，现有 `backend_writer`、`backend_reader` 和传入每个订阅的 `delivery_sink` 收敛为后端内部资源和域的统一接收入口。
- 旧版 [Utilities SBUS](../utils/sbus.h) 继续通过原有入口提供发布订阅、UDP 和缓存。新 Bus 的接入按应用逐步迁移。

实现验收覆盖以下场景。

1. 无配置时，每个域都走 `local`。两个独立打开的域使用相同的域名和 Topic 时仍相互隔离。关闭一个域后，另一个域继续收发。
2. 默认工厂变更只作用于此后构造的域，工厂为每个使用它的域创建独立的对象。显式传入后端时跳过默认工厂，同一域内端点共用该对象。覆盖并发首次打开、工厂和初始化错误、首次发起打开后拒绝更换后端。
3. 在同一 Topic 上收发两种不同结构体的编码结果，验证字节在 `local` 与 UDP 间原样传输，应用可按自己的消息类型解析。覆盖直接发送文本、嵌入空字节、移动缓冲、借用缓冲的生命周期、延迟启动的发布，以及 UDP 原始字节和文本的兼容互通。
4. 验证两种成功回执、UDP 拒绝可靠请求、无订阅者、队列满时的丢弃或整组拒绝，以及截止时间和取消。
5. 用一个自定义后端验证工厂和直接传入对象两种用法，以及同 Topic 的多个订阅共用一次协议注册。验证完成通知和订阅回调的 executor 语义，覆盖撤销与投递竞争、初始化中关闭、关闭完成后无订阅回调，以及旧版 SBUS 的回归兼容。
6. 对同一发布和关闭操作验证默认同步、显式 `use_sync`、错误码和 `as_expected`，以及 awaitable、回调、future 与 deferred。覆盖同步调用由独立线程驱动 executor、同 strand 同步调用的错误路径、异步即时失败只完成一次、超时后取消与收尾。
