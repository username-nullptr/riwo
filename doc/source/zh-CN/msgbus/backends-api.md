后端为一个域实现消息传输。后端能力决定域可以提供哪些可靠性和通配符订阅行为。本地、UDP、共享内存和 D-Bus 工厂对应不同的进程、主机和平台范围。

## 声明 <a name="declarations"></a>

### `riwo::msgbus` <a name="riwo-msgbus-api"></a>

#### `backend` <a name="backend"></a>

<!-- signature:riwo.msgbus.backend -->

由域拥有的抽象传输接口。后端必须且只能完成每个已发起操作一次。操作发起、完成和投递都在指定串行执行器上运行；`async_close()` 会取消并排空未完成操作。

#### `status_handler_t` <a name="status-handler-t"></a>

<!-- signature:riwo.msgbus.status-handler-t -->

用于报告后端操作最终错误码的完成处理器。必须在后端执行器上且仅调用一次。

#### `start_handler_t` <a name="start-handler-t"></a>

<!-- signature:riwo.msgbus.start-handler-t -->

用于完成后端启动，并返回错误或已打开传输所支持能力的处理器。

#### `send_handler_t` <a name="send-handler-t"></a>

<!-- signature:riwo.msgbus.send-handler-t -->

用于完成消息发布，并返回错误或后端报告的确认级别的处理器。

#### `deliver_handler_t` <a name="deliver-handler-t"></a>

<!-- signature:riwo.msgbus.deliver-handler-t -->

将收到的消息交付给域。如果域无法接收消息，则返回错误。

#### `backend_diagnostic_t` <a name="backend-diagnostic-t"></a>

<!-- signature:riwo.msgbus.backend-diagnostic-t -->

接收后端诊断，以及可选的受影响地址和消息 ID。诊断回调不能代替操作完成处理器。

#### `capabilities` <a name="capabilities"></a>

<!-- signature:riwo.msgbus.capabilities -->

报告 `async_start()` 返回的可靠投递支持情况、可选最大载荷大小和通配符订阅支持情况。

#### `backend_context` <a name="backend-context"></a>

<!-- signature:riwo.msgbus.backend-context -->

向后端提供串行 I/O 执行器、域名、消息投递回调和诊断回调。

#### `backend_ptr` <a name="backend-ptr"></a>

<!-- signature:riwo.msgbus.backend-ptr -->

使用 `std::unique_ptr` 拥有后端实现。

用于为每个域创建新后端实例的 `backend_factory` 别名，见域选项和回调参考。

### `riwo::msgbus::backend` <a name="riwo-msgbus-backend-api"></a>

#### `backend()` <a name="backend.backend"></a>

<!-- signature:riwo.msgbus.backend.backend -->

默认构造函数创建接口基类。具体后端派生类通常依赖此构造函数。

#### `~backend()` <a name="backend.-backend"></a>

<!-- signature:riwo.msgbus.backend.-backend -->

虚析构函数允许通过 `backend_ptr` 销毁具体后端实现。

#### `async_start` <a name="backend.async-start"></a>

<!-- signature:riwo.msgbus.backend.async-start -->

使用域名、串行执行器、投递回调和诊断回调启动传输。完成时返回传输能力或错误。

#### `async_close` <a name="backend.async-close"></a>

<!-- signature:riwo.msgbus.backend.async-close -->

停止后端、取消未完成操作并排空完成回调，然后报告关闭完成。

#### `async_publish` <a name="backend.async-publish"></a>

<!-- signature:riwo.msgbus.backend.async-publish -->

按请求的可靠性级别和截止时间发送一条消息。完成结果报告后端是否接受此次发布。

#### `async_subscribe` <a name="backend.async-subscribe"></a>

<!-- signature:riwo.msgbus.backend.async-subscribe -->

向传输注册主题。声明支持通配符的后端也会收到 `*` 或 `#` 形式的全域注册。

#### `async_unsubscribe` <a name="backend.async-unsubscribe"></a>

<!-- signature:riwo.msgbus.backend.async-unsubscribe -->

移除主题注册，并在后端执行器上完成回调。

### `riwo::msgbus::local` <a name="riwo-msgbus-local-api"></a>

#### `make_backend` <a name="local.make-backend"></a>

<!-- signature:riwo.msgbus.local.make-backend -->

创建进程内后端。它适用于同一进程中的端点通信，不需要网络或外部服务。

### `riwo::msgbus::udp` <a name="riwo-msgbus-udp-api"></a>

#### `config` <a name="udp.config"></a>

<!-- signature:riwo.msgbus.udp.config -->

配置 IPv4 多播组和端口、接口选择、多播行为、数据报大小、重组预算和接收速率限制。需要通信的节点必须使用匹配的组播地址和端口。

#### `make_backend` <a name="udp.make-backend"></a>

<!-- signature:riwo.msgbus.udp.make-backend -->

使用指定限制或文档默认值创建 UDP 多播后端。UDP 确认后端已接受消息，不提供订阅者队列确认。

### `riwo::msgbus::shm` <a name="riwo-msgbus-shm-api"></a>

#### `config` <a name="shm.config"></a>

<!-- signature:riwo.msgbus.shm.config -->

设置共享内存传输的最大载荷、二次幂队列深度和轮询间隔。

#### `available` <a name="shm.available"></a>

<!-- signature:riwo.msgbus.shm.available -->

报告当前构建是否包含适用于当前平台的共享内存实现。选择该后端前应先检查。

#### `make_backend` <a name="shm.make-backend"></a>

<!-- signature:riwo.msgbus.shm.make-backend -->

创建共享内存后端。同一域中的节点必须使用匹配的载荷限制和队列深度。

### `riwo::msgbus::dbus` <a name="riwo-msgbus-dbus-api"></a>

#### `bus_type` <a name="dbus.bus-type"></a>

<!-- signature:riwo.msgbus.dbus.bus-type -->

需要互通消息的进程应选择同一条总线。

#### `session` <a name="dbus.bus-type.session"></a>

<!-- signature:riwo.msgbus.dbus.bus-type.session -->

选择 D-Bus 后端使用的用户会话总线。

#### `system` <a name="dbus.bus-type.system"></a>

<!-- signature:riwo.msgbus.dbus.bus-type.system -->

选择 D-Bus 后端使用的整机系统总线。

#### `config` <a name="dbus.config"></a>

<!-- signature:riwo.msgbus.dbus.config -->

选择总线、限制载荷大小，并设置总线暂无可用 I/O 时的轮询间隔。

#### `available` <a name="dbus.available"></a>

<!-- signature:riwo.msgbus.dbus.available -->

报告构建时是否支持 D-Bus。打开 D-Bus 后端还要求所选总线可连接。

#### `make_backend` <a name="dbus.make-backend"></a>

<!-- signature:riwo.msgbus.dbus.make-backend -->

使用指定总线和限制创建 D-Bus 后端。`RIWO_MSGBUS_DBUS_SUPPORT` CMake 选项控制是否构建该实现。

## 工作流程和边界 <a name="behavior"></a>

在打开域之前选择后端。读取启动返回的能力，并选择后端支持的可靠性级别。本地后端仅限单个进程，共享内存后端仅限同一主机上兼容的节点，UDP 使用所选网络中的多播，D-Bus 依赖本地总线服务。构建可能不包含可选后端，因此 API 提供 `available()` 时应先调用，并处理后端启动错误。

## 错误 <a name="errors"></a>

后端启动和异步操作会通过完成结果报告失败。`async_close()` 完成前仍须排空未完成操作。选择可选的共享内存或 D-Bus 实现前，应检查 `available()`；所选传输无法打开时，还应处理启动错误。

## 相关文档 <a name="related"></a>

- [Msgbus 后端示例](backends-example.md)
- [Msgbus 本地示例](local-example.md)
- [域与参与者](domain-participant-api.md)
