## 头文件和 CMake {#header-and-cmake}

按所用的接口包含下列头文件。

- `<riwo/http/session/client_session.h>`
- `<riwo/http/session/server_session.h>`
- `<riwo/http/session/session_stream.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 {#behavior}

`client_session` 为传出的请求流预留容量，`server_session` 接受传入的流。每个 `session_stream`提供该交换的请求、消息体状态、响应操作与协议能力。常规应用使用客户端与服务端交换封装，由封装在交换执行器上管理这些操作。

## 公开声明 {#declarations}

### `client_session` {#members-client-session}

#### `riwo::http::client_session::executor_type` {#runtime-session-client-session-client-session-executor-type}

{{signature:riwo.http.runtime.session-client-session.client-session-executor-type}}

表示此接口使用的执行器类型。

#### `riwo::http::client_session::executor_t` {#runtime-session-client-session-client-session-executor-t}

{{signature:riwo.http.runtime.session-client-session.client-session-executor-t}}

executor_type 的别名。

#### `riwo::http::client_session::open_handler_t` {#runtime-session-client-session-client-session-open-handler-t}

{{signature:riwo.http.runtime.session-client-session.client-session-open-handler-t}}

接收错误码和共享会话流的完成回调。

#### `riwo::http::client_session::shutdown_handler_t` {#runtime-session-client-session-client-session-shutdown-handler-t}

{{signature:riwo.http.runtime.session-client-session.client-session-shutdown-handler-t}}

接收错误码的完成回调。

#### `riwo::http::client_session::client_session` {#runtime-session-client-session-client-session}

{{signature:riwo.http.runtime.session-client-session.client-session}}

按默认状态初始化 client_session 对象。

#### `riwo::http::client_session::~client_session` {#runtime-session-client-session-client-session-destroy-client-session}

{{signature:riwo.http.runtime.session-client-session.client-session-destroy-client-session}}

按 client_session 的所有权契约释放对象持有的资源。

#### `riwo::http::client_session::try_reserve_stream` {#runtime-session-client-session-client-session-try-reserve-stream}

{{signature:riwo.http.runtime.session-client-session.client-session-try-reserve-stream}}

尝试预留传出流槽位。基类检查 available_stream_capacity()，后端可实际预留。

#### `riwo::http::client_session::release_stream` {#runtime-session-client-session-client-session-release-stream}

{{signature:riwo.http.runtime.session-client-session.client-session-release-stream}}

通知后端可释放流槽位，以及相应连接是否可复用。

#### `riwo::http::client_session::set_release_handler` {#runtime-session-client-session-client-session-set-release-handler}

{{signature:riwo.http.runtime.session-client-session.client-session-set-release-handler}}

为后端流释放通知提供回调。基类实现会忽略回调。

#### `riwo::http::client_session::open_sync` {#runtime-session-client-session-client-session-open-sync}

{{signature:riwo.http.runtime.session-client-session.client-session-open-sync}}

为给定请求头和消息体描述尝试打开传出流。默认实现报告 `errc::operation_not_supported`。

#### `riwo::http::client_session::graceful_shutdown` {#runtime-session-client-session-client-session-graceful-shutdown}

{{signature:riwo.http.runtime.session-client-session.client-session-graceful-shutdown}}

开始排空会话，通过回调报告完成或失败。

#### `riwo::http::client_session::get_executor` {#runtime-session-client-session-client-session-get-executor}

{{signature:riwo.http.runtime.session-client-session.client-session-get-executor}}

返回与对象关联的执行器。

#### `riwo::http::client_session::selected_protocol` {#runtime-session-client-session-client-session-selected-protocol}

{{signature:riwo.http.runtime.session-client-session.client-session-selected-protocol}}

返回会话协商的 HTTP 版本。

#### `riwo::http::client_session::available_stream_capacity` {#runtime-session-client-session-client-session-available-stream-capacity}

{{signature:riwo.http.runtime.session-client-session.client-session-available-stream-capacity}}

报告会话还能接受的传出流数量。

#### `riwo::http::client_session::draining` {#runtime-session-client-session-client-session-draining}

{{signature:riwo.http.runtime.session-client-session.client-session-draining}}

后端正在关闭会话且不再接受常规新操作时为 true。

#### `riwo::http::client_session::closed` {#runtime-session-client-session-client-session-closed}

{{signature:riwo.http.runtime.session-client-session.client-session-closed}}

报告会话是否已经关闭。

### 公开类型与自由函数 {#members-types-and-free-functions}

#### `riwo::http::client_session_ptr` {#runtime-session-client-session-client-session-ptr}

{{signature:riwo.http.runtime.session-client-session.client-session-ptr}}

`std::shared_ptr<client_session>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::server_session_ptr` {#runtime-session-server-session-server-session-ptr}

{{signature:riwo.http.runtime.session-server-session.server-session-ptr}}

`std::shared_ptr<server_session>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::session_stream_ptr` {#runtime-session-session-stream-session-stream-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-ptr}}

`std::shared_ptr<session_stream>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::make_body_duplex_state` {#runtime-session-session-stream-make-body-duplex-state}

{{signature:riwo.http.runtime.session-session-stream.make-body-duplex-state}}

用给定的消息体读写状态、端点、持有者与取消回调构造共享双工状态，供会话实现进行适配。

#### `riwo::http::make_body_duplex_state` {#runtime-session-session-stream-make-body-duplex-state-2}

{{signature:riwo.http.runtime.session-session-stream.make-body-duplex-state-2}}

用给定的消息体读写状态、端点、持有者与取消回调构造共享双工状态，供会话实现进行适配。

### `server_session` {#members-server-session}

#### `riwo::http::server_session` {#runtime-session-server-session-server-session}

{{signature:riwo.http.runtime.session-server-session.server-session}}

用于接受传入 HTTP 请求流并排空服务端连接的协议无关接口。

#### `riwo::http::server_session::executor_type` {#runtime-session-server-session-server-session-executor-type}

{{signature:riwo.http.runtime.session-server-session.server-session-executor-type}}

表示此接口使用的执行器类型。

#### `riwo::http::server_session::executor_t` {#runtime-session-server-session-server-session-executor-t}

{{signature:riwo.http.runtime.session-server-session.server-session-executor-t}}

executor_type 的别名。

#### `riwo::http::server_session::accept_handler_t` {#runtime-session-server-session-server-session-accept-handler-t}

{{signature:riwo.http.runtime.session-server-session.server-session-accept-handler-t}}

接收错误码和共享会话流的完成回调。

#### `riwo::http::server_session::shutdown_handler_t` {#runtime-session-server-session-server-session-shutdown-handler-t}

{{signature:riwo.http.runtime.session-server-session.server-session-shutdown-handler-t}}

接收错误码的完成回调。

#### `riwo::http::server_session::server_session` {#runtime-session-server-session-server-session-2}

{{signature:riwo.http.runtime.session-server-session.server-session-2}}

按默认状态初始化 server_session 对象。

#### `riwo::http::server_session::~server_session` {#runtime-session-server-session-server-session-destroy-server-session}

{{signature:riwo.http.runtime.session-server-session.server-session-destroy-server-session}}

按 server_session 的所有权契约释放对象持有的资源。

#### `riwo::http::server_session::accept` {#runtime-session-server-session-server-session-accept}

{{signature:riwo.http.runtime.session-server-session.server-session-accept}}

等待传入请求流，并通过回调交付流及可能发生的错误。

#### `riwo::http::server_session::graceful_shutdown` {#runtime-session-server-session-server-session-graceful-shutdown}

{{signature:riwo.http.runtime.session-server-session.server-session-graceful-shutdown}}

开始排空会话，通过回调报告完成或失败。

#### `riwo::http::server_session::get_executor` {#runtime-session-server-session-server-session-get-executor}

{{signature:riwo.http.runtime.session-server-session.server-session-get-executor}}

返回与对象关联的执行器。

#### `riwo::http::server_session::selected_protocol` {#runtime-session-server-session-server-session-selected-protocol}

{{signature:riwo.http.runtime.session-server-session.server-session-selected-protocol}}

返回会话协商的 HTTP 版本。

#### `riwo::http::server_session::draining` {#runtime-session-server-session-server-session-draining}

{{signature:riwo.http.runtime.session-server-session.server-session-draining}}

后端正在关闭会话且不再接受常规新操作时为 true。

#### `riwo::http::server_session::closed` {#runtime-session-server-session-server-session-closed}

{{signature:riwo.http.runtime.session-server-session.server-session-closed}}

报告会话是否已经关闭。

### `session_stream` {#members-session-stream}

#### `riwo::http::session_stream::endpoint_t` {#runtime-session-session-stream-session-stream-endpoint-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-endpoint-t}}

表示传输地址使用的 TCP 套接字端点类型。

#### `riwo::http::session_stream::duplex_state_ptr` {#runtime-session-session-stream-session-stream-duplex-state-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-duplex-state-ptr}}

`std::shared_ptr<detail::duplex_state>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::session_stream::body_reader_state_ptr` {#runtime-session-session-stream-session-stream-body-reader-state-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-body-reader-state-ptr}}

`std::shared_ptr<detail::body_reader_state>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::session_stream::body_writer_state_ptr` {#runtime-session-session-stream-session-stream-body-writer-state-ptr}

{{signature:riwo.http.runtime.session-session-stream.session-stream-body-writer-state-ptr}}

`std::shared_ptr<detail::body_writer_state>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::session_stream::response_handler_t` {#runtime-session-session-stream-session-stream-response-handler-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-response-handler-t}}

接收错误码和响应头的完成回调。

#### `riwo::http::session_stream::operation_handler_t` {#runtime-session-session-stream-session-stream-operation-handler-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-operation-handler-t}}

接收错误码的完成回调。

#### `riwo::http::session_stream::duplex_handler_t` {#runtime-session-session-stream-session-stream-duplex-handler-t}

{{signature:riwo.http.runtime.session-session-stream.session-stream-duplex-handler-t}}

接收错误码和共享双工状态的完成回调。

#### `riwo::http::session_stream::session_stream` {#runtime-session-session-stream-session-stream}

{{signature:riwo.http.runtime.session-session-stream.session-stream}}

按默认状态初始化 session_stream 对象。

#### `riwo::http::session_stream::~session_stream` {#runtime-session-session-stream-session-stream-destroy-session-stream}

{{signature:riwo.http.runtime.session-session-stream.session-stream-destroy-session-stream}}

按 session_stream 的所有权契约释放对象持有的资源。

#### `riwo::http::session_stream::capabilities` {#runtime-session-session-stream-session-stream-capabilities}

{{signature:riwo.http.runtime.session-session-stream.session-stream-capabilities}}

报告当前 HTTP 流与协议角色可执行的操作。

#### `riwo::http::session_stream::request` {#runtime-session-session-stream-session-stream-request}

{{signature:riwo.http.runtime.session-session-stream.session-stream-request}}

返回此流所代表的请求头副本。

#### `riwo::http::session_stream::inbound_body` {#runtime-session-session-stream-session-stream-inbound-body}

{{signature:riwo.http.runtime.session-session-stream.session-stream-inbound-body}}

返回读取此流传入消息体所用状态的共享所有权。

#### `riwo::http::session_stream::outbound_body` {#runtime-session-session-stream-session-stream-outbound-body}

{{signature:riwo.http.runtime.session-session-stream.session-stream-outbound-body}}

返回写入此流传出消息体所用状态的共享所有权。

#### `riwo::http::session_stream::wait_response_sync` {#runtime-session-session-stream-session-stream-wait-response-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-wait-response-sync}}

在兼容流上同步等待响应头。默认实现报告 operation_not_supported。

#### `riwo::http::session_stream::wait_response` {#runtime-session-session-stream-session-stream-wait-response}

{{signature:riwo.http.runtime.session-session-stream.session-stream-wait-response}}

向回调交付响应头或错误。默认实现报告 operation_not_supported。

#### `riwo::http::session_stream::respond_sync` {#runtime-session-session-stream-session-stream-respond-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-respond-sync}}

用给定的消息体分帧规格开始同步响应。默认实现报告 operation_not_supported。

#### `riwo::http::session_stream::respond` {#runtime-session-session-stream-session-stream-respond}

{{signature:riwo.http.runtime.session-session-stream.session-stream-respond}}

用给定响应头和消息体规格开始响应，并通过回调报告错误码。

#### `riwo::http::session_stream::inform_sync` {#runtime-session-session-stream-session-stream-inform-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-inform-sync}}

在支持的流上同步发送临时信息响应。

#### `riwo::http::session_stream::inform` {#runtime-session-session-stream-session-stream-inform}

{{signature:riwo.http.runtime.session-session-stream.session-stream-inform}}

发送临时信息响应，并通过回调报告操作状态。

#### `riwo::http::session_stream::open_duplex_sync` {#runtime-session-session-stream-session-stream-open-duplex-sync}

{{signature:riwo.http.runtime.session-session-stream.session-stream-open-duplex-sync}}

尝试同步完成协议的双工移交。服务端角色可提供可选响应头。

#### `riwo::http::session_stream::open_duplex` {#runtime-session-session-stream-session-stream-open-duplex}

{{signature:riwo.http.runtime.session-session-stream.session-stream-open-duplex}}

尝试进行协议相关的双工移交，并经回调返回共享双工状态。

#### `riwo::http::session_stream::cancel` {#runtime-session-session-stream-session-stream-cancel}

{{signature:riwo.http.runtime.session-session-stream.session-stream-cancel}}

请求取消此交换流。

#### `riwo::http::session_stream::selected_protocol` {#runtime-session-session-stream-session-stream-selected-protocol}

{{signature:riwo.http.runtime.session-session-stream.session-stream-selected-protocol}}

返回此流协商的协议。

#### `riwo::http::session_stream::response_protocol` {#runtime-session-session-stream-session-stream-response-protocol}

{{signature:riwo.http.runtime.session-session-stream.session-stream-response-protocol}}

返回生成响应时使用的版本。默认返回 selected_protocol()。

#### `riwo::http::session_stream::remote_endpoint` {#runtime-session-session-stream-session-stream-remote-endpoint}

{{signature:riwo.http.runtime.session-session-stream.session-stream-remote-endpoint}}

返回远端套接字端点并单独报告错误。默认实现报告 operation_not_supported。

#### `riwo::http::session_stream::local_endpoint` {#runtime-session-session-stream-session-stream-local-endpoint}

{{signature:riwo.http.runtime.session-session-stream.session-stream-local-endpoint}}

返回本地套接字端点并单独报告错误。默认实现报告 operation_not_supported。

#### `riwo::http::session_stream::reusable` {#runtime-session-session-stream-session-stream-reusable}

{{signature:riwo.http.runtime.session-session-stream.session-stream-reusable}}

报告此流是否允许复用会话，默认为 false。

#### `riwo::http::session_stream::delivery` {#runtime-session-session-stream-session-stream-delivery}

{{signature:riwo.http.runtime.session-session-stream.session-stream-delivery}}

报告失败请求是否可能进入处理。默认按 possibly_processed 处理。

#### `riwo::http::session_stream::protocol_extension` {#runtime-session-session-stream-session-stream-protocol-extension}

{{signature:riwo.http.runtime.session-session-stream.session-stream-protocol-extension}}

返回借用的指定类型扩展指针，未提供时返回空。默认返回空。

## 错误与生命周期 {#errors}

能力取决于协议和角色。没有实现的默认会话流操作报告 operation_not_supported。使用返回的响应或双工状态前应检查回调错误或 `error_code`。若希望已有操作得以结束，通过 `graceful_shutdown()` 发起排空。

## 相关页面 {#related}

- {{page:api.http.transport}}
- {{page:api.http.client}}
- {{page:api.http.server}}
- {{page:http.example.protocol}}
