## 声明 <a name="declarations"></a>

以下类型用于设置投递保证和订阅队列大小，并区分操作失败与诊断事件。

#### `riwo::msgbus::concepts::callback_for` <a name="concepts.callback-for"></a>

<!-- signature:riwo.msgbus.concepts.callback-for -->

要求回调可复制构造，且可作为左值用指定参数类型调用。返回值是否兼容由 `callback_handler::is_handler_v` 单独检查。

#### `riwo::msgbus::callback_type` <a name="callback-type"></a>

<!-- signature:riwo.msgbus.callback-type -->

区分直接返回结果的回调与返回 awaitable 的回调。用 `type()` 查看已存回调的类别。

### `riwo::msgbus::callback_type` <a name="options-callback-errors-riwo.msgbus.callback-type"></a>

#### `riwo::msgbus::callback_type::sync` <a name="callback-type.sync"></a>

<!-- signature:riwo.msgbus.callback-type.sync -->

已存回调直接返回。签名的返回类型为 `void` 时，处理器会立即执行回调并返回空 awaitable。

#### `riwo::msgbus::callback_type::async` <a name="callback-type.async"></a>

<!-- signature:riwo.msgbus.callback-type.async -->

已存回调返回 awaitable。应在相应的执行器上运行返回的 awaitable，并让处理器存活到执行结束。

#### `riwo::msgbus::callback_handler` <a name="callback-handler"></a>

<!-- signature:riwo.msgbus.callback-handler -->

声明回调包装器。用 `callback_handler<Result(Args...)>` 指定完整函数签名，也可用 `callback_handler<Args...>` 简写无返回值的签名。

#### `riwo::msgbus::callback_handler` (函数签名特化) <a name="callback-handler.overload-2"></a>

<!-- signature:riwo.msgbus.callback-handler.overload-2 -->

拥有与指定函数签名匹配的同步回调或返回 awaitable 的回调。异步执行所需的按值参数存放在协程帧中。执行完成前，应保持包装器以及它借用的状态有效。

#### `riwo::msgbus::callback_handler<Result(Args...)>::sync_t` <a name="callback-handler-result-args-variadic-.sync-t"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.sync-t -->

对接收 `Args...` 并直接返回 `Result` 的回调做类型擦除。

#### `riwo::msgbus::callback_handler<Result(Args...)>::async_t` <a name="callback-handler-result-args-variadic-.async-t"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.async-t -->

对接收 `Args...` 并返回 `awaitable<Result>` 的回调做类型擦除。

#### `riwo::msgbus::callback_handler<Result(Args...)>::call_arg_t` <a name="callback-handler-result-args-variadic-.call-arg-t"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.call-arg-t -->

当 `Result` 为 `void` 时，调用入口以常量引用接收按值声明的参数。其他签名保留参数类型。引用参数仍指向调用方拥有的状态。

#### `riwo::msgbus::callback_handler<Result(Args...)>::is_handler_v` <a name="callback-handler-result-args-variadic-.is-handler-v"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.is-handler-v -->

检查参数是否为该签名接受的可复制回调。非 `void` 签名要求直接返回值或等待到的值可转换为 `Result`。转换构造函数排除包装器自身的类型。

#### `riwo::msgbus::callback_handler<Result(Args...)>::callback_handler` <a name="callback-handler-result-args-variadic-.callback-handler"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.callback-handler -->

构造空包装器。调用前可通过 `operator bool()` 检查是否已安装回调。

#### `riwo::msgbus::callback_handler<Result(Args...)>::callback_handler` (空指针构造) <a name="callback-handler-result-args-variadic-.callback-handler.overload-2"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.callback-handler.overload-2 -->

从 `nullptr` 构造空包装器，不抛出异常。

#### `riwo::msgbus::callback_handler<Result(Args...)>::callback_handler` (从回调构造) <a name="callback-handler-result-args-variadic-.callback-handler.overload-3"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.callback-handler.overload-3 -->

复制或移动传入的回调。回调返回 awaitable 时选择异步形式。传入空 `std::function` 时包装器仍为空。

#### `riwo::msgbus::callback_handler<Result(Args...)>::operator()` <a name="callback-handler-result-args-variadic-.call-operator"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.call-operator -->

执行已存回调。签名的返回类型非 `void` 时，即使回调同步返回，也应等待返回的 `awaitable<Result>`。同步的 `void` 回调立即运行，并返回空 awaitable。调用前应确认包装器非空。

#### `riwo::msgbus::callback_handler<Result(Args...)>::operator bool` <a name="callback-handler-result-args-variadic-.bool-conversion"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.bool-conversion -->

同步或异步回调中已保存可调用目标时返回 true。

#### `riwo::msgbus::callback_handler<Result(Args...)>::type` <a name="callback-handler-result-args-variadic-.type"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.type -->

已存回调返回 awaitable 时返回 `async`，其他情况返回 `sync`。空包装器也会返回 `sync`，应通过布尔转换检查能否调用。

#### `riwo::msgbus::callback_handler` (无返回值的简写) <a name="callback-handler.overload-3"></a>

<!-- signature:riwo.msgbus.callback-handler.overload-3 -->

`callback_handler<void(Args...)>` 的简写。继承该包装器的调用、是否存在回调和回调类别查询。

### `riwo::msgbus::callback_handler` <a name="options-callback-errors-riwo.msgbus.callback-handler"></a>

#### `riwo::msgbus::callback_handler::is_handler_v` <a name="callback-handler.is-handler-v"></a>

<!-- signature:riwo.msgbus.callback-handler.is-handler-v -->

使用 `void` 签名包装器的约束检查回调是否兼容。排除简写包装器自身，使其仍可正常复制或移动。

#### `riwo::msgbus::callback_handler::callback_handler` <a name="callback-handler.callback-handler"></a>

<!-- signature:riwo.msgbus.callback-handler.callback-handler -->

默认构造不含回调的 `void` 签名包装器。

#### `riwo::msgbus::callback_handler::callback_handler` (空指针构造) <a name="callback-handler.callback-handler.overload-2"></a>

<!-- signature:riwo.msgbus.callback-handler.callback-handler.overload-2 -->

将 `nullptr` 转交给 `void` 签名包装器，构造空处理器。

#### `riwo::msgbus::callback_handler::callback_handler` (从回调构造) <a name="callback-handler.callback-handler.overload-3"></a>

<!-- signature:riwo.msgbus.callback-handler.callback-handler.overload-3 -->

将兼容的回调转交给 `void` 签名包装器保存。回调可以直接返回，也可以返回 awaitable，其结果会被舍弃。

#### `riwo::msgbus::errc` <a name="errc"></a>

<!-- signature:riwo.msgbus.errc -->

标识端点配置、消息投递、后端诊断与主题状态操作中的 Msgbus 专用错误。可将操作错误码与 Msgbus 类别中的枚举值比较。

### `riwo::msgbus::errc` <a name="options-callback-errors-riwo.msgbus.errc"></a>

#### `riwo::msgbus::errc::invalid_configuration` <a name="errc.invalid-configuration"></a>

<!-- signature:riwo.msgbus.errc.invalid-configuration -->

选项或端点配置无效，例如订阅队列上限为零、投递模式无法识别，或在域配置冻结后尝试替换后端。

#### `riwo::msgbus::errc::invalid_topic` <a name="errc.invalid-topic"></a>

<!-- signature:riwo.msgbus.errc.invalid-topic -->

创建发布者或注册订阅时拒绝了主题名。普通主题使用斜杠分隔的非空段，不能以斜杠开头或结尾。

#### `riwo::msgbus::errc::message_too_large` <a name="errc.message-too-large"></a>

<!-- signature:riwo.msgbus.errc.message-too-large -->

消息负载超过后端公布的字节上限。域可以在将消息交给后端前拒绝它。

#### `riwo::msgbus::errc::qos_not_supported` <a name="errc.qos-not-supported"></a>

<!-- signature:riwo.msgbus.errc.qos-not-supported -->

所选后端不支持请求的可靠性。可选择 `best_effort`，也可改用支持可靠投递的后端。

#### `riwo::msgbus::errc::queue_full` <a name="errc.queue-full"></a>

<!-- signature:riwo.msgbus.errc.queue-full -->

后端或订阅队列无法接收消息。进程内队列满时，可靠发布可能失败，尽力投递则可能丢弃消息并报告诊断。

#### `riwo::msgbus::errc::no_subscribers` <a name="errc.no-subscribers"></a>

<!-- signature:riwo.msgbus.errc.no-subscribers -->

进程内可靠发布没有找到仍可接收消息的匹配订阅。

#### `riwo::msgbus::errc::backend_unavailable` <a name="errc.backend-unavailable"></a>

<!-- signature:riwo.msgbus.errc.backend-unavailable -->

域在启动时无法取得后端，例如已配置的工厂返回空指针或抛出异常。

#### `riwo::msgbus::errc::invalid_message` <a name="errc.invalid-message"></a>

<!-- signature:riwo.msgbus.errc.invalid-message -->

后端拒绝了入站消息的结构或地址，例如解出的主题不符合其校验规则。

#### `riwo::msgbus::errc::callback_failed` <a name="errc.callback-failed"></a>

<!-- signature:riwo.msgbus.errc.callback-failed -->

用户回调抛出异常，或其 awaitable 以异常结束。订阅投递会报告诊断信息，主题状态操作也可能将其报告为操作错误。

#### `riwo::msgbus::errc::rate_limited` <a name="errc.rate-limited"></a>

<!-- signature:riwo.msgbus.errc.rate-limited -->

UDP 接收路径上某个发送端的接收速率超过配置，因而报告限速诊断。

#### `riwo::msgbus::errc::reassembly_limit` <a name="errc.reassembly-limit"></a>

<!-- signature:riwo.msgbus.errc.reassembly-limit -->

UDP 接收器无法再分配容量来重组尚未收齐的消息分片。

#### `riwo::msgbus::errc::state_no_draft` <a name="errc.state-no-draft"></a>

<!-- signature:riwo.msgbus.errc.state-no-draft -->

副本尚未创建本地主题状态草稿就尝试提交。

#### `riwo::msgbus::errc::state_needs_rebase` <a name="errc.state-needs-rebase"></a>

<!-- signature:riwo.msgbus.errc.state-needs-rebase -->

草稿缺少显式基准版本，或需要对照新基准复核。请先调整草稿基准，再重试提交。

#### `riwo::msgbus::errc::state_commit_in_progress` <a name="errc.state-commit-in-progress"></a>

<!-- signature:riwo.msgbus.errc.state-commit-in-progress -->

副本已有待处理的主题状态提交。应先确认该提交的结果，再发起下一次提交。

#### `riwo::msgbus::errc::state_no_pending_commit` <a name="errc.state-no-pending-commit"></a>

<!-- signature:riwo.msgbus.errc.state-no-pending-commit -->

尝试确认上次提交结果时，没有找到待处理的提交记录。

#### `riwo::msgbus::errc::state_generation_mismatch` <a name="errc.state-generation-mismatch"></a>

<!-- signature:riwo.msgbus.errc.state-generation-mismatch -->

操作预期的权威端代次与实际代次不符。使用绑定到该代次的状态前，应先刷新副本。

#### `riwo::msgbus::errc::state_superseded` <a name="errc.state-superseded"></a>

<!-- signature:riwo.msgbus.errc.state-superseded -->

等待所观察版本达到指定应用状态时，更新的确认修订版已取代它。

#### `riwo::msgbus::errc::state_apply_failed` <a name="errc.state-apply-failed"></a>

<!-- signature:riwo.msgbus.errc.state-apply-failed -->

所请求的主题状态修订版在设备上应用失败。可查看返回的状态快照了解失败状态。

#### `riwo::msgbus::errc::state_version_unavailable` <a name="errc.state-version-unavailable"></a>

<!-- signature:riwo.msgbus.errc.state-version-unavailable -->

所请求的权威端版本已不再有效，或副本的提交序号已耗尽。

#### `riwo::msgbus::errc::state_storage_failed` <a name="errc.state-storage-failed"></a>

<!-- signature:riwo.msgbus.errc.state-storage-failed -->

读取或保存主题状态记录失败。后续操作成功前，可能需要先恢复存储中的状态。

#### `riwo::msgbus::errc::state_protocol_error` <a name="errc.state-protocol-error"></a>

<!-- signature:riwo.msgbus.errc.state-protocol-error -->

主题状态线路记录或恢复出的记录与预期协议格式或绑定不符。

#### `riwo::msgbus::error_category` <a name="error-category"></a>

<!-- signature:riwo.msgbus.error-category -->

返回进程级 Msgbus error category。

#### `riwo::msgbus::make_error_code` <a name="make-error-code"></a>

<!-- signature:riwo.msgbus.make-error-code -->

将枚举值转换为 Msgbus error category，供调用方按常规方式比较 error code。

#### `std::is_error_code_enum` (std::is_error_code_enum) <a name="std.is-error-code-enum"></a>

<!-- signature:riwo.msgbus.std.is-error-code-enum -->

将 `riwo::msgbus::errc` 标记为错误码枚举，以支持标准库通过 `make_error_code` 转换。

#### `boost::system::is_error_code_enum` (boost::system::is_error_code_enum) <a name="boost.system.is-error-code-enum"></a>

<!-- signature:riwo.msgbus.boost.system.is-error-code-enum -->

Riwo 使用 Boost.Asio 构建并采用 Boost.System 错误码时，提供相应的隐式错误码转换。

#### `riwo::msgbus::reliability` <a name="reliability"></a>

<!-- signature:riwo.msgbus.reliability -->

为单个发布者选择投递策略。请求 `reliable` 前，应检查后端的 `reliable_delivery` 能力。

### `riwo::msgbus::reliability` <a name="options-callback-errors-riwo.msgbus.reliability"></a>

#### `riwo::msgbus::reliability::best_effort` <a name="reliability.best-effort"></a>

<!-- signature:riwo.msgbus.reliability.best-effort -->

默认模式。后端可在尚未确认匹配订阅者时接受发布，订阅队列满时也可能丢弃这次投递。

#### `riwo::msgbus::reliability::reliable` <a name="reliability.reliable"></a>

<!-- signature:riwo.msgbus.reliability.reliable -->

请求后端提供可靠投递。进程内后端先为匹配队列预留空间，再将消息入队；成功时报告 `subscribers_enqueued`。它不会等待订阅回调执行完毕。

#### `riwo::msgbus::diagnostic_event` <a name="diagnostic-event"></a>

<!-- signature:riwo.msgbus.diagnostic-event -->

携带错误码、可选地址和可选消息 ID。两个可选字段应分别检查，因为后端或域错误也可能在单条消息投递之外发生。

#### `riwo::msgbus::backend_factory` <a name="backend-factory"></a>

<!-- signature:riwo.msgbus.backend-factory -->

用于打开尚未拥有后端的域的可复制工厂。应返回新的 `std::unique_ptr<backend>`。返回空指针或抛出异常时，会报告 `backend_unavailable`。

#### `riwo::msgbus::domain_options` <a name="domain-options"></a>

<!-- signature:riwo.msgbus.domain-options -->

设置域的可选诊断处理函数。Msgbus 将事件投递到域的串行执行器，因此处理函数宜快速返回，耗时工作可移到其他执行器。

#### `riwo::msgbus::publisher_options` <a name="publisher-options"></a>

<!-- signature:riwo.msgbus.publisher-options -->

创建发布者时设置其投递策略。默认为 `reliability::best_effort`。请求后端不支持的可靠投递时，发布者创建失败。

#### `riwo::msgbus::publish_options` <a name="publish-options"></a>

<!-- signature:riwo.msgbus.publish-options -->

为一次发布设置可选的 `steady_clock` 绝对截止时间。未指定时，可靠发布采用从提交起五秒的截止时间。

#### `riwo::msgbus::subscribe_options` <a name="subscribe-options"></a>

<!-- signature:riwo.msgbus.subscribe-options -->

选择回调执行器并设定单个订阅的队列上限。默认使用域的串行执行器，队列最多包含 256 条消息和 4 MiB 负载。注册时两个队列上限都必须大于零。

## 使用方式 <a name="behavior"></a>

创建发布者时选择投递策略，提交单条消息时设置截止时间。检查回执的确认级别，确定后端实际确认了什么。接收端可独立选择回调执行器和订阅队列上限，域内的后端操作仍在域的串行执行器上处理。

订阅会让消息存活到异步回调完成。回调若将借用的消息数据交给其他任务，应在回调结束前复制所需内容。可通过域的诊断处理函数查看被丢弃的尽力投递、后端错误和回调失败。

## 错误与取消 <a name="errors"></a>

后端无法提供请求的可靠性时，创建发布者可能返回 `qos_not_supported`。发布超过截止时间、负载超出后端限制，或可靠的进程内投递无法入队时，操作会失败，无法提供有效回执。尽力投递的丢弃和订阅回调异常可通过诊断查看。端点或域正在关闭时，待处理操作可能以 `asio::error::operation_aborted` 完成。

## 参见 <a name="related"></a>
[Msgbus 概览](../modules/msgbus-index.md)、[发布与订阅教程](publish-subscribe.md)、[简易 API 示例](simple.md)和 [topic state 示例](topic-state-example.md)。
