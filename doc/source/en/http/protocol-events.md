The engine delivers protocol events and accepts protocol actions as variants.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/event.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Use a stream token to associate related headers, data and completion. Handle borrowed body data during the callback or copy it for later use. Submit actions appropriate to the engine's role and stream phase; output can be drained afterward with produce().

## Public API <a name="declarations"></a>

### `riwo::http::stream_token_t` <a name="stream-token-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-token-t -->

Identifies an application-level stream independently from an HTTP/2 wire stream ID.

### `riwo::http::request_head_event` <a name="request-head-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event -->

Announces an incoming request head and its body mode.

### `riwo::http::request_head_event::stream` <a name="request-head-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-stream -->

Token identifying this request stream.

### `riwo::http::request_head_event::head` <a name="request-head-event-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-head -->

Parsed request start line and field collection.

### `riwo::http::request_head_event::body` <a name="request-head-event-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-body -->

Framing description for data that follows the request head.

### `riwo::http::request_head_event::version` <a name="request-head-event-version"></a>

<!-- signature:riwo.http.protocol.protocol-events.request-head-event-version -->

Wire version used for the request.

### `riwo::http::response_head_event` <a name="response-head-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event -->

Announces an incoming response head and its body mode.

### `riwo::http::response_head_event::stream` <a name="response-head-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-stream -->

Token identifying the request associated with this response.

### `riwo::http::response_head_event::head` <a name="response-head-event-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-head -->

Parsed status and response fields.

### `riwo::http::response_head_event::body` <a name="response-head-event-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-body -->

Framing description for data that follows the response head.

### `riwo::http::response_head_event::version` <a name="response-head-event-version"></a>

<!-- signature:riwo.http.protocol.protocol-events.response-head-event-version -->

Wire version used for the response.

### `riwo::http::body_data_event` <a name="body-data-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.body-data-event -->

Delivers a body fragment for a stream.

### `riwo::http::body_data_event::stream` <a name="body-data-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.body-data-event-stream -->

Token identifying the stream with the body fragment.

### `riwo::http::body_data_event::data` <a name="body-data-event-data"></a>

<!-- signature:riwo.http.protocol.protocol-events.body-data-event-data -->

Borrowed bytes. Copy them in the callback when the consumer must retain them.

### `riwo::http::trailers_event` <a name="trailers-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.trailers-event -->

Delivers fields received after the body.

### `riwo::http::trailers_event::stream` <a name="trailers-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.trailers-event-stream -->

Token identifying the stream that sent trailers.

### `riwo::http::trailers_event::trailers` <a name="trailers-event-trailers"></a>

<!-- signature:riwo.http.protocol.protocol-events.trailers-event-trailers -->

Received trailer fields.

### `riwo::http::stream_end_event` <a name="stream-end-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-end-event -->

Announces that no more input is expected for this message stream.

### `riwo::http::stream_end_event::stream` <a name="stream-end-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-end-event-stream -->

Token of the completed input stream.

### `riwo::http::stream_reset_event` <a name="stream-reset-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-reset-event -->

Announces that the stream was reset before normal completion.

### `riwo::http::stream_reset_event::stream` <a name="stream-reset-event-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-reset-event-stream -->

Token identifying the reset stream.

### `riwo::http::stream_reset_event::error` <a name="stream-reset-event-error"></a>

<!-- signature:riwo.http.protocol.protocol-events.stream-reset-event-error -->

Diagnostic information associated with the reset.

### `riwo::http::connection_event_kind` <a name="connection-event-kind"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind -->

Distinguishes connection-level notifications.

### `riwo::http::connection_event_kind::settings` <a name="connection-event-kind-settings"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-settings -->

Settings notification, used by HTTP/2.

### `riwo::http::connection_event_kind::goaway` <a name="connection-event-kind-goaway"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-goaway -->

Shutdown notification from a peer that sent GOAWAY.

### `riwo::http::connection_event_kind::input_finished` <a name="connection-event-kind-input-finished"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-input-finished -->

Input ended at the transport or engine boundary.

### `riwo::http::connection_event_kind::closed` <a name="connection-event-kind-closed"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-closed -->

Connection closure notification.

### `riwo::http::connection_event` <a name="connection-event"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event -->

Connection-wide event, optionally carrying diagnostics and a last stream token.

### `riwo::http::connection_event::kind` <a name="connection-event-kind-2"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-kind-2 -->

Selects the connection notification represented by this event.

### `riwo::http::connection_event::error` <a name="connection-event-error"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-error -->

Optional failure information associated with the transition.

### `riwo::http::connection_event::last_stream` <a name="connection-event-last-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.connection-event-last-stream -->

Last applicable stream if supplied by the event.

### `riwo::http::protocol_event_t` <a name="protocol-event-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.protocol-event-t -->

Variant of input events delivered to the protocol event handler.

### `riwo::http::open_request_action` <a name="open-request-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action -->

Opens an outgoing client request.

### `riwo::http::open_request_action::stream` <a name="open-request-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action-stream -->

Nonzero application stream token for the new request.

### `riwo::http::open_request_action::head` <a name="open-request-action-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action-head -->

Request line and headers to send.

### `riwo::http::open_request_action::body` <a name="open-request-action-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.open-request-action-body -->

Body framing to apply to the request.

### `riwo::http::send_response_action` <a name="send-response-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action -->

Submits an outgoing server response head for an open request.

### `riwo::http::send_response_action::stream` <a name="send-response-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action-stream -->

Token naming the request to answer.

### `riwo::http::send_response_action::head` <a name="send-response-action-head"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action-head -->

Status and field collection to serialize.

### `riwo::http::send_response_action::body` <a name="send-response-action-body"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-response-action-body -->

Body framing to apply to the response.

### `riwo::http::send_data_action` <a name="send-data-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action -->

Queues a body fragment on an existing stream.

### `riwo::http::send_data_action::stream` <a name="send-data-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action-stream -->

Token of the stream to write to.

### `riwo::http::send_data_action::data` <a name="send-data-action-data"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action-data -->

Owned byte vector transferred to the engine with the action.

### `riwo::http::send_data_action::end_stream` <a name="send-data-action-end-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-data-action-end-stream -->

Signals that the submitted data is the stream's final fragment.

### `riwo::http::send_trailers_action` <a name="send-trailers-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-trailers-action -->

Sends trailer fields after body data.

### `riwo::http::send_trailers_action::stream` <a name="send-trailers-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-trailers-action-stream -->

Token of the stream that owns the trailers.

### `riwo::http::send_trailers_action::trailers` <a name="send-trailers-action-trailers"></a>

<!-- signature:riwo.http.protocol.protocol-events.send-trailers-action-trailers -->

Field collection to serialize as trailers.

### `riwo::http::reset_stream_action` <a name="reset-stream-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.reset-stream-action -->

Requests that the engine reset an existing stream.

### `riwo::http::reset_stream_action::stream` <a name="reset-stream-action-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.reset-stream-action-stream -->

Token of the stream to reset.

### `riwo::http::reset_stream_action::wire_error_code` <a name="reset-stream-action-wire-error-code"></a>

<!-- signature:riwo.http.protocol.protocol-events.reset-stream-action-wire-error-code -->

Native error value to include if the wire protocol supports it.

### `riwo::http::shutdown_action` <a name="shutdown-action"></a>

<!-- signature:riwo.http.protocol.protocol-events.shutdown-action -->

Requests connection shutdown.

### `riwo::http::shutdown_action::wire_error_code` <a name="shutdown-action-wire-error-code"></a>

<!-- signature:riwo.http.protocol.protocol-events.shutdown-action-wire-error-code -->

Native connection shutdown reason when the selected protocol carries one.

### `riwo::http::shutdown_action::last_stream` <a name="shutdown-action-last-stream"></a>

<!-- signature:riwo.http.protocol.protocol-events.shutdown-action-last-stream -->

Optional last stream token associated with the shutdown boundary.

### `riwo::http::protocol_action_t` <a name="protocol-action-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.protocol-action-t -->

Variant of actions accepted by submit().

### `riwo::http::event_flow` <a name="event-flow"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow -->

Tells the engine whether event handling should continue or pause.

### `riwo::http::event_flow::continue_` <a name="event-flow-continue"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-continue -->

Continue feeding available input.

### `riwo::http::event_flow::pause` <a name="event-flow-pause"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-pause -->

Stop feeding further input for now and preserve the unconsumed remainder.

### `riwo::http::event_flow::Continue` <a name="event-flow-continue-2"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-continue-2 -->

Compatibility alias for continue_.

### `riwo::http::event_flow::Pause` <a name="event-flow-pause-2"></a>

<!-- signature:riwo.http.protocol.protocol-events.event-flow-pause-2 -->

Compatibility alias for pause.

### `riwo::http::protocol_event_handler_t` <a name="protocol-event-handler-t"></a>

<!-- signature:riwo.http.protocol.protocol-events.protocol-event-handler-t -->

Callback signature for input events. Return pause after handling the current event when the consumer cannot process more data immediately.

## Errors <a name="errors"></a>

Stream reset and connection events can include error_info. The engine reports actions rejected for the current role or stream state through its own sys_expected result.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)

The [protocol engine walkthrough](protocol-example.md) pumps bytes between a client and a server, checking consumed and produced counts.
