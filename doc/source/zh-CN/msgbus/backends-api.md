后端为一个域实现消息传输。后端能力决定域可以提供哪些可靠性和通配符订阅行为。本地、UDP、共享内存和 D-Bus 工厂对应不同的进程、主机和平台范围。

## 声明 {#declarations}

### `riwo::msgbus` {#riwo-msgbus-api}

#### `backend` {#backend}

{{signature:riwo.msgbus.backend}}

由域拥有的抽象传输接口。后端必须且只能完成每个已发起操作一次。操作发起、完成和投递都在指定串行执行器上运行；`async_close()` 会取消并排空未完成操作。

#### `status_handler_t` {#status-handler-t}

{{signature:riwo.msgbus.status-handler-t}}

用于报告后端操作最终错误码的完成处理器。必须在后端执行器上且仅调用一次。

#### `start_handler_t` {#start-handler-t}

{{signature:riwo.msgbus.start-handler-t}}

用于完成后端启动，并返回错误或已打开传输所支持能力的处理器。

#### `send_handler_t` {#send-handler-t}

{{signature:riwo.msgbus.send-handler-t}}

用于完成消息发布，并返回错误或后端报告的确认级别的处理器。

#### `deliver_handler_t` {#deliver-handler-t}

{{signature:riwo.msgbus.deliver-handler-t}}

将收到的消息交付给域。如果域无法接收消息，则返回错误。

#### `backend_diagnostic_t` {#backend-diagnostic-t}

{{signature:riwo.msgbus.backend-diagnostic-t}}

接收后端诊断，以及可选的受影响地址和消息 ID。诊断回调不能代替操作完成处理器。

#### `capabilities` {#capabilities}

{{signature:riwo.msgbus.capabilities}}

报告 `async_start()` 返回的可靠投递支持情况、可选最大载荷大小和通配符订阅支持情况。

#### `backend_context` {#backend-context}

{{signature:riwo.msgbus.backend-context}}

向后端提供串行 I/O 执行器、域名、消息投递回调和诊断回调。

#### `backend_ptr` {#backend-ptr}

{{signature:riwo.msgbus.backend-ptr}}

使用 `std::unique_ptr` 拥有后端实现。

用于为每个域创建新后端实例的 `backend_factory` 别名，见域选项和回调参考。

### `riwo::msgbus::backend` {#riwo-msgbus-backend-api}

#### `backend()` {#backend.backend}

{{signature:riwo.msgbus.backend.backend}}

默认构造函数创建接口基类。具体后端派生类通常依赖此构造函数。

#### `~backend()` {#backend.-backend}

{{signature:riwo.msgbus.backend.-backend}}

虚析构函数允许通过 `backend_ptr` 销毁具体后端实现。

#### `async_start` {#backend.async-start}

{{signature:riwo.msgbus.backend.async-start}}

使用域名、串行执行器、投递回调和诊断回调启动传输。完成时返回传输能力或错误。

#### `async_close` {#backend.async-close}

{{signature:riwo.msgbus.backend.async-close}}

停止后端、取消未完成操作并排空完成回调，然后报告关闭完成。

#### `async_publish` {#backend.async-publish}

{{signature:riwo.msgbus.backend.async-publish}}

按请求的可靠性级别和截止时间发送一条消息。完成结果报告后端是否接受此次发布。

#### `async_subscribe` {#backend.async-subscribe}

{{signature:riwo.msgbus.backend.async-subscribe}}

向传输注册主题。声明支持通配符的后端也会收到 `*` 或 `#` 形式的全域注册。

#### `async_unsubscribe` {#backend.async-unsubscribe}

{{signature:riwo.msgbus.backend.async-unsubscribe}}

移除主题注册，并在后端执行器上完成回调。

### `riwo::msgbus::local` {#riwo-msgbus-local-api}

#### `make_backend` {#local.make-backend}

{{signature:riwo.msgbus.local.make-backend}}

创建进程内后端。它适用于同一进程中的端点通信，不需要网络或外部服务。

### `riwo::msgbus::udp` {#riwo-msgbus-udp-api}

#### `config` {#udp.config}

{{signature:riwo.msgbus.udp.config}}

配置 IPv4 多播组和端口、接口选择、多播行为、数据报大小、重组预算和接收速率限制。需要通信的节点必须使用匹配的组播地址和端口。

#### `make_backend` {#udp.make-backend}

{{signature:riwo.msgbus.udp.make-backend}}

使用指定限制或文档默认值创建 UDP 多播后端。UDP 确认后端已接受消息，不提供订阅者队列确认。

### `riwo::msgbus::shm` {#riwo-msgbus-shm-api}

#### `config` {#shm.config}

{{signature:riwo.msgbus.shm.config}}

设置共享内存传输的最大载荷、二次幂队列深度和轮询间隔。

#### `available` {#shm.available}

{{signature:riwo.msgbus.shm.available}}

报告当前构建是否包含适用于当前平台的共享内存实现。选择该后端前应先检查。

#### `make_backend` {#shm.make-backend}

{{signature:riwo.msgbus.shm.make-backend}}

创建共享内存后端。同一域中的节点必须使用匹配的载荷限制和队列深度。

### `riwo::msgbus::dbus` {#riwo-msgbus-dbus-api}

#### `bus_type` {#dbus.bus-type}

{{signature:riwo.msgbus.dbus.bus-type}}

需要互通消息的进程应选择同一条总线。

#### `session` {#dbus.bus-type.session}

{{signature:riwo.msgbus.dbus.bus-type.session}}

选择 D-Bus 后端使用的用户会话总线。

#### `system` {#dbus.bus-type.system}

{{signature:riwo.msgbus.dbus.bus-type.system}}

选择 D-Bus 后端使用的整机系统总线。

#### `config` {#dbus.config}

{{signature:riwo.msgbus.dbus.config}}

选择总线、限制载荷大小，并设置总线暂无可用 I/O 时的轮询间隔。

#### `available` {#dbus.available}

{{signature:riwo.msgbus.dbus.available}}

报告构建时是否支持 D-Bus。打开 D-Bus 后端还要求所选总线可连接。

#### `make_backend` {#dbus.make-backend}

{{signature:riwo.msgbus.dbus.make-backend}}

使用指定总线和限制创建 D-Bus 后端。`RIWO_MSGBUS_DBUS_SUPPORT` CMake 选项控制是否构建该实现。

## 工作流程和边界 {#behavior}

在打开域之前选择后端。读取启动返回的能力，并选择后端支持的可靠性级别。本地后端仅限单个进程，共享内存后端仅限同一主机上兼容的节点，UDP 使用所选网络中的多播，D-Bus 依赖本地总线服务。构建可能不包含可选后端，因此 API 提供 `available()` 时应先调用，并处理后端启动错误。

## 错误 {#errors}

后端启动和异步操作会通过完成结果报告失败。`async_close()` 完成前仍须排空未完成操作。选择可选的共享内存或 D-Bus 实现前，应检查 `available()`；所选传输无法打开时，还应处理启动错误。

## 相关文档 {#related}

- {{page:msgbus.backends}}
- {{page:msgbus.local}}
- {{page:api.msgbus.domain-participant}}
