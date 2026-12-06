# HTTP V2 design and implementation

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/http.md)

## Layers and state ownership

The live HTTP path has one owner for protocol progress. The session drives framing, body transfer, and transport I/O.

~~~mermaid
flowchart TB
    App["Client or server"] --> Session["HTTP session and streams"]
    Session --> Framing["HTTP/1 framing or nghttp2"]
    Session --> Body["Body reader and writer"]
    Session --> Transport["Transport connection"]
~~~

WebSocket takes over a duplex channel after opening. HTTP/1.1 hands over the connection and buffered prefix. HTTP/2 hands over one stream. The [WebSocket opening flow](websocket.md#opening-and-channel-adoption) follows that handoff.

| Layer | Owned state and responsibility |
| --- | --- |
| Protocol values | Methods, status, headers, body specifications, stream capabilities, cookie/auth helpers, conditions and ranges, multipart, and compression values. The offline engines own parser and output state. |
| Transport | Connector/acceptor obtains a connection and protocol metadata. The connection handles socket or custom byte-stream I/O, endpoints, timeouts, cancel, and close. |
| Session | Owns the connection's wire progress and exposes one or more logical streams. Stream state holds heads, body adapters, and any duplex transition. |
| Client | Owns configuration snapshots, session pool, cookie jar, request adaptation, redirects, and retries. A reply carries the head, reader, and lifetime of its stream. |
| Server | Acceptor and accepted connections, route table snapshots, service executor, middleware, and application-session manager. Each server exchange owns one handler's response work. |

`protocol/` is checked at CMake configuration time for includes into transport, body, session, client, or server. Offline engines and live session drivers share wire helpers or the nghttp2 compatibility code. The live session supplies the socket pumps, progress budgets, stream ownership, and shutdown behavior.

[Public entry](../../../riwo/http.h) · [Layer check](../../../riwo/http/CMakeLists.txt) · [Body](../../../riwo/http/body.h) · [Transport](../../../riwo/http/transport/) · [Session interfaces](../../../riwo/http/session.h)

## Transport selection and input preservation

The connector resolves the target and proxy policies, creates TCP, negotiates the proxy path when present, and configures certificate verification, SNI, and ALPN for TLS where enabled. Plain HTTP through a forward HTTP proxy uses absolute-form requests. TLS through an HTTP proxy establishes a CONNECT tunnel. SOCKS5 supplies a separate negotiation path. A connector returns the stream plus the selected protocol and metadata for the session factory.

The server wraps accepted transports and uses negotiated metadata where available. For cleartext HTTP/2 prior knowledge, the bounded preface detector checks each incoming prefix. A mismatch selects HTTP/1 when permitted. The detector passes the retained bytes to the selected session, including bytes needed to resume HTTP/1 parsing. Forced requirements fail negotiation when the peer or build cannot satisfy them. The custom connector/acceptor path supplies the same transport and metadata boundary.

[Client connector](../../../riwo/http/client/detail/connector.cpp) · [Session factory](../../../riwo/http/client/detail/factory.cpp) · [Server selection](../../../riwo/http/server/detail/session.cpp) · [Preface detector](../../../riwo/http/transport/preface.cpp)

## Client request, session pool, and delivery state

1. The client prepares the body and freezes the request head. It validates target and framing fields, forms the authority and target, and adds cookies and proxy fields when configured. A body source or streaming writer represents outgoing bytes separately from the head.
2. The pool indexes buckets by a complete session key. It includes scheme, host, port, protocol policy, proxy identity, and TLS identity. Per-origin configuration limits are applied in the bucket for that key. Multiple identities at the same origin can therefore have separate sessions and waiters.
3. A pool mutex protects bucket membership, connecting counts, slot admission, and waiting requests. The async path enqueues an owned request and a completion handler. The pump reserves a suitable slot or a pending connection before starting I/O outside the lock. A queue timer expires a still-pending waiter. The sync path uses a condition variable to wait for admission.
4. The opened stream drives request and response. `send` or a convenience method can deliver the response head with a live reader. `fetch` collects the body. On stream release the pool considers connection reuse, expiry, and draining. HTTP/1 keeps an active exchange exclusive. An HTTP/2 session can become available for further opens while streams remain active and capacity permits.
5. Shutdown stops admission, retires waiters and sessions, and lets their completion paths settle. Idle cleanup closes expired session slots. The stream or exchange owns the resources used by pending body operations.

The default retry path checks the attempt cap, request method, delivery evidence, and source replayability. A request classified as possibly processed is excluded. For an eligible retry, a source that needs replay must rewind. Redirects use a separate hop counter. The client resolves Location, decides whether to preserve method and body, strips selected credentials for an origin change, and drains the old response before following. A body-preserving redirect can only proceed with a replayable stream source.

[Request freezing and retry](../../../riwo/http/client/detail/client.cpp) · [Session identity](../../../riwo/http/client/detail/connector.h) · [Session pool](../../../riwo/http/client/detail/session_pool.cpp) · [Client exchange](../../../riwo/http/client/exchange.h)

## HTTP/1 framing and reuse

The HTTP/1 driver advances a head, inbound and outbound framing, then the next exchange. The wire layer handles known length, chunked input, and EOF delimiting with separate treatment for bodyless statuses and HEAD. Incremental parsing preserves bytes already read past the current boundary. Finishing the body allows reuse only if connection semantics and framing leave the next message boundary known. A bounded discard can reach that boundary. If it fails or a live reader is dropped, cancellation and connection cleanup take over. An accepted Upgrade transfers the connection and any saved prefix to the duplex channel.

[HTTP/1 wire helpers](../../../riwo/http/protocol/v1/detail/wire.cpp) · [HTTP/1 live session](../../../riwo/http/session/v1/session.cpp)

## HTTP/2 stream and connection progress

~~~mermaid
sequenceDiagram
    participant P as HTTP/2 peer
    participant S as Session and nghttp2
    participant A as Body reader
    P->>S: DATA for a stream
    S-->>A: Deliver bytes admitted within limits
    A->>S: Read or discard queued bytes
    S-->>P: Advertise returned credit when ready
~~~

HTTP/2 client and server drivers own nghttp2 sessions and serialize their async pumps on a strand. The transport read pump feeds bytes to nghttp2 and callbacks collect headers, dispatch DATA and trailers, and observe settings and closure. Server exchanges are exposed after the request head has been validated. The writer pumps nghttp2 output and resumes deferred DATA when buffers or protocol credit allow it. Stream and connection accounting remain separate.

| Event | State transition |
| --- | --- |
| Peer SETTINGS | Update peer capacity and negotiated capabilities. Extended CONNECT requests can wait for the peer's setting. |
| DATA received | Admit bytes within stream, connection, and message bounds. Deliver to a pending reader or enqueue. A limit failure can reset the stream. |
| DATA read or discarded | Remove buffered bytes from accounting and return consumption credit to nghttp2. Further wire output can then advertise usable capacity. |
| Stream reset | Complete that stream with its mapped error and preserve the wire error where surfaced. A refused stream can supply definite non-processing evidence. |
| GOAWAY | Mark the session draining and stop admitting new work. On the client, stream IDs beyond the peer's last accepted ID carry definite non-processing evidence, which can make an otherwise eligible request retryable. |
| Successful Extended CONNECT | Expose the selected stream as a duplex channel and keep unrelated streams under the HTTP/2 session. |

For maintainers, validate limits at the correct level. A stream may be waiting on peer flow control and the connection may still be processing other work. Releasing a stalled or failed stream should free its local resources and drive the appropriate flow-control or reset path.

[HTTP/2 client session](../../../riwo/http/session/v2/session.cpp) · [Server session](../../../riwo/http/session/v2/server_session.cpp) · [Configuration](../../../riwo/http/protocol/v2/config.h)

## Body, files, and server dispatch

A body reader exposes one operation at a time, tracks consumed bytes and end-of-message, and reveals trailers after the body ends. A writer tracks accepted bytes, finalization, and any pending operation. It validates byte counts and trailer rules and finishes the outgoing framing. File body sources and sinks adapt native or worker-backed file work, with a distinction between owned and borrowed file handles. Compression is inserted as an encoder or decoder in the body path. The decoder accounts for expanded bytes in addition to the transport's own framing limit.

The server obtains an exchange from the session. A route registration builds a new route table snapshot. Dispatch reads one snapshot, matches target patterns by specificity, and picks a method handler, with an eligible GET fallback for HEAD. Applicable middleware wraps the handler. Default policies handle missing routes, unsupported methods, and handlers that leave a response unstarted. If a response has started, error paths use the exchange's remaining body and cancellation behavior. Application sessions manage cookie-associated state independent of transport reuse. File responses evaluate metadata and conditional/range headers before streaming the chosen data.

[Reader](../../../riwo/http/body/detail/reader.cpp) · [Writer](../../../riwo/http/body/detail/writer.cpp) · [File backends](../../../riwo/http/body/detail/) · [Server dispatch](../../../riwo/http/server/detail/server.h) · [Router](../../../riwo/http/server/router.cpp) · [Application sessions](../../../riwo/http/server/app_session_manager.cpp) · [Files](../../../riwo/http/server/file.cpp)

## Socket-free engine contract

The caller supplies I/O on this path. It consumes events and decides when to feed more input or take pending output.

~~~mermaid
flowchart TB
    Driver["Caller with input bytes"] --> Ingest["ingest and report consumed bytes"]
    Ingest --> Events["Handle protocol events"]
    Events --> Action["Submit actions when needed"]
    Action --> Output["produce pending output"]
~~~

Submit actions with owned data, feed bytes to `ingest`, handle protocol events, and call `produce` for output. Honor the consumed input count and retain the unconsumed suffix across pauses. Borrowed body views are valid during delivery. Copy retained bytes before resuming or reusing input storage. Use `finish_input` to signal EOF, and continue producing when the engine still reports output. Protocol extensions expose version-specific operations when the capability is present.

[Engine contract](../../../riwo/http/protocol/engine.h) · [Event types](../../../riwo/http/protocol/event.h) · [Offline example](../../../examples/http/protocol.cpp)

## Verification

| Scenario | Expected behavior |
| --- | --- |
| Preface split across reads or cleartext HTTP/1 prefix | Protocol selection preserves every byte needed by the chosen engine. |
| HTTP/1 body fully drained or abandoned | Framed completion permits eligible reuse. An incomplete or invalid body is cleaned up without contaminating the next exchange. |
| HTTP/2 stalled stream, reset, or GOAWAY | Healthy streams still progress, errors reach the right stream, and retry is tied to delivery evidence and replayability. |
| Slow response head or oversized reply | Timeout or limit failure reaches the caller and later pool use can recover. |
| Router, middleware, sessions, and files | Requests reach the expected handler, bodies complete, and conditional/range results retain their semantics over supported protocols. |

[Protocol API cases](../../../test/functional/http/protocol_api.cpp) · [Pool cases](../../../test/functional/http/session_pool.cpp) · [HTTP/1 cases](../../../test/functional/http/http1.cpp) · [HTTP/2 cases](../../../test/functional/http/http2_client.cpp) · [Reliability cases](../../../test/functional/http/reliability.cpp) · [Application cases](../../../test/functional/http/application.cpp)
