## 接口声明 <a name="declarations"></a>

域和进程默认设置声明在 `<riwo/msgbus/domain.h>` 中，端点工厂声明在 `<riwo/msgbus/participant.h>` 中。

#### `riwo::msgbus::message_handler_t` <a name="message-handler-t"></a>

<!-- signature:riwo.msgbus.message-handler-t -->

单条接收消息 `message` 的类型擦除处理器。传入可复制构造的可调用对象。协程处理器挂起时，同一订阅的下一条消息会等待当前回调完成。

#### `riwo::msgbus::basic_domain` <a name="basic-domain"></a>

<!-- signature:riwo.msgbus.basic-domain -->

拥有后端，并管理绑定端点的生命周期。应先打开域，再打开发布器或注册订阅。

### `riwo::msgbus::basic_domain` <a name="domain-participant-riwo.msgbus.basic-domain"></a>

#### `riwo::msgbus::basic_domain::executor_type` <a name="basic-domain.executor-type"></a>

<!-- signature:riwo.msgbus.basic-domain.executor-type -->

表示执行器模板参数。默认的类型擦除特化保存代表域 strand 的执行器。

#### `riwo::msgbus::basic_domain::executor_t` <a name="basic-domain.executor-t"></a>

<!-- signature:riwo.msgbus.basic-domain.executor-t -->

用于域成员签名的 `executor_type` 别名。

#### `riwo::msgbus::basic_domain::basic_domain` <a name="basic-domain.basic-domain"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain -->

在兼容的执行器或执行上下文上构造尚未打开的具名域。可通过 `domain_options` 安装诊断回调。

#### `riwo::msgbus::basic_domain::basic_domain`（重载 2） <a name="basic-domain.basic-domain.overload-2"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-2 -->

使用当前 Riwo I/O 执行器构造尚未打开的具名域。

#### `riwo::msgbus::basic_domain::basic_domain`（重载 3） <a name="basic-domain.basic-domain.overload-3"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-3 -->

用给定的兼容执行器和当前 `default_domain()` 域名构造尚未打开的域。

#### `riwo::msgbus::basic_domain::basic_domain`（重载 4） <a name="basic-domain.basic-domain.overload-4"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-4 -->

使用当前 Riwo I/O 执行器及进程默认域名构造尚未打开的域。

#### `riwo::msgbus::basic_domain::~basic_domain` <a name="basic-domain.-basic-domain"></a>

<!-- signature:riwo.msgbus.basic-domain.-basic-domain -->

请求关闭并释放句柄。应用需要确认清理完成时，应在析构前调用 `close()`。

#### `riwo::msgbus::basic_domain::basic_domain`（重载 5） <a name="basic-domain.basic-domain.overload-5"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-5 -->

转移域状态的所有权，包括后端与端点绑定。简易 API 的注册随域状态移动。

#### `riwo::msgbus::basic_domain::operator =` <a name="basic-domain.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-domain.move-assignment -->

请求关闭目标对象原先的域状态，再转移源域状态并返回 `*this`。

#### `riwo::msgbus::basic_domain::open` <a name="basic-domain.open"></a>

<!-- signature:riwo.msgbus.basic-domain.open -->

启动配置好的后端，并报告启动结果。打开操作开始后，`set_backend()` 无法再替换后端。

#### `riwo::msgbus::basic_domain::close` <a name="basic-domain.close"></a>

<!-- signature:riwo.msgbus.basic-domain.close -->

停止接收操作，并在取消与后端清理完成后交付结果。已记录的关闭失败通过完成错误报告。

#### `riwo::msgbus::basic_domain::shutdown` <a name="basic-domain.shutdown"></a>

<!-- signature:riwo.msgbus.basic-domain.shutdown -->

停止接收新操作，安排取消与清理，无完成结果。

#### `riwo::msgbus::basic_domain::set_backend` <a name="basic-domain.set-backend"></a>

<!-- signature:riwo.msgbus.basic-domain.set-backend -->

将非空后端的所有权移入域。应在启动 `open()` 前调用。

#### `riwo::msgbus::basic_domain::endpoint_binding` <a name="basic-domain.endpoint-binding"></a>

<!-- signature:riwo.msgbus.basic-domain.endpoint-binding -->

捕获域状态与执行器用于绑定端点，也适用于延迟启动的打开操作。

#### `riwo::msgbus::basic_domain::get_executor` <a name="basic-domain.get-executor"></a>

<!-- signature:riwo.msgbus.basic-domain.get-executor -->

按值返回域的执行器。默认的类型擦除特化通过该执行器提供域 strand。

#### `riwo::msgbus::domain` <a name="domain"></a>

<!-- signature:riwo.msgbus.domain -->

使用 `asio::any_io_executor` 的默认 `basic_domain` 特化。简易 API 的注册表接受该特化。

#### `riwo::msgbus::set_default_domain` <a name="set-default-domain"></a>

<!-- signature:riwo.msgbus.set-default-domain -->

设置进程默认域名，供未指定域名的构造函数和域名为空的简易 API 地址使用。域名无效时抛出 `riwo::invalid_argument`。

#### `riwo::msgbus::set_default_domain`（重载 2） <a name="set-default-domain.overload-2"></a>

<!-- signature:riwo.msgbus.set-default-domain.overload-2 -->

将字符用作单字符默认域名，校验规则与字符串视图重载相同。

#### `riwo::msgbus::default_domain` <a name="default-domain"></a>

<!-- signature:riwo.msgbus.default-domain -->

返回当前进程默认域名的副本，初始值为 `default`。

#### `riwo::msgbus::set_default_backend` <a name="set-default-backend"></a>

<!-- signature:riwo.msgbus.set-default-backend -->

替换后续构造的域所采用的工厂。传入空工厂时返回 `errc::invalid_configuration`。

#### `riwo::msgbus::basic_participant` <a name="basic-participant"></a>

<!-- signature:riwo.msgbus.basic-participant -->

拥有一个域，可在该域上打开发布器、订阅和主题状态端点。

### `riwo::msgbus::basic_participant` <a name="domain-participant-riwo.msgbus.basic-participant"></a>

#### `riwo::msgbus::basic_participant::executor_type` <a name="basic-participant.executor-type"></a>

<!-- signature:riwo.msgbus.basic-participant.executor-type -->

表示参与者的域和端点类型共用的执行器模板参数。

#### `riwo::msgbus::basic_participant::executor_t` <a name="basic-participant.executor-t"></a>

<!-- signature:riwo.msgbus.basic-participant.executor-t -->

用于参与者公开签名的 `executor_type` 别名。

#### `riwo::msgbus::basic_participant::domain_t` <a name="basic-participant.domain-t"></a>

<!-- signature:riwo.msgbus.basic-participant.domain-t -->

表示此参与者拥有的执行器特定域类型。

#### `riwo::msgbus::basic_participant::publisher_t` <a name="basic-participant.publisher-t"></a>

<!-- signature:riwo.msgbus.basic-participant.publisher-t -->

表示 `publisher()` 返回的发布器句柄类型。

#### `riwo::msgbus::basic_participant::subscription_t` <a name="basic-participant.subscription-t"></a>

<!-- signature:riwo.msgbus.basic-participant.subscription-t -->

表示 `subscribe()` 创建的订阅句柄类型。

#### `riwo::msgbus::basic_participant::authority_t` <a name="basic-participant.authority-t"></a>

<!-- signature:riwo.msgbus.basic-participant.authority-t -->

表示为主题状态绑定持有权威值的端点句柄类型。

#### `riwo::msgbus::basic_participant::replica_t` <a name="basic-participant.replica-t"></a>

<!-- signature:riwo.msgbus.basic-participant.replica-t -->

表示跟踪主题状态绑定所同步值的副本句柄类型。

#### `riwo::msgbus::basic_participant::basic_participant` <a name="basic-participant.basic-participant"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant -->

使用给定的执行器或执行上下文构造参与者，并创建尚未打开的具名域。

#### `riwo::msgbus::basic_participant::basic_participant`（重载 2） <a name="basic-participant.basic-participant.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-2 -->

使用给定域名和当前 Riwo I/O 执行器构造参与者。

#### `riwo::msgbus::basic_participant::basic_participant`（重载 3） <a name="basic-participant.basic-participant.overload-3"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-3 -->

使用给定的兼容执行器和进程当前默认域名构造参与者。

#### `riwo::msgbus::basic_participant::basic_participant`（重载 4） <a name="basic-participant.basic-participant.overload-4"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-4 -->

使用当前 Riwo I/O 执行器及默认域名构造参与者。创建端点前应调用 `open()`。

#### `riwo::msgbus::basic_participant::~basic_participant` <a name="basic-participant.-basic-participant"></a>

<!-- signature:riwo.msgbus.basic-participant.-basic-participant -->

销毁自有域，并请求清理绑定到该域的端点。应用需要关闭结果时，应先等待 `close()` 完成。

#### `riwo::msgbus::basic_participant::basic_participant`（重载 5） <a name="basic-participant.basic-participant.overload-5"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-5 -->

将自有域移入新参与者，保留现有端点所使用的状态。

#### `riwo::msgbus::basic_participant::operator =` <a name="basic-participant.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-participant.move-assignment -->

用源参与者的域替换当前参与者的域，并请求关闭被替换的状态。

#### `riwo::msgbus::basic_participant::open` <a name="basic-participant.open"></a>

<!-- signature:riwo.msgbus.basic-participant.open -->

打开自有域，通过所选令牌报告完成。启动成功后再创建活动端点。

#### `riwo::msgbus::basic_participant::close` <a name="basic-participant.close"></a>

<!-- signature:riwo.msgbus.basic-participant.close -->

关闭自有域，在后端与端点清理完成后交付结果。

#### `riwo::msgbus::basic_participant::shutdown` <a name="basic-participant.shutdown"></a>

<!-- signature:riwo.msgbus.basic-participant.shutdown -->

立即请求关闭自有域。可使用 `close()` 确认清理完成。

#### `riwo::msgbus::basic_participant::publisher` <a name="basic-participant.publisher"></a>

<!-- signature:riwo.msgbus.basic-participant.publisher -->

在给定主题上使用此域的后端打开仅可移动的发布器。取用句柄前应检查 `sys_expected`。

#### `riwo::msgbus::basic_participant::subscribe` <a name="basic-participant.subscribe"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe -->

使用默认订阅选项订阅此域的全部主题。默认 detached 令牌会在注册完成前返回句柄。

#### `riwo::msgbus::basic_participant::subscribe`（重载 2） <a name="basic-participant.subscribe.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe.overload-2 -->

订阅全部主题，可通过 `options` 指定队列限制或回调执行器。

#### `riwo::msgbus::basic_participant::subscribe`（重载 3） <a name="basic-participant.subscribe.overload-3"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe.overload-3 -->

使用默认选项订阅指定主题。后端支持通配订阅时，传入 `*` 或 `#` 可订阅全部主题。

#### `riwo::msgbus::basic_participant::subscribe`（重载 4） <a name="basic-participant.subscribe.overload-4"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe.overload-4 -->

用给定的队列与回调执行器选项订阅指定主题。非 detached 令牌在注册成功后接收句柄。

#### `riwo::msgbus::basic_participant::authority_state` <a name="basic-participant.authority-state"></a>

<!-- signature:riwo.msgbus.basic-participant.authority-state -->

用给定绑定与选项打开主题状态权威端点。打开成功后，所选令牌接收句柄。

#### `riwo::msgbus::basic_participant::authority_state`（重载 2） <a name="basic-participant.authority-state.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.authority-state.overload-2 -->

在给定的主题状态绑定上，用默认权威端点选项打开端点。

#### `riwo::msgbus::basic_participant::replica_state` <a name="basic-participant.replica-state"></a>

<!-- signature:riwo.msgbus.basic-participant.replica-state -->

使用给定副本选项在绑定上打开副本。成功时完成结果携带打开的句柄。

#### `riwo::msgbus::basic_participant::replica_state`（重载 2） <a name="basic-participant.replica-state.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.replica-state.overload-2 -->

使用传入的标识符打开副本，其余副本选项使用默认值。

#### `riwo::msgbus::basic_participant::set_backend` <a name="basic-participant.set-backend"></a>

<!-- signature:riwo.msgbus.basic-participant.set-backend -->

在 `open()` 开始前为自有域安装替换后端，并返回配置结果。

#### `riwo::msgbus::basic_participant::domain` <a name="basic-participant.domain"></a>

<!-- signature:riwo.msgbus.basic-participant.domain -->

返回自有域的只读借用引用。可用它将其他端点绑定到同一后端与生命周期。

#### `riwo::msgbus::basic_participant::get_executor` <a name="basic-participant.get-executor"></a>

<!-- signature:riwo.msgbus.basic-participant.get-executor -->

返回参与者自有域的执行器。

#### `riwo::msgbus::participant` <a name="participant"></a>

<!-- signature:riwo.msgbus.participant -->

使用 `asio::any_io_executor` 的默认 `basic_participant` 特化，可注册到简易 API。

## 使用方式 <a name="behavior"></a>

应在构造依赖进程默认值的域之前设置默认值。域在构造时取得后端工厂，默认使用本地后端。只需为某个域指定其他后端时，在 `open()` 前调用 `set_backend()`。

等待 `open()` 成功后再创建端点。参与者拥有自己的域，并通过 `domain()` 返回借用引用。可用该引用绑定共享同一后端的其他端点。操作未完成时应保持拥有者和执行器有效。退出时，用 `close()` 等待清理完成，或通过 `shutdown()` 停止新操作并安排清理。

## 错误与取消 <a name="errors"></a>

名称无效或执行器不可用时，构造域可能抛出携带 `errc::invalid_configuration` 的 `riwo::system_error`。打开时工厂抛出异常或没有创建出后端会报告 `errc::backend_unavailable`。对尚未打开的域执行端点操作会报告 `not_connected`，关闭域可能使未完成的操作返回 `operation_aborted`。在域的 strand 内应使用异步令牌，同步调用会报告 `operation_would_block`。

## 相关页面 <a name="related"></a>
[Msgbus 概览](../modules/msgbus-index.md)、[发布与订阅教程](publish-subscribe.md)、[简易 API 示例](simple.md)和 [topic state 示例](topic-state-example.md)。
