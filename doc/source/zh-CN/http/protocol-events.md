引擎通过变体传递协议事件并接收协议动作。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/event.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

用流令牌关联同一请求或响应的头字段、数据和完成事件。借用的事件数据应在回调期间使用，或复制后留待以后使用。按引擎角色与当前流阶段提交动作，再通过 produce() 提取输出。

## 公开 API <a name="declarations"></a>

### `riwo::http::stream_token_t` <a name="stream-token-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-token-t -->

标识应用层流，与 HTTP/2 线路流 ID 分开。

### `riwo::http::request_head_event` <a name="request-head-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event -->

通知收到的请求头和消息体模式。

### `riwo::http::request_head_event::stream` <a name="request-head-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-stream -->

标识该请求流的令牌。

### `riwo::http::request_head_event::head` <a name="request-head-event-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-head -->

已解析的请求起始行和字段集合。

### `riwo::http::request_head_event::body` <a name="request-head-event-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-body -->

请求头之后数据的分帧描述。

### `riwo::http::request_head_event::version` <a name="request-head-event-version"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-version -->

请求使用的线路版本。

### `riwo::http::response_head_event` <a name="response-head-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event -->

通知收到的响应头和消息体模式。

### `riwo::http::response_head_event::stream` <a name="response-head-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-stream -->

标识此响应所对应请求的令牌。

### `riwo::http::response_head_event::head` <a name="response-head-event-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-head -->

已解析的状态和响应字段。

### `riwo::http::response_head_event::body` <a name="response-head-event-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-body -->

响应头之后数据的分帧描述。

### `riwo::http::response_head_event::version` <a name="response-head-event-version"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-version -->

响应使用的线路版本。

### `riwo::http::body_data_event` <a name="body-data-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.body-data-event -->

传递某条流的一段消息体数据。

### `riwo::http::body_data_event::stream` <a name="body-data-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.body-data-event-stream -->

标识该消息体片段所属的流。

### `riwo::http::body_data_event::data` <a name="body-data-event-data"></a>

<!-- signature:riwo.http.protocol.protocol-events.body-data-event-data -->

借用的字节。调用方需要保留时应在回调中复制。

### `riwo::http::trailers_event` <a name="trailers-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.trailers-event -->

传递在消息体之后收到的字段。

### `riwo::http::trailers_event::stream` <a name="trailers-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.trailers-event-stream -->

标识发送尾字段的流。

### `riwo::http::trailers_event::trailers` <a name="trailers-event-trailers"></a>

<!-- signature:riwo.http.protocol.protocol-events.trailers-event-trailers -->

收到的尾字段。

### `riwo::http::stream_end_event` <a name="stream-end-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-end-event -->

通知此消息流没有更多输入。

### `riwo::http::stream_end_event::stream` <a name="stream-end-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-end-event-stream -->

输入已结束的流令牌。

### `riwo::http::stream_reset_event` <a name="stream-reset-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-reset-event -->

通知流在正常完成前已重置。

### `riwo::http::stream_reset_event::stream` <a name="stream-reset-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-reset-event-stream -->

标识已重置的流。

### `riwo::http::stream_reset_event::error` <a name="stream-reset-event-error"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-reset-event-error -->

与重置有关的诊断信息。

### `riwo::http::connection_event_kind` <a name="connection-event-kind"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind -->

区分连接级通知。

### `riwo::http::connection_event_kind::settings` <a name="connection-event-kind-settings"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-settings -->

设置通知，由 HTTP/2 使用。

### `riwo::http::connection_event_kind::goaway` <a name="connection-event-kind-goaway"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-goaway -->

对端发送 GOAWAY 时的关闭通知。

### `riwo::http::connection_event_kind::input_finished` <a name="connection-event-kind-input-finished"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-input-finished -->

传输或引擎边界的输入已结束。

### `riwo::http::connection_event_kind::closed` <a name="connection-event-kind-closed"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-closed -->

连接关闭通知。

### `riwo::http::connection_event` <a name="connection-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event -->

连接级事件，可携带诊断信息和最后一条流的令牌。

### `riwo::http::connection_event::kind` <a name="connection-event-kind-2"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-2 -->

指定此事件表示哪一种连接通知。

### `riwo::http::connection_event::error` <a name="connection-event-error"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-error -->

与状态转换有关的可选错误信息。

### `riwo::http::connection_event::last_stream` <a name="connection-event-last-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-last-stream -->

事件提供流信息时，记录最后一条相关流的令牌。

### `riwo::http::protocol_event_t` <a name="protocol-event-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.protocol-event-t -->

传给协议事件处理函数的输入事件变体。

### `riwo::http::open_request_action` <a name="open-request-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action -->

发起客户端请求。

### `riwo::http::open_request_action::stream` <a name="open-request-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action-stream -->

新请求的非零应用层流令牌。

### `riwo::http::open_request_action::head` <a name="open-request-action-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action-head -->

待发送的请求行和头字段。

### `riwo::http::open_request_action::body` <a name="open-request-action-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action-body -->

请求使用的消息体分帧方式。

### `riwo::http::send_response_action` <a name="send-response-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action -->

为已打开的请求提交待发送的服务端响应头。

### `riwo::http::send_response_action::stream` <a name="send-response-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action-stream -->

标识待响应请求的令牌。

### `riwo::http::send_response_action::head` <a name="send-response-action-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action-head -->

待序列化的状态和字段集合。

### `riwo::http::send_response_action::body` <a name="send-response-action-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action-body -->

响应用的消息体分帧方式。

### `riwo::http::send_data_action` <a name="send-data-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action -->

为已有流排入一段消息体数据。

### `riwo::http::send_data_action::stream` <a name="send-data-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action-stream -->

待写入的流令牌。

### `riwo::http::send_data_action::data` <a name="send-data-action-data"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action-data -->

随动作转交引擎的自有字节数组。

### `riwo::http::send_data_action::end_stream` <a name="send-data-action-end-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action-end-stream -->

标记已提交的数据是该流的最后一个片段。

### `riwo::http::send_trailers_action` <a name="send-trailers-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-trailers-action -->

在消息体数据后发送尾字段。

### `riwo::http::send_trailers_action::stream` <a name="send-trailers-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-trailers-action-stream -->

尾字段所属的流令牌。

### `riwo::http::send_trailers_action::trailers` <a name="send-trailers-action-trailers"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-trailers-action-trailers -->

待作为尾字段序列化的字段集合。

### `riwo::http::reset_stream_action` <a name="reset-stream-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.reset-stream-action -->

请求引擎重置已有流。

### `riwo::http::reset_stream_action::stream` <a name="reset-stream-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.reset-stream-action-stream -->

待重置的流令牌。

### `riwo::http::reset_stream_action::wire_error_code` <a name="reset-stream-action-wire-error-code"></a>

<!-- signature:riwo.http.protocol.protocol-events.reset-stream-action-wire-error-code -->

线路协议支持时附带的原生错误值。

### `riwo::http::shutdown_action` <a name="shutdown-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.shutdown-action -->

请求关闭连接。

### `riwo::http::shutdown_action::wire_error_code` <a name="shutdown-action-wire-error-code"></a>

<!-- signature:riwo.http.protocol.protocol-events.shutdown-action-wire-error-code -->

所选协议能传递关闭理由时，提供原生连接关闭原因。

### `riwo::http::shutdown_action::last_stream` <a name="shutdown-action-last-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.shutdown-action-last-stream -->

与关闭边界对应的可选最后流令牌。

### `riwo::http::protocol_action_t` <a name="protocol-action-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.protocol-action-t -->

submit() 接收的动作变体。

### `riwo::http::event_flow` <a name="event-flow"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow -->

指示引擎应继续还是暂停事件处理。

### `riwo::http::event_flow::continue_` <a name="event-flow-continue"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-continue -->

继续处理可用输入。

### `riwo::http::event_flow::pause` <a name="event-flow-pause"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-pause -->

暂时停止处理后续输入并保留尚未消费的部分。

### `riwo::http::event_flow::Continue` <a name="event-flow-continue-2"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-continue-2 -->

continue_ 的兼容别名。

### `riwo::http::event_flow::Pause` <a name="event-flow-pause-2"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-pause-2 -->

pause 的兼容别名。

### `riwo::http::protocol_event_handler_t` <a name="protocol-event-handler-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.protocol-event-handler-t -->

输入事件的回调签名。处理当前事件后，若无法立即处理更多数据，返回 pause。

## 错误 <a name="errors"></a>

流重置与连接事件可以携带 error_info。动作因当前角色或流状态被拒绝时，通过引擎的 sys_expected 结果报告。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)

[协议引擎示例](protocol-example.md)演示了在客户端和服务端之间传输字节，并检查各次调用消费和产生的字节数。
