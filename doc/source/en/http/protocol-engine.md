The protocol_engine concept describes the common byte I/O and event interface for the HTTP/1 and HTTP/2 engines.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/engine.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Feed received bytes with ingest(). Use the consumed byte count to retain the remainder. Dispatch received events, submit actions for output, and call produce() to fill a writable transport buffer. At transport EOF, report it through finish_input() instead of silently dropping the parser state.

## Public API <a name="declarations"></a>

### `riwo::http::protocol_role` <a name="protocol-role"></a>

<!-- signature:riwo.http.protocol.protocol-engine.protocol-role -->

Selects the direction of the connection state machine.

### `riwo::http::protocol_role::client` <a name="protocol-role-client"></a>

<!-- signature:riwo.http.protocol.protocol-engine.protocol-role-client -->

Client role receives responses and can open requests.

### `riwo::http::protocol_role::server` <a name="protocol-role-server"></a>

<!-- signature:riwo.http.protocol.protocol-engine.protocol-role-server -->

Server role receives requests and can send responses.

### `riwo::http::ingest_result` <a name="ingest-result"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result -->

Summarizes progress after feeding input or reporting EOF.

### `riwo::http::ingest_result::consumed` <a name="ingest-result-consumed"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-consumed -->

Count of bytes accepted from the supplied input buffer.

### `riwo::http::ingest_result::paused` <a name="ingest-result-paused"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-paused -->

The event handler paused input processing.

### `riwo::http::ingest_result::wants_write` <a name="ingest-result-wants-write"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-wants-write -->

The engine has pending output to send.

### `riwo::http::ingest_result::needs_input` <a name="ingest-result-needs-input"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-needs-input -->

The parser needs additional input to proceed.

### `riwo::http::produce_result` <a name="produce-result"></a>

<!-- signature:riwo.http.protocol.protocol-engine.produce-result -->

Summarizes one call to produce().

### `riwo::http::produce_result::produced` <a name="produce-result-produced"></a>

<!-- signature:riwo.http.protocol.protocol-engine.produce-result-produced -->

Number of bytes written to the caller's output buffer.

### `riwo::http::produce_result::has_more` <a name="produce-result-has-more"></a>

<!-- signature:riwo.http.protocol.protocol-engine.produce-result-has-more -->

Indicates pending output remains after this call.

### `riwo::http::concepts::protocol_engine` <a name="concepts-protocol-engine"></a>

<!-- signature:riwo.http.protocol.protocol-engine.concepts-protocol-engine -->

Requires selected_protocol(), ingest(), finish_input(), submit(), produce() and a nonthrowing wants_write() with the declared result types.

## Errors <a name="errors"></a>

Ingest, submit, produce and finish_input return sys_expected. Check the error before using counts or submitting follow-up actions.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)

The [protocol engine walkthrough](protocol-example.md) pumps bytes between a client and a server, checking consumed and produced counts.
