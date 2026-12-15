## 接口声明 <a name="declarations"></a>

发布接口声明在 `<riwo/msgbus/publisher.h>` 中，注册与投递接口声明在 `<riwo/msgbus/subscription.h>` 中。

#### `riwo::msgbus::concepts::publish_payload` <a name="concepts.publish-payload"></a>

<!-- signature:riwo.msgbus.concepts.publish-payload -->

接受 Riwo 的类字符串输入及可转换为 `std::span<const std::byte>` 的值。发布操作返回前会取得负载字节的所有权。

#### `riwo::msgbus::basic_publisher` <a name="basic-publisher"></a>

<!-- signature:riwo.msgbus.basic-publisher -->

绑定到已打开域的单个主题，仅可移动。发布器可按同一投递策略发送多条消息。

### `riwo::msgbus::basic_publisher` <a name="publisher-subscription-riwo.msgbus.basic-publisher"></a>

#### `riwo::msgbus::basic_publisher::executor_type` <a name="basic-publisher.executor-type"></a>

<!-- signature:riwo.msgbus.basic-publisher.executor-type -->

表示此发布器及其绑定域使用的执行器模板参数。

#### `riwo::msgbus::basic_publisher::executor_t` <a name="basic-publisher.executor-t"></a>

<!-- signature:riwo.msgbus.basic-publisher.executor-t -->

发布器执行器访问器使用的 `executor_type` 别名。

#### `riwo::msgbus::basic_publisher::domain_t` <a name="basic-publisher.domain-t"></a>

<!-- signature:riwo.msgbus.basic-publisher.domain-t -->

表示可持有此发布器主题绑定的域特化类型。

#### `riwo::msgbus::basic_publisher::basic_publisher` <a name="basic-publisher.basic-publisher"></a>

<!-- signature:riwo.msgbus.basic-publisher.basic-publisher -->

构造尚未绑定的发布器。通过 `open()` 将其绑定到已打开的域及主题。

#### `riwo::msgbus::basic_publisher::~basic_publisher` <a name="basic-publisher.-basic-publisher"></a>

<!-- signature:riwo.msgbus.basic-publisher.-basic-publisher -->

析构时请求停止已绑定的发布器。若需确认关闭完成，应显式调用 `close()`。

#### `riwo::msgbus::basic_publisher::basic_publisher`（重载 2） <a name="basic-publisher.basic-publisher.overload-2"></a>

<!-- signature:riwo.msgbus.basic-publisher.basic-publisher.overload-2 -->

将主题绑定及未完成的发布状态转移到新句柄。

#### `riwo::msgbus::basic_publisher::operator =` <a name="basic-publisher.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-publisher.move-assignment -->

接管源绑定之前，先请求关闭当前发布器原有的绑定。

#### `riwo::msgbus::basic_publisher::open` <a name="basic-publisher.open"></a>

<!-- signature:riwo.msgbus.basic-publisher.open -->

将未绑定或已关闭的发布器绑定到已打开域中的主题，并返回 `sys_expected<void>`。后端须支持指定的投递策略。

#### `riwo::msgbus::basic_publisher::close` <a name="basic-publisher.close"></a>

<!-- signature:riwo.msgbus.basic-publisher.close -->

停止接收发布请求。取消未完成发送并关闭端点后，通过令牌报告完成。

#### `riwo::msgbus::basic_publisher::shutdown` <a name="basic-publisher.shutdown"></a>

<!-- signature:riwo.msgbus.basic-publisher.shutdown -->

停止接收发送操作，安排取消未完成的发布，然后立即返回。

#### `riwo::msgbus::basic_publisher::publish` <a name="basic-publisher.publish"></a>

<!-- signature:riwo.msgbus.basic-publisher.publish -->

取得给定字节的所有权，以默认的单次发布选项发送到已绑定主题。完成值为 `publish_receipt`。

#### `riwo::msgbus::basic_publisher::publish`（重载 2） <a name="basic-publisher.publish.overload-2"></a>

<!-- signature:riwo.msgbus.basic-publisher.publish.overload-2 -->

使用显式选项发送自有负载，例如指定 `steady_clock` 上的绝对截止时间。发布器的投递策略仍然生效。

#### `riwo::msgbus::basic_publisher::get_executor` <a name="basic-publisher.get-executor"></a>

<!-- signature:riwo.msgbus.basic-publisher.get-executor -->

返回 `open()` 绑定时从域捕获的执行器。使用 `asio::any_io_executor` 的发布器未绑定时返回空执行器。

#### `riwo::msgbus::publisher` <a name="publisher"></a>

<!-- signature:riwo.msgbus.publisher -->

使用 `asio::any_io_executor` 的默认 `basic_publisher` 特化。

#### `riwo::msgbus::basic_subscription` <a name="basic-subscription"></a>

<!-- signature:riwo.msgbus.basic-subscription -->

管理单个主题或全域通配订阅的注册与投递，仅可移动。接收消息期间应保留此句柄。

### `riwo::msgbus::basic_subscription` <a name="publisher-subscription-riwo.msgbus.basic-subscription"></a>

#### `riwo::msgbus::basic_subscription::executor_type` <a name="basic-subscription.executor-type"></a>

<!-- signature:riwo.msgbus.basic-subscription.executor-type -->

表示此订阅及其绑定域使用的执行器模板参数。

#### `riwo::msgbus::basic_subscription::executor_t` <a name="basic-subscription.executor-t"></a>

<!-- signature:riwo.msgbus.basic-subscription.executor-t -->

订阅执行器访问器使用的 `executor_type` 别名。

#### `riwo::msgbus::basic_subscription::domain_t` <a name="basic-subscription.domain-t"></a>

<!-- signature:riwo.msgbus.basic-subscription.domain-t -->

表示可注册此订阅的域特化类型。

#### `riwo::msgbus::basic_subscription::basic_subscription` <a name="basic-subscription.basic-subscription"></a>

<!-- signature:riwo.msgbus.basic-subscription.basic-subscription -->

构造尚未注册的订阅句柄。传入已打开的域与消息处理器调用 `open()`，即可开始注册。

#### `riwo::msgbus::basic_subscription::~basic_subscription` <a name="basic-subscription.-basic-subscription"></a>

<!-- signature:riwo.msgbus.basic-subscription.-basic-subscription -->

析构时会取消订阅，已调用 `detach()` 的句柄除外。

#### `riwo::msgbus::basic_subscription::basic_subscription`（重载 2） <a name="basic-subscription.basic-subscription.overload-2"></a>

<!-- signature:riwo.msgbus.basic-subscription.basic-subscription.overload-2 -->

将注册状态与句柄的脱离标记转移到目标对象。

#### `riwo::msgbus::basic_subscription::operator =` <a name="basic-subscription.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-subscription.move-assignment -->

先取消目标原有订阅，已脱离的订阅除外，再接管源订阅的注册状态与脱离标记。

#### `riwo::msgbus::basic_subscription::open` <a name="basic-subscription.open"></a>

<!-- signature:riwo.msgbus.basic-subscription.open -->

以默认队列和执行器选项开始注册给定主题。使用默认 detached 令牌时，可用 `wait_registered()` 检查结果。

#### `riwo::msgbus::basic_subscription::open`（重载 2） <a name="basic-subscription.open.overload-2"></a>

<!-- signature:riwo.msgbus.basic-subscription.open.overload-2 -->

用给定的队列限制及回调执行器开始注册。操作拥有转换后的主题和移入的处理器，打开完成前应保持句柄有效。

#### `riwo::msgbus::basic_subscription::close` <a name="basic-subscription.close"></a>

<!-- signature:riwo.msgbus.basic-subscription.close -->

停止投递，待注销且当前正在执行的回调结束后报告完成。

#### `riwo::msgbus::basic_subscription::cancel` <a name="basic-subscription.cancel"></a>

<!-- signature:riwo.msgbus.basic-subscription.cancel -->

停止投递并请求异步清理，无需等待注销完成或当前回调结束。

#### `riwo::msgbus::basic_subscription::detach` <a name="basic-subscription.detach"></a>

<!-- signature:riwo.msgbus.basic-subscription.detach -->

使此句柄的析构不取消订阅。订阅会继续投递，直到被显式取消或所在域关闭。

#### `riwo::msgbus::basic_subscription::wait_registered` <a name="basic-subscription.wait-registered"></a>

<!-- signature:riwo.msgbus.basic-subscription.wait-registered -->

报告 `open()` 启动的注册结果，可重复查询。若打开操作尚未创建注册状态，则返回 `operation_aborted`。

#### `riwo::msgbus::basic_subscription::dropped_messages` <a name="basic-subscription.dropped-messages"></a>

<!-- signature:riwo.msgbus.basic-subscription.dropped-messages -->

返回此订阅因队列已满而丢弃的消息数。未绑定的句柄返回零。

#### `riwo::msgbus::basic_subscription::get_executor` <a name="basic-subscription.get-executor"></a>

<!-- signature:riwo.msgbus.basic-subscription.get-executor -->

返回从域捕获的执行器。若需在其他执行器上运行消息回调，应在打开时设置 `subscribe_options::executor`。

#### `riwo::msgbus::subscription` <a name="subscription"></a>

<!-- signature:riwo.msgbus.subscription -->

使用 `asio::any_io_executor` 的默认 `basic_subscription` 特化，也是简易 API 返回的订阅句柄。

## 使用方式 <a name="behavior"></a>

可在已打开的域上绑定发布器，也可通过 `participant::publisher()` 取得发布器。投递策略在绑定主题时设定。发布操作在返回前取得负载字节的所有权，包括使用延迟启动令牌时。根据回执中的确认类型，区分后端已接受与消息已进入订阅队列。

如果后续发送依赖用 detached 令牌启动的订阅，应先通过 `wait_registered()` 确认注册。消息回调默认在域执行器上运行。通过 `subscribe_options::executor` 可选择其他回调执行器，同一订阅的回调仍按顺序执行。按消费者的处理能力设置 `queue_messages` 与 `queue_bytes`，并观察 `dropped_messages()`。调用 `close()` 可等待注销和当前回调结束。

## 错误与取消 <a name="errors"></a>

打开发布器可能报告 `errc::invalid_topic` 或 `errc::qos_not_supported`。发送可能因负载过大、超时或取消而报告 `errc::message_too_large`、`timed_out` 或 `operation_aborted`。订阅缺少回调或队列限制为零时，注册报告 `errc::invalid_configuration`。后端不支持通配订阅时报告 `operation_not_supported`。默认 `use_sync_t` 会将完成错误转换为 `riwo::system_error`。调用方也可通过错误码令牌或异步令牌取得错误。

## 相关页面 <a name="related"></a>
[Msgbus 概览](../modules/msgbus-index.md)、[发布与订阅教程](publish-subscribe.md)、[简易 API 示例](simple.md)和 [topic state 示例](topic-state-example.md)。
