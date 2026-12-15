The protocol_engine concept describes the common byte I/O and event interface for the HTTP/1 and HTTP/2 engines.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/engine.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Feed received bytes with ingest(). Use the consumed byte count to retain the remainder. Dispatch received events, submit actions for output, and call produce() to fill a writable transport buffer. At transport EOF, report it through finish_input() instead of silently dropping the parser state.

## Public API {#declarations}

### `riwo::http::protocol_role` {#protocol-role}

{{signature:riwo.http.protocol.protocol-engine.protocol-role}}

Selects the direction of the connection state machine.

### `riwo::http::protocol_role::client` {#protocol-role-client}

{{signature:riwo.http.protocol.protocol-engine.protocol-role-client}}

Client role receives responses and can open requests.

### `riwo::http::protocol_role::server` {#protocol-role-server}

{{signature:riwo.http.protocol.protocol-engine.protocol-role-server}}

Server role receives requests and can send responses.

### `riwo::http::ingest_result` {#ingest-result}

{{signature:riwo.http.protocol.protocol-engine.ingest-result}}

Summarizes progress after feeding input or reporting EOF.

### `riwo::http::ingest_result::consumed` {#ingest-result-consumed}

{{signature:riwo.http.protocol.protocol-engine.ingest-result-consumed}}

Count of bytes accepted from the supplied input buffer.

### `riwo::http::ingest_result::paused` {#ingest-result-paused}

{{signature:riwo.http.protocol.protocol-engine.ingest-result-paused}}

The event handler paused input processing.

### `riwo::http::ingest_result::wants_write` {#ingest-result-wants-write}

{{signature:riwo.http.protocol.protocol-engine.ingest-result-wants-write}}

The engine has pending output to send.

### `riwo::http::ingest_result::needs_input` {#ingest-result-needs-input}

{{signature:riwo.http.protocol.protocol-engine.ingest-result-needs-input}}

The parser needs additional input to proceed.

### `riwo::http::produce_result` {#produce-result}

{{signature:riwo.http.protocol.protocol-engine.produce-result}}

Summarizes one call to produce().

### `riwo::http::produce_result::produced` {#produce-result-produced}

{{signature:riwo.http.protocol.protocol-engine.produce-result-produced}}

Number of bytes written to the caller's output buffer.

### `riwo::http::produce_result::has_more` {#produce-result-has-more}

{{signature:riwo.http.protocol.protocol-engine.produce-result-has-more}}

Indicates pending output remains after this call.

### `riwo::http::concepts::protocol_engine` {#concepts-protocol-engine}

{{signature:riwo.http.protocol.protocol-engine.concepts-protocol-engine}}

Requires selected_protocol(), ingest(), finish_input(), submit(), produce() and a nonthrowing wants_write() with the declared result types.

## Errors {#errors}

Ingest, submit, produce and finish_input return sys_expected. Check the error before using counts or submitting follow-up actions.

## See also {#related}

{{page:api.http.protocol}}

The [protocol engine walkthrough]({{page:http.example.protocol}}) pumps bytes between a client and a server, checking consumed and produced counts.
