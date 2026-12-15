## 概述 <a name="overview"></a>

成功打开客户端连接或完成服务端升级后，`basic_stream` 持有一个 WebSocket 连接。应用数据应使用 message 操作；只有需要控制分片时才直接操作 frame。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/stream.h>` 并链接 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 行为 <a name="behavior"></a>

## 声明 <a name="declarations"></a>

以下条目涵盖流类型、消息与帧值类型、配置、操作和回调。

## Stream 生命周期 <a name="lifecycle"></a>

### `riwo::websocket::basic_stream` <a name="stream"></a>

stream 只能移动，并绑定到自己的执行器。默认构造的 stream 处于 idle 状态；`adopt()` 关联双向连接后转为 open。由 `basic_client::open()` 或 `upgrade()` 创建的 stream 已完成 adopt。执行器由多个线程运行时，应使用 strand 管理访问同一 stream 的所有调用和处理器。一个读取操作可以与一个写入操作并行。message 写入会由有界队列串行处理。客户端 API 页面提供了[流类型声明](client-api.md#stream)。

### `basic_stream::state()` <a name="stream-state"></a>

<!-- signature:riwo.websocket.stream.state -->

返回 `idle`、`open`、`closing`、`closed` 或 `failed`。启动应用读取或写入前检查 `is_open()`。关闭或失败后的操作会报告对应的 `errc` 或传输错误。

## 消息与配置类型 <a name="types"></a>

### `message_type` 和 `connection_state` <a name="message-type"></a>

控制帧通过 `opcode` 标识操作。

#### `message_type` <a name="message-type-message-type"></a>

<!-- signature:riwo.websocket.message-type -->

区分 UTF-8 文本消息与二进制应用消息。

#### `connection_state` <a name="message-type-connection-state"></a>

<!-- signature:riwo.websocket.connection-state -->

报告流的生命周期，包括空闲、打开、关闭中、已关闭和失败状态。

### `close_info` <a name="close-info"></a>

<!-- signature:riwo.websocket.close-info -->

如果对端未发送关闭状态，`code` 为空。`reason` 持有接收到的原因字符串。关闭操作完成结果中的 `clean` 表示关闭握手是否干净完成。

### `basic_message` 和 `message` <a name="message"></a>

#### `basic_message<Buffer>` <a name="message-basic-message"></a>

<!-- signature:riwo.websocket.basic-message -->

以所选 Buffer 类型保存消息体，并记录消息类型。完整消息读取会返回此值。

#### `message` <a name="message-message-alias"></a>

<!-- signature:riwo.websocket.message-alias -->

用具有字节所有权的 `std::vector<std::byte>` 保存消息体。

### `basic_data_frame` 和 `data_frame` <a name="data-frame"></a>

#### `basic_data_frame<Buffer>` <a name="data-frame-basic-data-frame"></a>

<!-- signature:riwo.websocket.basic-data-frame -->

用所选 Buffer 类型保存一个数据帧。`continuation` 和 `fin` 标志描述该帧在分片消息中的位置。

#### `data_frame` <a name="data-frame-data-frame-alias"></a>

<!-- signature:riwo.websocket.data-frame-alias -->

用具有字节所有权的 `std::vector<std::byte>` 保存帧负载。

### `message_chunk` 和 `message_info` <a name="message-chunk"></a>

#### `message_chunk` <a name="message-chunk-message-chunk"></a>

<!-- signature:riwo.websocket.message-chunk -->

描述送达 `consume()` 回调的一个数据块。字节只在回调期间借用，偏移与标志描述数据块在消息中的位置。

#### `message_info` <a name="message-chunk-message-info"></a>

<!-- signature:riwo.websocket.message-info -->

报告 `consume()` 完整消费的消息类型和总字节数。

### `adopt_options` <a name="adopt-options"></a>

<!-- signature:riwo.websocket.adopt-options -->

使用 `stream_role` 指明 stream 所代表的端点。通过 `pending_data` 提供 HTTP 握手后已读取的字节，并传入已协商的子协议和扩展。

### 压缩设置 <a name="compression"></a>

#### `compression_mode` <a name="compression-compression-mode"></a>

<!-- signature:riwo.websocket.compression-mode -->

`automatic` 遵循协商结果和流的策略。`enabled` 要求压缩此消息，`disabled` 按未压缩形式发送。

#### `write_options` <a name="compression-write-options"></a>

<!-- signature:riwo.websocket.write-options -->

设置单次消息写入的压缩方式。

#### `compression_config` <a name="compression-compression-config"></a>

<!-- signature:riwo.websocket.compression-config -->

设置消息大小阈值、压缩级别，以及文本和二进制消息是否自动压缩。

### `stream_config` <a name="stream-config"></a>

<!-- signature:riwo.websocket.stream-config -->

帧和消息大小默认限制为 16 MiB。写入队列默认限制为 64 MiB 和 64 个操作。读缓冲区与写分片默认值为 16 KiB。`ping_interval` 为正值时启用自动 ping 和 pong 监控。`close_timeout` 限制关闭握手的等待时间。应根据应用的对端和内存预算配置这些上限。

## 接管连接 <a name="adopt"></a>

### `basic_stream::adopt()` <a name="stream-adopt"></a>

#### `adopt(connection, options)` <a name="stream-adopt-throwing"></a>

<!-- signature:riwo.websocket.stream.adopt.throwing -->

将给定的双工连接关联到空闲流。选项携带本端角色与协商元数据。失败时抛出 `riwo::system_error`。

#### `adopt(connection, options, error)` <a name="stream-adopt-error"></a>

<!-- signature:riwo.websocket.stream.adopt.error -->

使用同样的选项关联连接，并通过 `error_code` 报告失败。采用失败时流不会进入打开状态。

### `basic_stream::read()` <a name="stream-read"></a>

<!-- signature:riwo.websocket.stream.read -->

读取一个完整数据消息，返回其 `message_type` 和消息体。默认缓冲类型是 `std::vector<std::byte>`，也可以通过模板参数指定其他受支持的 buffer 类型。消息超过 `stream_config::max_message_size` 会以 `errc::message_too_big` 失败。文本消息会进行 UTF-8 有效性检查。

### `basic_stream::consume()` <a name="stream-consume"></a>

<!-- signature:riwo.websocket.stream.consume -->

将消息块交给同步 consumer，消息完成时返回 `message_info`。每个 `message_chunk` 会标明消息类型、字节偏移以及它是否为首块或末块。consumer 返回后不得继续持有块中的借用 body 视图。处理大型消息且不想组装到一个应用缓冲区时使用此操作。

### `basic_stream::read_frame()` <a name="stream-read-frame"></a>

<!-- signature:riwo.websocket.stream.read-frame -->

读取一个数据 frame，并返回 `continuation` 和 `fin` 标记。因此一个分片消息可能需要多次调用。除非应用实现了需要感知 frame 的协议，否则优先使用 `read()`。

## 发送消息 <a name="writing"></a>

### `basic_stream::write_text()` <a name="stream-write-text"></a>

<!-- signature:riwo.websocket.stream.write-text -->

发送一个 UTF-8 文本消息。字符串视图会一直借用到操作完成，结果是已发送的应用层消息体字节数。异步写入队列受 `max_queued_write_bytes` 和 `max_queued_write_operations` 限制；队列已满时报告 `errc::write_queue_full`。

### `basic_stream::write_binary()` <a name="stream-write-binary"></a>

<!-- signature:riwo.websocket.stream.write-binary -->

发送一个二进制消息。异步完成前必须保持缓冲区有效。需要选择自动、启用或禁用单消息压缩时，使用带 `write_options` 的重载。

### 通用 `write()` 重载 <a name="stream-write"></a>

异步写入期间保持输入字节有效直至完成。使用 detached 令牌时，操作会在返回前复制负载。带 `write_options` 的重载可选择本次消息的压缩方式。

#### `write<Type>(body, token)` <a name="stream-write-typed"></a>

<!-- signature:riwo.websocket.stream.write.typed -->

将一个缓冲区作为完整消息发送，消息类型由模板参数指定。

#### `write(type, body, token)` <a name="stream-write-buffer"></a>

<!-- signature:riwo.websocket.stream.write.buffer -->

将一个缓冲区作为完整消息发送，消息类型在运行时指定。

#### `write(type, buffers, token)` <a name="stream-write-buffers"></a>

<!-- signature:riwo.websocket.stream.write.buffers -->

将一组缓冲区作为同一条完整消息发送，消息类型在运行时指定。

#### `write<Type>(body, options, token)` <a name="stream-write-typed-options"></a>

<!-- signature:riwo.websocket.stream.write.typed.options -->

以模板指定的消息类型发送一个缓冲区，并覆盖本次写入的默认压缩选项。

#### `write(type, body, options, token)` <a name="stream-write-buffer-options"></a>

<!-- signature:riwo.websocket.stream.write.buffer.options -->

以运行时指定的消息类型和给定压缩选项发送一个缓冲区。

#### `write(type, buffers, options, token)` <a name="stream-write-buffers-options"></a>

<!-- signature:riwo.websocket.stream.write.buffers.options -->

使用给定的运行时消息类型和压缩选项，把一组缓冲区作为同一条消息发送。

#### `write_text(text, options, token)` <a name="stream-write-text-options"></a>

<!-- signature:riwo.websocket.stream.write-text.options -->

使用给定压缩选项发送一条 UTF-8 文本消息。

#### `write_binary(body, options, token)` <a name="stream-write-binary-options"></a>

<!-- signature:riwo.websocket.stream.write-binary.options -->

使用给定压缩选项发送一条二进制消息。

### `basic_stream::write_frame()` <a name="stream-write-frame"></a>

<!-- signature:riwo.websocket.stream.write-frame -->

发送一个显式指定 `fin` 和 continuation 状态的数据 frame。新消息的类型应为 text 或 binary，continuation frame 必须属于此前开始的分片消息。只有应用管理消息分片时才使用此底层操作，且不要与尚未完成的 message 写入混用。

### `basic_stream::wait_written()` <a name="stream-wait-written"></a>

<!-- signature:riwo.websocket.stream.wait-written -->

等待已排队的写入结束，但不会关闭连接。即使写入请求已入队，实际发送仍可能失败，因此要检查完成结果。

### `basic_stream::on_ping()` 和 `on_pong()` <a name="stream-control-callbacks"></a>

回调可返回 `void` 或 awaitable。注册 awaitable 回调时应使用异步读取。同步读取遇到此类回调时会报告 `operation_not_supported`。

#### `on_ping(callback)` <a name="stream-control-callbacks-on-ping"></a>

<!-- signature:riwo.websocket.stream.on-ping -->

注册接收 ping 帧的回调。自动发送 pong 前，回调可修改可变负载。

#### `on_pong(callback)` <a name="stream-control-callbacks-on-pong"></a>

<!-- signature:riwo.websocket.stream.on-pong -->

注册回调，通过可变负载引用检查收到的 pong 帧。

### `ctrl_payload` <a name="ctrl-payload"></a>

[`riwo::websocket::ctrl_payload`](ctrl-payload.md#ctrl-payload)

该拥有型字节容器表示 ping 或 pong 负载。`text()` 返回的视图以及 `bytes()` 返回的 span 借用容器，只有在底层存储未变化时才有效。WebSocket 协议将控制帧负载限制为 125 字节。

## 控制帧与关闭 <a name="control"></a>

### `basic_stream::ping(payload)` <a name="stream-ping"></a>

<!-- signature:riwo.websocket.stream.ping -->

发送带有指定负载的 ping。操作完成后返回已发送的负载字节数，异步操作完成前会借用该负载。无参数重载发送空负载。启用自动 ping 管理后，stream 会保留控制帧处理能力，此时手动 ping 或 pong 可能报告 `operation_not_permitted`。

### 空 ping 与 pong 操作 <a name="stream-pong"></a>

启用自动 ping 管理时，手动写入控制帧可能报告 `operation_not_permitted`。

#### `ping(token)` <a name="stream-pong-ping-empty"></a>

<!-- signature:riwo.websocket.stream.ping.empty -->

发送不带负载的 ping 帧，并在完成时返回写入的负载字节数。

#### `pong(token)` <a name="stream-pong-pong-empty"></a>

<!-- signature:riwo.websocket.stream.pong.empty -->

发送不带负载的 pong 帧。

#### `pong(payload, token)` <a name="stream-pong-payload"></a>

<!-- signature:riwo.websocket.stream.pong.payload -->

将给定字节作为 pong 帧的负载发送。保持缓冲区有效直至操作完成。

### `basic_stream::close()` <a name="stream-close"></a>

关闭流程受 `close_timeout` 约束，完成时返回对端的关闭信息。用 `wait_closed()` 观察其他操作发起的关闭。

#### `close(token)` <a name="stream-close-default"></a>

<!-- signature:riwo.websocket.stream.close.default -->

使用不含原因文本的正常关闭帧发起关闭握手。

#### `close(frame, token)` <a name="stream-close-close"></a>

<!-- signature:riwo.websocket.stream.close -->

使用给定状态和原因发起关闭握手。该操作按值接收关闭帧。

### `basic_stream::cancel()` <a name="stream-cancel"></a>

#### `cancel()` <a name="stream-cancel-cancel"></a>

<!-- signature:riwo.websocket.stream.cancel -->

请求取消活动的传输操作并返回 `*this`。需要完成 WebSocket 关闭握手时使用 `close()`。

#### `cancel(error)` <a name="stream-cancel-error"></a>

<!-- signature:riwo.websocket.stream.cancel.error -->

通过不抛异常的重载请求相同的取消操作。请求取消传输后，当前实现会清除传入的 `error_code`。

### `basic_stream::peer_close()` <a name="peer-close"></a>

<!-- signature:riwo.websocket.stream.peer-close -->

如果已收到对端的关闭信息，则返回该信息。`close_info::clean` 表示关闭握手是否干净完成。

### `wait_closed()` 和 `on_closed()` <a name="wait-closed"></a>

#### `wait_closed(token)` <a name="wait-closed-wait-closed"></a>

<!-- signature:riwo.websocket.stream.wait-closed -->

等待流关闭并返回 `close_info`。此操作不发起关闭握手。

#### `on_closed(callback)` <a name="wait-closed-on-closed"></a>

<!-- signature:riwo.websocket.stream.on-closed -->

保存关闭时执行一次的通知回调。关闭通知发出后的注册会被忽略。

### `closed_callback` <a name="closed-callback"></a>

<!-- signature:riwo.websocket.closed-callback -->

回调以 const 引用接收 `close_info`。回调返回后仍需使用时，应复制其值。

### `shutdown()` <a name="shutdown"></a>

#### `shutdown()` <a name="shutdown-shutdown"></a>

<!-- signature:riwo.websocket.stream.shutdown -->

直接关闭底层连接，不执行 WebSocket 关闭握手。失败时抛出 `riwo::system_error`。

#### `shutdown(error)` <a name="shutdown-error"></a>

<!-- signature:riwo.websocket.stream.shutdown.error -->

执行相同的直接关闭，并通过 `error_code` 报告传输关闭错误。

## Stream 状态与信息 <a name="observations"></a>

### `get_executor()` <a name="observations-get-executor"></a>

<!-- signature:riwo.websocket.stream.get-executor -->

返回流的异步操作使用的执行器。

### `is_open()` <a name="observations-is-open"></a>

<!-- signature:riwo.websocket.stream.is-open -->

仅当流处于 `connection_state::open` 时返回 `true`。

### `is_closing()` <a name="observations-is-closing"></a>

<!-- signature:riwo.websocket.stream.is-closing -->

仅当流处于 `connection_state::closing` 时返回 `true`。

### `stream_role()` <a name="observations-role"></a>

<!-- signature:riwo.websocket.stream.role -->

返回本端在 WebSocket 连接中所担当的客户端或服务端角色。

### `negotiated_subprotocol()` <a name="observations-negotiated-subprotocol"></a>

<!-- signature:riwo.websocket.stream.negotiated-subprotocol -->

返回协商子协议名称的自有副本。空字符串表示未选择子协议。

### `negotiated_extensions()` <a name="observations-negotiated-extensions"></a>

<!-- signature:riwo.websocket.stream.negotiated-extensions -->

返回协商扩展及参数的自有副本。

### `config()` <a name="observations-config"></a>

<!-- signature:riwo.websocket.stream.config -->

返回流配置的副本，包括大小限制、计时设置与压缩策略。

### `remote_endpoint()` <a name="observations-remote-endpoint"></a>

<!-- signature:riwo.websocket.stream.remote-endpoint -->

按值返回对端 TCP 端点。未关联连接时返回默认构造的端点。

### `local_endpoint()` <a name="observations-local-endpoint"></a>

<!-- signature:riwo.websocket.stream.local-endpoint -->

按值返回本地 TCP 端点。未关联连接时返回默认构造的端点。

## 限制 <a name="limits"></a>

`stream_config` 配置 frame 和 message 上限、写入队列上限、读写分片缓冲区大小、ping 周期、关闭超时和压缩。默认 frame 与 message 上限为 16 MiB，写入队列上限为 64 MiB。普通数据交换应使用 message 接口；frame 接口暴露协议细节，需要调用方维护分片状态。

## 错误 <a name="errors"></a>

流操作会通过完成令牌报告 WebSocket 协议、大小限制、队列限制、关闭状态、传输层及取消错误。每个异步操作完成前，底层连接须保持有效。

## 成员、重载与值 <a name="member-reference"></a>

### `stream_config` <a name="members-stream-stream-config"></a>

#### `riwo::websocket::stream_config::max_frame_size` <a name="stream-config-max-frame-size"></a>

<!-- signature:riwo.websocket.stream-config.max-frame-size -->

单个帧的负载字节数上限。设为零则停用这一长度检查。

#### `riwo::websocket::stream_config::max_message_size` <a name="stream-config-max-message-size"></a>

<!-- signature:riwo.websocket.stream-config.max-message-size -->

完整消息的字节数上限，包含解压后的数据。零表示不设此消息上限。

#### `riwo::websocket::stream_config::max_queued_write_bytes` <a name="stream-config-max-queued-write-bytes"></a>

<!-- signature:riwo.websocket.stream-config.max-queued-write-bytes -->

限制异步应用写队列累计计入的字节数。设为零时写队列没有容量。

#### `riwo::websocket::stream_config::max_queued_write_operations` <a name="stream-config-max-queued-write-operations"></a>

<!-- signature:riwo.websocket.stream-config.max-queued-write-operations -->

限制应用写队列中的操作数。设为零时写队列没有容量。

#### `riwo::websocket::stream_config::read_buffer_size` <a name="stream-config-read-buffer-size"></a>

<!-- signature:riwo.websocket.stream-config.read-buffer-size -->

接收缓冲区的分配大小，单位为字节。接管连接时拒绝零大小。

#### `riwo::websocket::stream_config::write_fragment_size` <a name="stream-config-write-fragment-size"></a>

<!-- signature:riwo.websocket.stream-config.write-fragment-size -->

消息写入时自动生成的分片目标字节数。零表示用一个帧发送。帧和消息的长度限制仍然生效。

#### `riwo::websocket::stream_config::ping_interval` <a name="stream-config-ping-interval"></a>

<!-- signature:riwo.websocket.stream-config.ping-interval -->

自动 ping 和 pong 监测的时间间隔。零表示关闭自动 ping 与 pong 处理。接管连接时拒绝负值。

#### `riwo::websocket::stream_config::pong_timeout_retries` <a name="stream-config-pong-timeout-retries"></a>

<!-- signature:riwo.websocket.stream-config.pong-timeout-retries -->

未收到匹配 pong 时的重试次数。默认零次，下次计时到期仍无匹配 pong 时连接失败。

#### `riwo::websocket::stream_config::close_timeout` <a name="stream-config-close-timeout"></a>

<!-- signature:riwo.websocket.stream-config.close-timeout -->

关闭序列允许的等待时间。值不大于零时跳过对端关闭握手的等待。

#### `riwo::websocket::stream_config::compression` <a name="stream-config-compression"></a>

<!-- signature:riwo.websocket.stream-config.compression -->

控制协商 `permessage-deflate` 后的自动文本和二进制压缩。

### `compression_config` <a name="members-stream-compression-config"></a>

#### `riwo::websocket::compression_config::min_message_size` <a name="compression-config-min-message-size"></a>

<!-- signature:riwo.websocket.compression-config.min-message-size -->

自动压缩所需的最小未压缩消息大小。强制压缩的写入可跳过此阈值。

#### `riwo::websocket::compression_config::level` <a name="compression-config-level"></a>

<!-- signature:riwo.websocket.compression-config.level -->

Zlib 压缩级别为 0 至 9，-1 使用默认级别。接管连接时拒绝其他值。

#### `riwo::websocket::compression_config::compress_text` <a name="compression-config-compress-text"></a>

<!-- signature:riwo.websocket.compression-config.compress-text -->

已协商压缩且达到阈值时，允许自动压缩文本消息。

#### `riwo::websocket::compression_config::compress_binary` <a name="compression-config-compress-binary"></a>

<!-- signature:riwo.websocket.compression-config.compress-binary -->

已协商压缩且达到阈值时，允许自动压缩二进制消息。

### `compression_mode` <a name="members-stream-compression-mode"></a>

#### `riwo::websocket::compression_mode::automatic` <a name="compression-mode-automatic"></a>

<!-- signature:riwo.websocket.compression-mode.automatic -->

根据协商结果、消息大小和类型配置选择是否压缩。

#### `riwo::websocket::compression_mode::enabled` <a name="compression-mode-enabled"></a>

<!-- signature:riwo.websocket.compression-mode.enabled -->

要求压缩本次消息。流上未启用 `permessage-deflate` 时报告 errc::unsupported_extension。

#### `riwo::websocket::compression_mode::disabled` <a name="compression-mode-disabled"></a>

<!-- signature:riwo.websocket.compression-mode.disabled -->

本次消息按未压缩形式写入。

### `write_options` <a name="members-stream-write-options"></a>

#### `riwo::websocket::write_options::compression` <a name="write-options-compression"></a>

<!-- signature:riwo.websocket.write-options.compression -->

选择单次消息写入的压缩方式，默认为 automatic。

### `message_type` <a name="members-stream-message-type"></a>

#### `riwo::websocket::message_type::text` <a name="message-type-text"></a>

<!-- signature:riwo.websocket.message-type.text -->

表示 UTF-8 文本消息。流在读写文本帧时验证 UTF-8。

#### `riwo::websocket::message_type::binary` <a name="message-type-binary"></a>

<!-- signature:riwo.websocket.message-type.binary -->

表示字节按二进制数据处理的消息。

### `connection_state` <a name="members-stream-connection-state"></a>

#### `riwo::websocket::connection_state::idle` <a name="connection-state-idle"></a>

<!-- signature:riwo.websocket.connection-state.idle -->

流尚未接管连接。

#### `riwo::websocket::connection_state::open` <a name="connection-state-open"></a>

<!-- signature:riwo.websocket.connection-state.open -->

已接管连接，可执行数据操作。

#### `riwo::websocket::connection_state::closing` <a name="connection-state-closing"></a>

<!-- signature:riwo.websocket.connection-state.closing -->

关闭序列已经开始。

#### `riwo::websocket::connection_state::closed` <a name="connection-state-closed"></a>

<!-- signature:riwo.websocket.connection-state.closed -->

传输已经关闭。

#### `riwo::websocket::connection_state::failed` <a name="connection-state-failed"></a>

<!-- signature:riwo.websocket.connection-state.failed -->

流记录了终止性的传输或协议错误。

### `close_info` <a name="members-stream-close-info"></a>

#### `riwo::websocket::close_info::code` <a name="close-info-code"></a>

<!-- signature:riwo.websocket.close-info.code -->

若关闭帧有状态码，则保存对端提供的关闭状态。

#### `riwo::websocket::close_info::reason` <a name="close-info-reason"></a>

<!-- signature:riwo.websocket.close-info.reason -->

拥有对端提供的关闭原因字节。

#### `riwo::websocket::close_info::clean` <a name="close-info-clean"></a>

<!-- signature:riwo.websocket.close-info.clean -->

表示关闭序列是否正常完成。

### `basic_message` <a name="members-stream-basic-message"></a>

#### `riwo::websocket::basic_message::type` <a name="message-body-type"></a>

<!-- signature:riwo.websocket.message.type -->

完整消息的文本或二进制类型，默认为二进制。

#### `riwo::websocket::basic_message::body` <a name="message-body"></a>

<!-- signature:riwo.websocket.message.body -->

以调用方选择的 Buffer 类型保存完整消息。

### `basic_data_frame` <a name="members-stream-basic-data-frame"></a>

#### `riwo::websocket::basic_data_frame::type` <a name="data-frame-type"></a>

<!-- signature:riwo.websocket.data-frame.type -->

帧所属消息的文本或二进制类型。

#### `riwo::websocket::basic_data_frame::body` <a name="data-frame-body"></a>

<!-- signature:riwo.websocket.data-frame.body -->

以调用方选择的 Buffer 类型保存当前帧的负载。

#### `riwo::websocket::basic_data_frame::continuation` <a name="data-frame-continuation"></a>

<!-- signature:riwo.websocket.data-frame.continuation -->

帧为分片消息的后续帧时为 true。

#### `riwo::websocket::basic_data_frame::fin` <a name="data-frame-fin"></a>

<!-- signature:riwo.websocket.data-frame.fin -->

最终分片或单帧完整消息时为 true。

### `message_chunk` <a name="members-stream-message-chunk"></a>

#### `riwo::websocket::message_chunk::type` <a name="message-chunk-type"></a>

<!-- signature:riwo.websocket.message-chunk.type -->

数据块所属消息的文本或二进制类型。

#### `riwo::websocket::message_chunk::body` <a name="message-chunk-body"></a>

<!-- signature:riwo.websocket.message-chunk.body -->

借用当前数据块的字节。需要保留数据时，应在回调内复制。

#### `riwo::websocket::message_chunk::offset` <a name="message-chunk-offset"></a>

<!-- signature:riwo.websocket.message-chunk.offset -->

当前数据块在消息中的字节偏移，从零开始。

#### `riwo::websocket::message_chunk::first` <a name="message-chunk-first"></a>

<!-- signature:riwo.websocket.message-chunk.first -->

当前块是消息送达的第一块时为 true。

#### `riwo::websocket::message_chunk::last` <a name="message-chunk-last"></a>

<!-- signature:riwo.websocket.message-chunk.last -->

当前块是消息送达的最后一块时为 true。

### `message_info` <a name="members-stream-message-info"></a>

#### `riwo::websocket::message_info::type` <a name="message-info-type"></a>

<!-- signature:riwo.websocket.message-info.type -->

已消费消息的文本或二进制类型。

#### `riwo::websocket::message_info::size` <a name="message-info-size"></a>

<!-- signature:riwo.websocket.message-info.size -->

consume() 送达的消息总字节数。

### `adopt_options` <a name="members-stream-adopt-options"></a>

#### `riwo::websocket::adopt_options::stream_role` <a name="adopt-options-stream-role"></a>

<!-- signature:riwo.websocket.adopt-options.stream-role -->

本端角色为客户端或服务端，决定适用的掩码规则。

#### `riwo::websocket::adopt_options::pending_data` <a name="adopt-options-pending-data"></a>

<!-- signature:riwo.websocket.adopt-options.pending-data -->

拥有传输层在握手之后已读出的额外字节。流先消费这些字节，再从通道读取。

#### `riwo::websocket::adopt_options::negotiated_subprotocol` <a name="adopt-options-negotiated-subprotocol"></a>

<!-- signature:riwo.websocket.adopt-options.negotiated-subprotocol -->

拥有本次连接协商出的子协议名称，若未选择则为空。

#### `riwo::websocket::adopt_options::negotiated_extensions` <a name="adopt-options-negotiated-extensions"></a>

<!-- signature:riwo.websocket.adopt-options.negotiated-extensions -->

拥有已协商的扩展。接管连接时验证流是否支持这些扩展。

### `basic_stream` <a name="members-stream-basic-stream"></a>

#### `riwo::websocket::basic_stream::executor_type` <a name="stream-executor-type"></a>

<!-- signature:riwo.websocket.stream.executor-type -->

流所用的执行器模板参数。

#### `riwo::websocket::basic_stream::executor_t` <a name="stream-executor-t"></a>

<!-- signature:riwo.websocket.stream.executor-t -->

executor_type 的别名。

#### `riwo::websocket::basic_stream::config_t` <a name="stream-config-t"></a>

<!-- signature:riwo.websocket.stream.config-t -->

stream_config 的别名。

#### `riwo::websocket::basic_stream::close_frame_t` <a name="stream-close-frame-t"></a>

<!-- signature:riwo.websocket.stream.close-frame-t -->

发起关闭时使用的 close frame 值。

#### `riwo::websocket::basic_stream::close_info_t` <a name="stream-close-info-t"></a>

<!-- signature:riwo.websocket.stream.close-info-t -->

连接终止后保留的关闭信息。

#### `riwo::websocket::basic_stream::ctrl_payload_t` <a name="stream-ctrl-payload-t"></a>

<!-- signature:riwo.websocket.stream.ctrl-payload-t -->

为 ping 与 pong 提供自有字节的负载类型。

#### `riwo::websocket::basic_stream::closed_callback_t` <a name="stream-closed-callback-t"></a>

<!-- signature:riwo.websocket.stream.closed-callback-t -->

接收关闭信息的回调类型。

#### `riwo::websocket::basic_stream::message_chunk_t` <a name="stream-message-chunk-t"></a>

<!-- signature:riwo.websocket.stream.message-chunk-t -->

收到的消息中借用的一个数据块。

#### `riwo::websocket::basic_stream::message_info_t` <a name="stream-message-info-t"></a>

<!-- signature:riwo.websocket.stream.message-info-t -->

已消费的传入消息的元数据。

#### `riwo::websocket::basic_stream::adopt_options_t` <a name="stream-adopt-options-t"></a>

<!-- signature:riwo.websocket.stream.adopt-options-t -->

握手后接管连接时使用的选项。

#### `riwo::websocket::basic_stream::connection_t` <a name="stream-connection-t"></a>

<!-- signature:riwo.websocket.stream.connection-t -->

底层 HTTP 双工通道，使用流的执行器特化。

#### `riwo::websocket::basic_stream::connection_ptr` <a name="stream-connection-ptr"></a>

<!-- signature:riwo.websocket.stream.connection-ptr -->

适用于 adopt() 的 `connection_t` 共享指针。

#### `riwo::websocket::basic_stream::recv_buf` <a name="stream-recv-buf"></a>

<!-- signature:riwo.websocket.stream.recv-buf -->

将 basic_message 绑定到调用方选择的缓冲区类型。

#### `riwo::websocket::basic_stream::body_type` <a name="stream-body-type"></a>

<!-- signature:riwo.websocket.stream.body-type -->

message_type 的别名。

#### `riwo::websocket::basic_stream::task_token_v` <a name="stream-task-token-v"></a>

<!-- signature:riwo.websocket.stream.task-token-v -->

检查必须交付结果或错误的任务所接收的完成令牌。不能使用 detached。

#### `riwo::websocket::basic_stream::completion_token_v` <a name="stream-completion-token-v"></a>

<!-- signature:riwo.websocket.stream.completion-token-v -->

检查允许 detached 完成的操作所使用的完成令牌，包括支持的超时包装。

#### `riwo::websocket::basic_stream::control_callback_v` <a name="stream-control-callback-v"></a>

<!-- signature:riwo.websocket.stream.control-callback-v -->

检查回调能否接收可变的 ctrl_payload 引用。

#### `riwo::websocket::basic_stream::~basic_stream` <a name="stream-destroy-basic-stream"></a>

<!-- signature:riwo.websocket.stream.destroy-basic-stream -->

释放流并清理传输。如果应用需要观察关闭握手完成，应显式调用 close()。

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-constructor-default"></a>

<!-- signature:riwo.websocket.stream.constructor-default -->

用当前 Riwo 执行器和默认配置构造处于空闲状态的流。

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-constructor-config"></a>

<!-- signature:riwo.websocket.stream.constructor-config -->

用当前 Riwo 执行器和给定的限制与设置构造空闲流。

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-constructor-executor"></a>

<!-- signature:riwo.websocket.stream.constructor-executor -->

用给定的兼容执行器及可选配置构造空闲流。

#### `riwo::websocket::basic_stream::basic_stream` <a name="stream-move-constructor"></a>

<!-- signature:riwo.websocket.stream.move-constructor -->

将流状态的所有权转移至目标对象。

#### `riwo::websocket::basic_stream::operator =` <a name="stream-move-assignment"></a>

<!-- signature:riwo.websocket.stream.move-assignment -->

将流状态转移至目标并返回 `*this`。替换活动流前，应先完成工作或关闭流。

### 概念约束 <a name="members-stream-concepts"></a>

#### `riwo::websocket::concepts::buffer` <a name="stream-buffer-concept"></a>

<!-- signature:riwo.websocket.stream.buffer-concept -->

约束类型化 WebSocket 消息与帧操作接受的缓冲区。接受 [Core](../modules/core-index.md) 缓冲区类型，数组缓冲区除外。

## 相关页面 <a name="related"></a>

- [WebSocket 客户端握手与消息](client-api.md)
- [WebSocket 服务端路由与握手](server-api.md)
- [WebSocket echo 示例](echo-example.md)
