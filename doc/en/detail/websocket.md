# WebSocket design and implementation

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/websocket.md)

WebSocket combines HTTP opening negotiation with its own frame and connection state machines. [HTTP transport and sessions](http.md) · [WebSocket usage](../advanced/websocket.md)

## Ownership and execution boundaries

| Owner | State |
| --- | --- |
| Opening client operation | Request and offers, remaining handshake budget, redirect state, and optional diagnostics. It opens an HTTP exchange and eventually adopts the resulting duplex channel. |
| Dedicated server | Its HTTP listener, route/listener mode, queued accept requests, and pending handshakes. Mixed services call `upgrade` on the application server exchange. |
| Stream | Duplex channel, negotiated subprotocol and extensions, lifecycle state, terminal error and close information. |
| Receive engine | Transport read slot, buffered input, parser, fragmentation/UTF-8 state, and optional inflater. |
| Send engine | Prepared frames, active transport write, separate data/control queues, write budgets, and completion sequences. |
| Timers and waiters | Keepalive and close timeout state. Close and write-wait queues retain completion handlers through their respective terminal conditions. |

The stream drives the channel on its executor. Keep initiation, user callbacks, and lifecycle operations serialized by the owner. Within the stream the single active receive and send pumps can overlap. The details below distinguish completed application messages from completed transport operations.

[Stream public surface](../../../riwo/websocket/stream.h) · [Stream state](../../../riwo/websocket/detail/stream/impl.h) · [Transport adapter](../../../riwo/websocket/detail/stream/stream_transport.cpp)

## Opening and channel adoption

~~~mermaid
flowchart TB
    Offer["Opening request with offers"] --> Validate["Validate opening policy and reply"]
    Validate --> Carrier{"Which carrier succeeded?"}
    Carrier -->|HTTP/1.1| Prefix["Connection and buffered prefix"]
    Carrier -->|HTTP/2| H2["Extended CONNECT stream"]
    Prefix --> Adopt["Adopt as a WebSocket stream"]
    H2 --> Adopt
~~~

1. The client resolves its WebSocket endpoint to an HTTP transport request and prepares subprotocol and extension offers. HTTP/1.1 sends an upgrade request and validates the reply status, required fields, accept value, subprotocol, and extensions. The accept value uses the handshake's SHA-1 and Base64 path.
2. A client explicitly requiring HTTP/2 requests Extended CONNECT. The operation waits for peer support on the HTTP/2 session. Successful HTTP/1.1 detaches the byte connection and saved prefix. Successful Extended CONNECT supplies the corresponding HTTP/2 stream.
3. On the server, the request is converted to an upgrade plan. The plan records the immutable HTTP request information, validates opening headers and policy, executes configured validators/selectors, and produces a carrier-specific success or rejection. Async validators and selectors run via the async upgrade path.
4. On a successful exchange, the stream adopts the channel with its role, negotiated parameters, and any remaining input. This configures frame limits, masks, and compression before the first read. Diagnostics retain status and headers when a handshake reply was received.

The dedicated server pairs a valid opening with an accept waiter when using explicit accept mode. If no waiter is ready, it queues the handshake subject to count and time limits. An expired or full queue can produce HTTP 503. A malformed or rejected handshake leaves an eligible accept waiter available for another connection. Stop and cancellation settle waiters and pending handshakes.

[Client opening](../../../riwo/websocket/detail/client.h) · [Handshake preparation](../../../riwo/websocket/detail/client.cpp) · [Upgrade plan](../../../riwo/websocket/detail/server.cpp) · [Accept queue](../../../riwo/websocket/detail/server.h) · [Protocol handshake](../../../riwo/websocket/protocol/handshake.cpp)

## Receive pipeline

1. A read, frame read, or chunk consumer claims the same single receive slot. The engine processes retained bytes first and continues reading transport buffers as needed.
2. The parser checks role-specific masking, opcodes, reserved bits, and frame length. A control frame must be final and have at most 125 bytes. Close validation and ping/pong leave data-message assembly intact.
3. Data processing tracks the initial opcode and continuation frames across input buffers. It validates text UTF-8 and enforces the configured limits for frame and assembled content. A negotiated inflater accounts for decoded bytes across fragments and observes context takeover settings.
4. The selected read target determines how data is delivered. Complete-message reads assemble a message, frame reads expose data-frame boundaries, and consume delivers temporary views. The close/control path can run during a data read, so handler lifetime extends through any permitted asynchronous control callback.

[Frame parser](../../../riwo/websocket/protocol/parser.cpp) · [Receive buffer and states](../../../riwo/websocket/detail/stream/receive_buffer.cpp) · [Receive engine](../../../riwo/websocket/detail/stream/receive_engine.cpp) · [UTF-8 validator](../../../riwo/websocket/protocol/detail/utf8.cpp) · [Deflate runtime](../../../riwo/websocket/detail/permessage_deflate.cpp)

## Send queues and progress

The send side validates the operation, prepares frames, and either starts it or admits it to a bounded queue. Queue accounting covers pending operations and their queued payload bytes. Promotion to the active operation releases queued capacity. Only one transport write is active. Automatic splitting honors the configured fragment size and, where negotiated and selected, compression applies before framing.

Control frames may run between data frames. The scheduler alternates with pending data to avoid starving it. Local graceful close waits behind accepted data writes. Peer-close response and protocol-error close have their own priority and cleanup paths. Queue cancellation removes a pending operation or flags it to be completed when its send state can be safely settled. Transport failure drains writes and reports the stream failure. The async `wait_written` takes a write sequence snapshot and completes once that prefix has settled, reporting any tracked write error.

[Frame builder](../../../riwo/websocket/detail/stream/frame_builder.cpp) · [Send engine and barrier](../../../riwo/websocket/detail/stream/send_engine.cpp)

## Keepalive, close, and error paths

~~~mermaid
flowchart TB
    Start["Local graceful close starts deadline"] --> Flush["Finish accepted data writes"]
    Flush --> Send["Send Close and wait for peer Close"]
    Send --> Result{"Handshake completed?"}
    Result -->|Yes| Clean["Publish clean close and release channel"]
    Result -->|Deadline or failure| Error["Publish terminal failure and release channel"]
~~~

The automatic ping timer tracks the expected payload and consecutive missed replies. After a ping write completes it schedules the next tick. A matching Pong processed by the receive path clears the expected payload and retry count. If misses exceed the configured tolerance, the stream fails. The timer uses a weak owner reference and stops when the owner goes away or the lifecycle no longer permits keepalive.

| Trigger | Transition and completion |
| --- | --- |
| Application requests async close | Set closing, stop keepalive, finish accepted data writes before the local Close, and receive the peer Close. If no receive operation is active once the local Close is sent, start an internal close read. |
| Peer sends Close | Store peer code and reason, stop accepting writes, and send a close response if needed. Use the peer data for the final result. |
| Peer responds, or both sides initiate | Complete the handshake when the required local frame has been written and peer Close observed. Publish the close result and end transport use. |
| Deadline, EOF, or transport error | Settle the close or read/write error and mark terminal close unclean as applicable. Release the channel and complete waiting operations. |
| Protocol error | Preserve the protocol error, optionally send the matching Close, and finish through the protocol-failure path. The close deadline also bounds that attempt. |

The deadline begins during close, covering pending work and the peer's response. The implementation retains terminal close information for later waiters. Cancelling an observer's close wait has a separate path from completing the connection close.

[Control handling](../../../riwo/websocket/detail/stream/impl/control.ipp) · [Automatic ping](../../../riwo/websocket/detail/stream/automatic_ping.cpp) · [Close paths](../../../riwo/websocket/detail/stream/impl/close.ipp) · [Lifecycle and failures](../../../riwo/websocket/detail/stream/impl/lifecycle.ipp)

## Opening retry

`retry_open` sequences request generation, one open, and an optional timer on the client's executor. It retains an attempt count, diagnostics, and last failure. The observer sees an opening and any wait before the next attempt. The decider inspects the error and HTTP response, and cancellation or the attempt limit ends the loop. A new attempt can build a new request with the factory overload. Recovery of an established application session uses a fresh stream and application state.

[Retry operation](../../../riwo/websocket/detail/retry.h) · [Default retry policy](../../../riwo/websocket/retry.cpp)

## Verification

| Scenario | Expected behavior |
| --- | --- |
| HTTP/1.1 Upgrade and HTTP/2 Extended CONNECT | The negotiated carrier, subprotocol, and extensions remain available after adoption. |
| Rejected offer, full accept queue, or cancelled accept | The rejection or cancellation settles the matching operation. A rejected peer leaves the accept loop usable. |
| Fragmented, compressed, or invalid text | Preserve message/frame boundaries according to the selected API. A protocol violation proceeds through the corresponding close state. |
| Slow writer, full queue, or cancelled write | Pending operations respect configured budgets, and an observed write prefix settles even on failure. |
| Ping missed, peer Close, or close timeout | Matching Pong resets keepalive state. Close information distinguishes a handshake from failure or timeout. |
| Retryable opening failure and cancellation | Later opens can recover under the policy. Cancellation ends the attempt or wait path. |

[Handshake integration](../../../test/functional/websocket/client_server.cpp) · [Stream state tests](../../../test/functional/websocket/stream.cpp) · [Acceptance and recovery cases](../../../test/functional/websocket/reliability.cpp)
