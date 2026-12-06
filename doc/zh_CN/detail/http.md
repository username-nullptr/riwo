# HTTP V2 设计与实现

[设计与实现](README.md) · [English](../../en/detail/http.md)

## 层次和状态归属

实际 HTTP 的协议进度由会话持有。会话负责推进定界、正文传送与传输层读写。

~~~mermaid
flowchart TB
    App["客户端或服务端"] --> Session["HTTP 会话和流"]
    Session --> Framing["HTTP/1 定界或 nghttp2"]
    Session --> Body["正文 reader 和 writer"]
    Session --> Transport["传输连接"]
~~~

WebSocket 在打开成功时接管双工通道。HTTP/1.1 移交连接及其已读前缀，HTTP/2 移交单个流。参见 [WebSocket 打开和接管流程](websocket.md#打开和接管通道)。

| 层次 | 状态归属与职责 |
| --- | --- |
| 协议值 | 方法、状态、字段、消息体描述、流能力，及 Cookie、认证、条件与范围、multipart 和压缩工具。离线引擎持有解析和待发状态。 |
| 传输 | Connector 和 acceptor 提供连接及协议元数据。连接处理套接字或自定义流的 I/O、端点、超时、取消与关闭。 |
| 会话 | 持有连接的线格式进度，暴露一个或多个逻辑流。流保存消息头、正文适配和双工接管状态。 |
| 客户端 | 持有配置、连接池和 cookie jar，负责请求适配、重定向、重试。响应携带消息头、reader 及流的寿命。 |
| 服务端 | 持有 acceptor、已接入连接、路由快照、服务执行器、中间件及应用会话管理器。每个 exchange 负责一次处理器的响应操作。 |

CMake 配置时检查 `protocol/` 对传输、正文、会话、客户端和服务端的 include 方向。离线引擎和实际会话驱动共用线格式工具或 nghttp2 兼容代码。套接字推进、进度时限、流归属和关闭由实际会话实现。

[公开入口](../../../riwo/http.h) · [层次检查](../../../riwo/http/CMakeLists.txt) · [正文](../../../riwo/http/body.h) · [传输](../../../riwo/http/transport/) · [会话接口](../../../riwo/http/session.h)

## 传输选择和输入保留

连接器解析目标和代理策略，建立 TCP，按需进行代理协商，以及在 TLS 编入时配置证书校验、SNI、ALPN。明文 HTTP 经过正向代理时使用绝对形式，TLS 走 HTTP CONNECT 隧道。SOCKS5 有独立协商路径。连接器向会话工厂交付字节流、选定协议和元数据。

服务端包装接入的传输，并使用已协商的元数据。明文 HTTP/2 prior knowledge 需要使用有界前言探测器增量判断前缀。内容不匹配且策略允许时切到 HTTP/1。探测器把已读内容交给所选会话，包含 HTTP/1 解析所需的前缀。强制协议要求在对端或构建能力无法满足时失败。自定义 connector 或 acceptor 也通过同一个传输及元数据边界接入。

[客户端连接器](../../../riwo/http/client/detail/connector.cpp) · [会话工厂](../../../riwo/http/client/detail/factory.cpp) · [服务端选择](../../../riwo/http/server/detail/session.cpp) · [前言探测](../../../riwo/http/transport/preface.cpp)

## 客户端请求、池和交付状态

1. 客户端准备消息体并固化请求头，校验目标和 framing 字段，生成 authority 和 target，按配置加入 Cookie 及代理字段。出站字节由独立的正文源或流式 writer 表示。
2. 连接池按完整会话键分桶。键包括 scheme、主机、端口、协议策略、代理标识和 TLS 标识。以 per-origin 命名的配置限额应用于该键的桶。同一源站的不同身份可因此使用各自的会话和等待队列。
3. 池互斥锁保护桶成员、正在建连数、槽位接纳及等待者。异步路径将有所有权的请求和处理器入队。调度先在锁内预留可用槽或建连名额，再在锁外推进 I/O。排队定时器可移除仍在等待的请求。同步路径用条件变量等待接纳。
4. 打开流后推进请求与响应。`send` 及便利方法可先交付响应头及存活的 reader，`fetch` 会收集正文。流释放时根据连接状态处理复用、过期及 draining。HTTP/1 的交换独占会话。HTTP/2 即使已有流，容量允许时也可接受新流。
5. 关闭停止接纳，收尾等待者和会话。过期清理关闭空闲槽。流或 exchange 保留在途正文操作所用资源。

默认重试路径检查次数、方法、交付证据及正文源可重放性。已经可能被处理的请求不进入该路径。需要重放的正文源在重试前 rewind。重定向单独计数。客户端解析 Location，决定是否保留方法和正文，跨源时移除特定凭据，并在跟随前排空旧响应。保留正文的重定向仅在正文源可重放时继续。

[请求固化及重试](../../../riwo/http/client/detail/client.cpp) · [会话键](../../../riwo/http/client/detail/connector.h) · [连接池](../../../riwo/http/client/detail/session_pool.cpp) · [客户端 exchange](../../../riwo/http/client/exchange.h)

## HTTP/1 定界及复用

HTTP/1 驱动依次推进消息头、入站和出站 framing，之后才能接续下一笔交换。线格式层处理已知长度、chunked 和 EOF 定界，HEAD 及无消息体状态走相应分支。增量解析保留已经读入、超出当前边界的字节。只有连接语义和消息定界能确定下一笔起点时，正文完成才允许复用。有界 discard 可以读到该边界。丢弃失败或放弃仍在使用的 reader 时，进入取消和连接清理。Upgrade 被接受后，连接与已读前缀一并移交双工通道。

[HTTP/1 线格式](../../../riwo/http/protocol/v1/detail/wire.cpp) · [HTTP/1 实际会话](../../../riwo/http/session/v1/session.cpp)

## HTTP/2 流和连接的推进

~~~mermaid
sequenceDiagram
    participant P as HTTP/2 对端
    participant S as 会话与 nghttp2
    participant A as 正文 reader
    P->>S: 收到某条流的 DATA
    S-->>A: 交付已通过容量检查的字节
    A->>S: 读取或丢弃队列中的字节
    S-->>P: 可发送时用窗口更新归还额度
~~~

HTTP/2 客户端和服务端驱动各持有 nghttp2 会话，在 strand 上串行推进异步读写。传输读取将字节交给 nghttp2，回调收集头字段、处理 DATA 与 trailer，并观察设置和关闭。请求头校验后才交付服务端 exchange。写路径提取 nghttp2 输出，待缓冲或线协议额度可用时恢复延迟的 DATA。流和连接各自计量。

| 事件 | 状态转移 |
| --- | --- |
| 对端 SETTINGS | 更新对端容量和能力。Extended CONNECT 可以等待对端宣告配置。 |
| 收到 DATA | 按流、连接及正文上限接纳字节，交付在途读取或入队。超限可重置当前流。 |
| 读出或丢弃 DATA | 扣除缓冲量，向 nghttp2 报告已消费字节，后续输出可释放新的流控额度。 |
| 流重置 | 完成该流并映射错误，在可见处保留线协议错误码。拒绝流可提供明确未处理的交付证据。 |
| GOAWAY | 标记会话 draining 并停止接纳新流。客户端对端末个接纳 ID 之后的流有明确未处理的交付证据，满足其他条件时可重试。 |
| Extended CONNECT 成功 | 将指定的流用作双工通道，其他流继续由 HTTP/2 会话管理。 |

维护流控时区分当前流与整个连接。单流等待对端额度期间，连接仍可能处理其他流。清理慢流或失败的流时，释放相应局部资源并执行匹配的流控或重置路径。

[HTTP/2 客户端会话](../../../riwo/http/session/v2/session.cpp) · [服务端会话](../../../riwo/http/session/v2/server_session.cpp) · [配置](../../../riwo/http/protocol/v2/config.h)

## 正文、文件与服务端分派

Body reader 限制一个在途操作，跟踪消费量及结束状态，正文结束后交付 trailer。Writer 跟踪已接纳字节、终结及在途状态，校验字节计数和 trailer，完成出站定界。文件 source 和 sink 接入原生或工作线程文件 I/O，区分拥有的与借用的文件句柄。压缩在正文路径中插入编解码器，解码后字节另受大小约束。

会话向服务端交付 exchange。注册路由时创建新路由表快照。派发读取一个快照，按具体程度择优，再找匹配方法，HEAD 可在适当条件下用 GET 处理器。相关中间件包装处理器。默认策略处理路由缺失、方法不允许和未开始响应的处理器。响应已开始时，错误路径按剩余正文及取消规则收尾。应用会话通过 Cookie 关联状态，与传输连接复用分别管理。文件响应根据文件元数据、条件头和范围选择待发送的数据。

[Reader](../../../riwo/http/body/detail/reader.cpp) · [Writer](../../../riwo/http/body/detail/writer.cpp) · [文件后端](../../../riwo/http/body/detail/) · [服务端分派](../../../riwo/http/server/detail/server.h) · [路由](../../../riwo/http/server/router.cpp) · [应用会话](../../../riwo/http/server/app_session_manager.cpp) · [文件](../../../riwo/http/server/file.cpp)

## 离线协议引擎契约

离线路径由调用方负责 I/O，按协议事件决定何时补充输入或取走待发字节。

~~~mermaid
flowchart TB
    Driver["调用方持有输入字节"] --> Ingest["ingest 并报告已消费长度"]
    Ingest --> Events["处理协议事件"]
    Events --> Action["按需提交 action"]
    Action --> Output["produce 取得待发字节"]
~~~

提交有所有权的 action，向 `ingest` 输入字节并处理协议事件，用 `produce` 获取输出。按报告的已消费量推进输入，暂停时保留剩余输入。正文 view 在交付期间有效，恢复或复用存储前复制需要保留的字节。输入结束调用 `finish_input`，按引擎输出状态继续取数据。协议能力存在时，可通过扩展使用特定版本的操作。

[引擎契约](../../../riwo/http/protocol/engine.h) · [事件类型](../../../riwo/http/protocol/event.h) · [离线示例](../../../examples/http/protocol.cpp)

## 验证

| 场景 | 预期行为 |
| --- | --- |
| 分段读入前言或明文 HTTP/1 前缀 | 协商后保留所选引擎需要的全部输入字节。 |
| HTTP/1 正文读尽或中途放弃 | framing 完结时可按条件复用，未完成或非法正文走清理，避免影响下一笔交换。 |
| HTTP/2 慢流、重置或 GOAWAY | 正常流继续推进，错误交付给对应流，按交付证据及正文可重放性决定重试。 |
| 响应头迟到或响应超限 | 调用者收到超时或容量错误，后续仍可通过池恢复操作。 |
| 路由、中间件、应用会话和文件 | 请求到达正确处理器，正文收尾正确，条件和范围规则在支持的协议上保持一致。 |

[协议 API 用例](../../../test/functional/http/protocol_api.cpp) · [连接池用例](../../../test/functional/http/session_pool.cpp) · [HTTP/1 用例](../../../test/functional/http/http1.cpp) · [HTTP/2 用例](../../../test/functional/http/http2_client.cpp) · [故障用例](../../../test/functional/http/reliability.cpp) · [应用用例](../../../test/functional/http/application.cpp)
