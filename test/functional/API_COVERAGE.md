# Functional API Coverage

[Test guide](../README.md)

Functional tests own the public API contract. This map identifies where the
tests exercise each module's public behavior.

## Core

- `core/basic.cpp`: percent encoding, wildcard matching, byte order, string tools,
  optional/expected values, buffer helpers, spin/shared locks, and type utilities.
- `core/facilities.cpp`: value/string containers, URL parse/resolve, lock-free
  queue variants, MIME detection, and executable-relative path resolution.
- `core/runtime.cpp`: global/local execution, dispatch/post/delay, timers,
  cancellation, event pumps, futures, awaitables, public `post_completion`,
  associated immediate executors, and exception recovery.
- `core/jthread.cpp`: the fallback joining-thread and stop-token/source/callback
  API, including ownership, moves, automatic stop/join, callback lifetime, and
  concurrent callback destruction.
- `core/public_api.cpp`: flags, parameter containers, value conversion overloads,
  formatting, endpoint wrappers, executable paths, and
  compile-time public type properties.

## Crypto

- `crypto/basic.cpp`: SHA-1 and SHA-256 vectors, incremental hashing and padding
  boundaries, HMAC-SHA256 verification, Base64, secure random error handling,
  and UUID parsing, generation, and version behavior.

## System

- `system/basic.cpp`: environment access and mutation, current-user lookup,
  application paths, temporary resources, and directory watching.
- `system/process.cpp`: process lifecycle and state, standard I/O pipes, child
  environment and working directory, cancellation, exit status, and executor
  delivery semantics, and cross-process file locking.
- `system/library.cpp`: dynamic library loading, path resolution, loader diagnostics,
  module ownership through bound functions and plugin objects, missing files and symbols,
  symbol invocation, ownership transfer, and unloading.

## Coroutine

- `coro/basic.cpp`: mutex/unique-lock, semaphore, condition variable,
  shared-mutex, timed operations, executor selection, sleep, and future/thread
  waiting APIs, including contention, timeouts, and lock reacquisition after a
  condition-variable notification.

## HTTP

- `http/public_api.cpp`: public types, completion signatures, configuration,
  client/server construction, and compile-time ownership contracts.
- `http/protocol_api.cpp`: HTTP/1 and HTTP/2 incremental engines, event/action
  flow control, codecs, and exact header consumption with a trailing body.
- `http/transport_extension.cpp`: custom byte streams, connectors and acceptors,
  transport failures, initial input replay, and proxy selection.
- `http/preface.cpp`: incremental detection of the cleartext HTTP/2 preface.
- `http/body.cpp`: body sources/readers/writers, exchange state machines,
  request metadata, informational responses, and reply convenience operations.
- `http/http1.cpp`: HTTP/1.0 and HTTP/1.1 loopback, buffered/file/streaming
  bodies, trailers, slow reads, cancellation, and bodyless status responses.
- `http/session_pool.cpp`: protocol selection, session keys/factories, pool
  capacity/fairness/expiry, non-blocking asynchronous connector start,
  cleartext preface detection, and keep-alive reuse.
- `http/http2_client.cpp`: HTTP/2 prior knowledge, multiplexed streams,
  request/response bodies and trailers, RST_STREAM/GOAWAY mapping, automatic
  retry, redirects, and replayable-source rewind behavior.
- `http/http2_server.cpp`: HTTP/2 prior-knowledge routing, multiplexed
  exchanges, stream extensions, resource validation, HEAD/bodyless responses,
  trailers, and graceful shutdown.
- `http/application.cpp`: public-API application workflow covering routing,
  query targets, authentication rejection and body draining, state mutation,
  case-insensitive headers, streaming events/trailers, and 404 responses.
- `http/compatibility.cpp`: cookies, ranges, forms, static files, and application
  behavior over HTTP/1 and optional HTTP/2.
- `http/reliability.cpp`: end-to-end response-buffer limits, header timeout
  mapping, and successful pool recovery after an HTTP/1 or HTTP/2 exchange
  fails.
- `http/regressions.cpp`: raw HTTP/1 wire regressions for target forms,
  OPTIONS/Allow, method rejection, 100-continue, HEAD, and invalid fields.
- `interop/http_interop.py`: independent HTTP client/server compatibility
  when a local backend is available.

## WebSocket

- `websocket/public_api.cpp`: umbrella/value types, executor propagation,
  HTTP duplex-channel ownership, retry policy, invalid open completion, and
  unopened stream errors.
- `websocket/protocol.cpp`: errors, randomness, opcode/close helpers,
  masking, frame generation/parsing, fragmentation, HTTP/1 Upgrade, and HTTP/2
  Extended CONNECT handshakes.
- `websocket/client_server.cpp`: HTTP/1.1 Upgrade and HTTP/2 Extended CONNECT
  round trips, subprotocol and compression negotiation, overlapped read/write,
  clean close, and validator rejection response preservation.

- `websocket/reliability.cpp`: accept queue ordering and capacity, cancellation,
  handshake timeouts, shutdown, and retry recovery.
- `websocket/stream.cpp`: sync/async reads and writes, frame/message boundaries,
  control callbacks, queue limits, cancellation, automatic ping/pong, compression,
  close deadlines, and lifecycle transitions.
- `interop/websocket_interop.py`: independent implementation compatibility when a
  local backend is available.

## Msgbus

- `msgbus/main.cpp` checks the public header boundary and registers the functional cases.
- `msgbus/local.cpp` covers configuration, address validation, domain isolation,
  exact and domain-wide routing, payload ownership, queue limits and delivery
  guarantees, executor types, endpoint lifetime, and callback cancellation.
- `msgbus/operations.cpp` covers synchronous, callback, future and deferred
  completion, deferred callback argument ownership, associated executors, and
  domain shutdown with in-flight delivery.
- `msgbus/extension.cpp` covers shared backend startup, registration and
  cancellation, backend capabilities, inbound validation, and diagnostics.
- `msgbus/udp.cpp` covers configuration and metadata limits, multicast isolation,
  send backpressure, receive rate limiting, fragmentation, legacy RBU/1
  compatibility, and reassembly budget recovery.
- `msgbus/simple.cpp` covers the default and named domain registry and deferred
  operations through the simple API.
- `msgbus/topic_state.cpp` covers edits and conflict handling, coroutine callbacks,
  cancellation, independent storage progress, in-memory commits with all storage
  workers occupied, close draining, V1 recovery, compact receipt replay and
  corruption, generation changes, and UDP replication.

## Toolkit

- `toolkit/modules.cpp`: dependency startup, cycle rejection, reverse-order
  shutdown, standalone cleanup, startup rollback, and cleanup failure handling.
- `toolkit/basic.cpp`: signal-slot modes, observer ownership, mutation, blocking,
  argument ownership, synchronous/asynchronous/awaitable delivery.
- `toolkit/runtime.cpp`: logger configuration, file flushing, structured fields,
  JSON Lines escaping and record boundaries, severity filtering, and output format
  changes with pending records.
- `toolkit/facilities.cpp`: legacy and embedded command-line parsing, subcommands,
  configuration precedence, source diagnostics, schema validation, and INI
  memory, file, and token APIs.

When a public API changes, update its successful, invalid-input, ownership,
cancellation, timeout, and state-transition coverage here. Use Stress, Fuzz, or
Performance only when the behavior matches those suite definitions in the
[test guide](../README.md).
