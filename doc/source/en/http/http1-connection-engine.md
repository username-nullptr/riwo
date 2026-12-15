The HTTP/1 connection engine coordinates message codecs with application actions and events.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/v1/engine.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Configure the local role and wire version. On input, feed only the received bytes, retain any remainder and dispatch the resulting events. After submitting output, call `produce()` while output is pending. Notify the engine when transport input reaches EOF.

## Public API <a name="declarations"></a>

### `riwo::http::v1::connection_config` <a name="v1-connection-config"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config -->

Settings for one HTTP/1 state machine and its byte budgets.

### `riwo::http::v1::connection_config::role` <a name="v1-connection-config-role"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-role -->

Selects client or server processing; the default is client.

### `riwo::http::v1::connection_config::version` <a name="v1-connection-config-version"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-version -->

HTTP/1.0 or HTTP/1.1 wire version; defaults to HTTP/1.1.

### `riwo::http::v1::connection_config::limits` <a name="v1-connection-config-limits"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-limits -->

Limits for messages parsed by this connection.

### `riwo::http::v1::connection_config::max_pending_output` <a name="v1-connection-config-max-pending-output"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-max-pending-output -->

Cap on bytes queued for output; defaults to 8 MiB.

### `riwo::http::v1::connection_config::target_form` <a name="v1-connection-config-target-form"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-config-target-form -->

Request-target form used when the client serializes a request.

### `riwo::http::v1::connection_engine` <a name="v1-connection-engine"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine -->

Owns the HTTP/1 state machine for one transport connection.

### `riwo::http::v1::connection_engine::connection_engine` <a name="v1-connection-engine-connection-engine"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-connection-engine -->

Constructs an engine after validating its configuration and initializes the requested role and version.

### `riwo::http::v1::connection_engine::~connection_engine` <a name="v1-connection-engine-destroy-connection-engine"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-destroy-connection-engine -->

Releases the protocol state and queued output.

### `riwo::http::v1::connection_engine::connection_engine` <a name="v1-connection-engine-connection-engine-2"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-connection-engine-2 -->

Transfers the connection's protocol state.

### `riwo::http::v1::connection_engine::operator =` <a name="v1-connection-engine-assign"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-assign -->

Replaces the current protocol state by moving from the supplied engine.

### `riwo::http::v1::connection_engine::ingest` <a name="v1-connection-engine-ingest"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-ingest -->

Feeds bytes into the engine and dispatches events. The result identifies input consumed and whether the event callback paused handling.

### `riwo::http::v1::connection_engine::finish_input` <a name="v1-connection-engine-finish-input"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-finish-input -->

Reports EOF, completing close-delimited input or reporting truncation when framing still requires bytes.

### `riwo::http::v1::connection_engine::submit` <a name="v1-connection-engine-submit"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-submit -->

Queues or applies an application action in the current connection and stream state.

### `riwo::http::v1::connection_engine::produce` <a name="v1-connection-engine-produce"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-produce -->

Writes pending wire bytes into the provided buffer and reports the count produced.

### `riwo::http::v1::connection_engine::selected_protocol` <a name="v1-connection-engine-selected-protocol"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-selected-protocol -->

Identifies the HTTP/1 wire version used by this engine.

### `riwo::http::v1::connection_engine::wants_write` <a name="v1-connection-engine-wants-write"></a>

<!-- signature:riwo.http.protocol.http1-connection-engine.v1-connection-engine-wants-write -->

Returns whether this engine has wire output waiting to be drained.

## Errors <a name="errors"></a>

Engine calls return sys_expected for malformed input, invalid protocol actions, queued output beyond the configured limit and premature EOF.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)

The [protocol engine walkthrough](protocol-example.md) pumps bytes between a client and a server, checking consumed and produced counts.
