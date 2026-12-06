# WebSocket 设计与实现

[设计与实现](README.md) · [English](../../en/detail/websocket.md)

WebSocket 通过 HTTP 协商连接，再以自己的帧和连接状态机推进会话。 [HTTP 传输与会话](http.md) · [WebSocket 进阶使用](../advanced/websocket.md)

## 状态归属与执行边界

| 所有者 | 保存的状态 |
| --- | --- |
| 客户端打开操作 | 请求、提议参数、剩余握手预算、重定向及可选诊断。先打开 HTTP exchange，再接管双工通道。 |
| 独立服务端 | HTTP 监听器、路由或显式 accept 模式、等待接收的请求、待处理握手。混合服务也可用自己的 HTTP exchange 调用 `upgrade`。 |
| 流 | 双工通道、协商的子协议和扩展、生命周期状态、终端错误及关闭信息。 |
| 接收引擎 | 传输读槽、输入缓冲、解析器、分片与 UTF-8 状态、可选解压器。 |
| 发送引擎 | 已准备帧、在途传输写、数据与控制队列、写入预算及完成序号。 |
| 定时器和等待队列 | 心跳及关闭时限。关闭和写入等待队列将处理器保留到各自满足完成条件。 |

流使用自己的执行器推进通道。操作发起、回调及生命周期由所属执行器串行化。流内部的一路接收和一路发送可重叠。消息完成与单次传输操作完成各有时点。

[流公开接口](../../../riwo/websocket/stream.h) · [流状态](../../../riwo/websocket/detail/stream/impl.h) · [传输适配](../../../riwo/websocket/detail/stream/stream_transport.cpp)

## 打开和接管通道

~~~mermaid
flowchart TB
    Offer["携带提议的打开请求"] --> Validate["校验打开策略和握手响应"]
    Validate --> Carrier{"使用哪种承载？"}
    Carrier -->|HTTP/1.1| Prefix["连接和已缓冲前缀"]
    Carrier -->|HTTP/2| H2["Extended CONNECT 流"]
    Prefix --> Adopt["接管为 WebSocket 流"]
    H2 --> Adopt
~~~

1. 客户端把端点转换为 HTTP 传输请求，准备子协议和扩展提议。HTTP/1.1 发送 Upgrade，并校验响应状态、必要字段、accept 值及协商参数。accept 的计算使用 SHA-1 与 Base64。
2. 显式要求 HTTP/2 的客户端请求 Extended CONNECT，由 HTTP/2 会话等待对端宣告支持。HTTP/1.1 成功后移交连接及已读前缀，Extended CONNECT 成功后移交选定的 HTTP/2 流。
3. 服务端将请求转换成升级方案，保留独立的 HTTP 请求信息，校验开场字段和策略，运行配置的校验器及选择器，产生与承载协议匹配的成功或拒绝响应。异步校验器和选择器走异步升级路径。
4. 交换成功后，流按端点角色、协商参数和已读内容接管通道。在第一次读之前即确定帧限制、掩码和压缩规则。存在握手响应时，诊断保留状态及响应头。

显式 accept 模式下，独立服务端把合法打开请求与等待者配对。暂时没有等待者时按数量和时限暂存握手。排队过期或已满时可返回 HTTP 503。非法或被拒绝的握手会保留符合条件的 accept 等待者，用于后续连接。停止及取消分别处理等待者和待处理握手。

[客户端打开](../../../riwo/websocket/detail/client.h) · [握手准备](../../../riwo/websocket/detail/client.cpp) · [升级方案](../../../riwo/websocket/detail/server.cpp) · [Accept 队列](../../../riwo/websocket/detail/server.h) · [协议握手](../../../riwo/websocket/protocol/handshake.cpp)

## 接收路径

1. 完整消息读取、帧读取和分块消费共用一个在途读槽。接收引擎先处理保留字节，按需继续读入传输缓冲。
2. 解析器检查角色对应的掩码、opcode、保留位和帧长度。控制帧必须为最后一帧且载荷至多 125 字节。Close、Ping 和 Pong 的处理保留数据消息组装进度。
3. 数据处理跨缓冲区保留首帧 opcode 与续帧状态，校验文本 UTF-8，限制帧及组装后数据大小。协商压缩后，解压器跨分片计入解码后的字节，并遵循上下文复用设置。
4. 按读目标交付完整消息、数据帧边界或临时分块视图。读操作期间也会推进关闭和控制帧，使用异步控制回调时，其参数要保留到回调结束。

[帧解析器](../../../riwo/websocket/protocol/parser.cpp) · [接收缓冲和状态](../../../riwo/websocket/detail/stream/receive_buffer.cpp) · [接收引擎](../../../riwo/websocket/detail/stream/receive_engine.cpp) · [UTF-8 校验](../../../riwo/websocket/protocol/detail/utf8.cpp) · [Deflate 运行时](../../../riwo/websocket/detail/permessage_deflate.cpp)

## 发送队列与写入进度

发送端先校验操作、准备帧，再直接开始或放入有界队列。容量约束待发送操作数及排队载荷字节数。提升为在途操作时释放排队额度。同一时刻只推进一个传输写。自动分片使用配置的大小，已协商且选择压缩时在分帧前压缩消息。

控制帧可在数据帧之间调度。待发数据存在时与控制帧交替，避免数据长时间等不到调度。本地正常关闭等待已接纳的数据写入，回应对端关闭和协议错误关闭有各自的优先级及清理路径。取消可移除排队项，也可记录请求，等相应发送状态可以安全完成时交付。传输失败会收尾待发操作并报告流错误。异步 `wait_written` 捕获写入序号，等该序号之前的写入均结束并报告记录的错误。

[帧构造](../../../riwo/websocket/detail/stream/frame_builder.cpp) · [发送引擎和完成屏障](../../../riwo/websocket/detail/stream/send_engine.cpp)

## 心跳、关闭和故障路径

~~~mermaid
flowchart TB
    Start["主动优雅关闭，启动计时"] --> Flush["完成已接纳的数据写入"]
    Flush --> Send["发送 Close 并等待对端 Close"]
    Send --> Result{"关闭握手完成？"}
    Result -->|是| Clean["发布正常关闭结果并释放通道"]
    Result -->|超时或故障| Error["发布终止错误并释放通道"]
~~~

自动 Ping 定时器跟踪预期负载和连续未收到回答的次数。Ping 写完后安排下一次定时触发。接收路径处理匹配的 Pong 时清空预期值及连败计数。超出容忍次数后流失败。定时器使用弱引用，所有者消失或生命周期不再允许保活时停止。

| 触发条件 | 状态转移与完成 |
| --- | --- |
| 应用发起异步关闭 | 进入 closing，停止心跳，已接纳数据完成后发送本端 Close，再等待对端。Close 发出后若没有在途读，则启动内部关闭读取。 |
| 对端发来 Close | 保存对端状态码与理由，停止接纳数据写入，按需回应。对端数据用于最终关闭结果。 |
| 对端回应或同时关闭 | 本端要求的 Close 已发送且见到对端 Close 后完成握手，发布关闭结果并结束传输。 |
| 截止时间、EOF 或传输错误 | 交付相应错误，按结果标记非干净关闭，释放通道并完成在途操作。 |
| 协议错误 | 保留协议错误，按条件发送对应的 Close，经协议失败路径收尾。关闭时限也限制此尝试。 |

关闭时限覆盖关闭期间待处理工作和对端应答。终态关闭信息会保留给后续等待者。取消对关闭结果的观察与连接关闭本身分别处理。

[控制帧处理](../../../riwo/websocket/detail/stream/impl/control.ipp) · [自动 Ping](../../../riwo/websocket/detail/stream/automatic_ping.cpp) · [关闭流程](../../../riwo/websocket/detail/stream/impl/close.ipp) · [生命周期与错误](../../../riwo/websocket/detail/stream/impl/lifecycle.ipp)

## 打开重试

`retry_open` 在客户端执行器上按顺序生成请求、尝试一次打开、按需等待定时器。它记录尝试次数、诊断及最近失败。观察器接收打开和等待事件，决策器按错误及 HTTP 结果判断是否继续，取消或达到次数上限时结束。用工厂重载可为下一笔创建新请求。已建立会话的恢复由应用用新流和自己的状态完成。

[重试操作](../../../riwo/websocket/detail/retry.h) · [默认策略](../../../riwo/websocket/retry.cpp)

## 验证

| 场景 | 预期行为 |
| --- | --- |
| HTTP/1.1 Upgrade 与 HTTP/2 Extended CONNECT | 接管后可读取选定承载、子协议与扩展。 |
| 提议被拒绝、满队列和取消 accept | 拒绝或取消完成对应操作。被拒绝的对端不占用后续 accept 的机会。 |
| 分片、压缩和非法文本 | 按所选接口保留消息或帧边界。协议错误进入相应关闭状态。 |
| 写入过慢、队列已满或取消写入 | 排队受配置约束，写入前缀在成功或失败时均能完成。 |
| 心跳缺失、对端 Close 和关闭超时 | 匹配的 Pong 重置心跳状态。关闭结果区分握手完成、失败和超时。 |
| 打开失败可重试与取消 | 策略允许时再次打开，取消能够结束尝试或等待。 |

[握手集成测试](../../../test/functional/websocket/client_server.cpp) · [流状态测试](../../../test/functional/websocket/stream.cpp) · [接收和恢复用例](../../../test/functional/websocket/reliability.cpp)
