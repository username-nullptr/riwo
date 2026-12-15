The HTTP/1 codec serializes heads and incrementally parses heads and chunked bodies.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/v1/codec.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Retain unconsumed bytes after each parser call. The parsed head describes the framing of the following body; use the chunk decoder for chunked input, a byte count for Content-Length, or transport EOF for a close-delimited body.

## Public API <a name="declarations"></a>

### `riwo::http::v1::body_framing` <a name="v1-body-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing -->

Identifies how message-body boundaries are determined after the head.

### `riwo::http::v1::body_framing::none` <a name="v1-body-framing-none"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-none -->

The message carries no body payload.

### `riwo::http::v1::body_framing::content_length` <a name="v1-body-framing-content-length"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-content-length -->

The message body has a declared byte length.

### `riwo::http::v1::body_framing::chunked` <a name="v1-body-framing-chunked"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-chunked -->

The body is transferred in chunks ending with a last chunk and optional trailers.

### `riwo::http::v1::body_framing::until_eof` <a name="v1-body-framing-until-eof"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-until-eof -->

The body ends when the transport reaches EOF.

### `riwo::http::v1::request_target_form` <a name="v1-request-target-form"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form -->

Selects the wire syntax of the request target.

### `riwo::http::v1::request_target_form::origin` <a name="v1-request-target-form-origin"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-origin -->

Origin-form uses a path and optional query for an origin server request.

### `riwo::http::v1::request_target_form::absolute` <a name="v1-request-target-form-absolute"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-absolute -->

Absolute-form includes the full absolute URI, for example on a forward proxy request.

### `riwo::http::v1::request_target_form::authority` <a name="v1-request-target-form-authority"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-authority -->

Authority-form uses host and port, as for CONNECT.

### `riwo::http::v1::request_target_form::asterisk` <a name="v1-request-target-form-asterisk"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-asterisk -->

Asterisk-form serializes an asterisk target, as for a server-wide OPTIONS request.

### `riwo::http::v1::connection_disposition` <a name="v1-connection-disposition"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-connection-disposition -->

Selects whether a response can leave the HTTP/1 connection open.

### `riwo::http::v1::connection_disposition::keep_alive` <a name="v1-connection-disposition-keep-alive"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-connection-disposition-keep-alive -->

Requests a persistent connection when framing and protocol allow it.

### `riwo::http::v1::connection_disposition::close` <a name="v1-connection-disposition-close"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-connection-disposition-close -->

Signals closure after the message.

### `riwo::http::v1::serialized_head` <a name="v1-serialized-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head -->

Wire head bytes and the framing decision made during serialization.

### `riwo::http::v1::serialized_head::wire` <a name="v1-serialized-head-wire"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head-wire -->

Owned serialized start line and fields ending at the body boundary.

### `riwo::http::v1::serialized_head::framing` <a name="v1-serialized-head-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head-framing -->

Framing selected for the following body.

### `riwo::http::v1::serialized_head::close_after_message` <a name="v1-serialized-head-close-after-message"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head-close-after-message -->

Indicates that the connection should close after the serialized message.

### `riwo::http::v1::parsed_request_head` <a name="v1-parsed-request-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head -->

Parsed HTTP/1 request head and body-framing metadata.

### `riwo::http::v1::parsed_request_head::head` <a name="v1-parsed-request-head-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-head -->

The request start-line values and field collection.

### `riwo::http::v1::parsed_request_head::version` <a name="v1-parsed-request-head-version"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-version -->

HTTP/1 version parsed from the request line.

### `riwo::http::v1::parsed_request_head::framing` <a name="v1-parsed-request-head-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-framing -->

Framing selected from the request's fields and method.

### `riwo::http::v1::parsed_request_head::content_length` <a name="v1-parsed-request-head-content-length"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-content-length -->

Declared body length when framing uses Content-Length.

### `riwo::http::v1::parsed_request_head::close_after_message` <a name="v1-parsed-request-head-close-after-message"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-close-after-message -->

Whether the connection should close after the request message.

### `riwo::http::v1::parsed_response_head` <a name="v1-parsed-response-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head -->

Parsed HTTP/1 response head and body-framing metadata.

### `riwo::http::v1::parsed_response_head::head` <a name="v1-parsed-response-head-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-head -->

The response status and received field collection.

### `riwo::http::v1::parsed_response_head::version` <a name="v1-parsed-response-head-version"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-version -->

HTTP/1 version parsed from the status line.

### `riwo::http::v1::parsed_response_head::framing` <a name="v1-parsed-response-head-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-framing -->

Framing selected for the response body, taking the request context into account.

### `riwo::http::v1::parsed_response_head::content_length` <a name="v1-parsed-response-head-content-length"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-content-length -->

Declared body length when framing uses Content-Length.

### `riwo::http::v1::parsed_response_head::close_after_message` <a name="v1-parsed-response-head-close-after-message"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-close-after-message -->

Whether the connection ends after the response message.

### `riwo::http::v1::head_parse_result` <a name="v1-head-parse-result"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result -->

Incremental parser output parameterized by the parsed head type.

### `riwo::http::v1::head_parse_result::consumed` <a name="v1-head-parse-result-consumed"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result-consumed -->

Number of bytes consumed from this call's input.

### `riwo::http::v1::head_parse_result::head` <a name="v1-head-parse-result-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result-head -->

Contains a completed parsed head once one is available.

### `riwo::http::v1::head_parse_result::needs_input` <a name="v1-head-parse-result-needs-input"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result-needs-input -->

Indicates more incoming data is needed to finish parsing the head.

### `riwo::http::v1::serialize_request_head` <a name="v1-serialize-request-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialize-request-head -->

Validates and serializes the request head using the requested HTTP/1 version, body mode and target form.

### `riwo::http::v1::serialize_response_head` <a name="v1-serialize-response-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialize-response-head -->

Validates and serializes the response head using the chosen status, body mode, version and connection disposition.

### `riwo::http::v1::request_parser` <a name="v1-request-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser -->

Incremental parser for a single HTTP/1 request head.

### `riwo::http::v1::request_parser::request_parser` <a name="v1-request-parser-request-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-request-parser -->

Constructs an empty parser with a copy of the supplied parsing limits.

### `riwo::http::v1::request_parser::~request_parser` <a name="v1-request-parser-destroy-request-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-destroy-request-parser -->

Discards the parser and any buffered partial head.

### `riwo::http::v1::request_parser::request_parser` <a name="v1-request-parser-request-parser-2"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-request-parser-2 -->

Transfers the buffered input and request parsing state.

### `riwo::http::v1::request_parser::operator =` <a name="v1-request-parser-assign"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-assign -->

Replaces the request parser state by moving from the source.

### `riwo::http::v1::request_parser::ingest` <a name="v1-request-parser-ingest"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-ingest -->

Consumes available bytes until one request head completes or more input is required. Preserve the input after the returned consumed count.

### `riwo::http::v1::request_parser::reset` <a name="v1-request-parser-reset"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-reset -->

Clears the request parsing state for a new message.

### `riwo::http::v1::request_parser::complete` <a name="v1-request-parser-complete"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-complete -->

Reports whether a full request head has already been parsed.

### `riwo::http::v1::response_parser` <a name="v1-response-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser -->

Incremental parser for a single HTTP/1 response head.

### `riwo::http::v1::response_parser::response_parser` <a name="v1-response-parser-response-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-response-parser -->

Configures parsing limits and whether to frame the response as a response to HEAD.

### `riwo::http::v1::response_parser::~response_parser` <a name="v1-response-parser-destroy-response-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-destroy-response-parser -->

Discards the response parser and buffered partial head bytes.

### `riwo::http::v1::response_parser::response_parser` <a name="v1-response-parser-response-parser-2"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-response-parser-2 -->

Transfers the response parser's state and buffered input.

### `riwo::http::v1::response_parser::operator =` <a name="v1-response-parser-assign"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-assign -->

Replaces the response parser state by moving from the supplied parser.

### `riwo::http::v1::response_parser::ingest` <a name="v1-response-parser-ingest"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-ingest -->

Consumes available bytes through the end of one response head and reports how much input was used.

### `riwo::http::v1::response_parser::reset` <a name="v1-response-parser-reset"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-reset -->

Clears parsing state and sets the HEAD request context for the next response.

### `riwo::http::v1::response_parser::complete` <a name="v1-response-parser-complete"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-complete -->

Reports whether a full response head has already been parsed.

### `riwo::http::v1::chunk_decode_result` <a name="v1-chunk-decode-result"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result -->

Progress and decoded content from a chunk-decoder call.

### `riwo::http::v1::chunk_decode_result::consumed` <a name="v1-chunk-decode-result-consumed"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-consumed -->

Number of wire bytes consumed from the supplied buffer.

### `riwo::http::v1::chunk_decode_result::data` <a name="v1-chunk-decode-result-data"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-data -->

Owned decoded body bytes produced by this call.

### `riwo::http::v1::chunk_decode_result::trailers` <a name="v1-chunk-decode-result-trailers"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-trailers -->

Optional trailer fields when the trailer section completes.

### `riwo::http::v1::chunk_decode_result::message_end` <a name="v1-chunk-decode-result-message-end"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-message-end -->

Whether this call reached the end of the chunked message.

### `riwo::http::v1::chunk_decode_result::needs_input` <a name="v1-chunk-decode-result-needs-input"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-needs-input -->

Whether incomplete framing requires more input.

### `riwo::http::v1::chunk_decoder` <a name="v1-chunk-decoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder -->

Incrementally decodes HTTP/1 chunked transfer coding.

### `riwo::http::v1::chunk_decoder::chunk_decoder` <a name="v1-chunk-decoder-chunk-decoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-chunk-decoder -->

Constructs a decoder with caller-supplied limits for content and trailers.

### `riwo::http::v1::chunk_decoder::~chunk_decoder` <a name="v1-chunk-decoder-destroy-chunk-decoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-destroy-chunk-decoder -->

Releases the chunk decoder and its buffered state.

### `riwo::http::v1::chunk_decoder::chunk_decoder` <a name="v1-chunk-decoder-chunk-decoder-2"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-chunk-decoder-2 -->

Transfers work on the current chunked message.

### `riwo::http::v1::chunk_decoder::operator =` <a name="v1-chunk-decoder-assign"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-assign -->

Replaces the decoder's state with the supplied decoder's moved state.

### `riwo::http::v1::chunk_decoder::ingest` <a name="v1-chunk-decoder-ingest"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-ingest -->

Consumes chunked wire bytes and returns decoded payload, trailers and progress for this call.

### `riwo::http::v1::chunk_decoder::finish_input` <a name="v1-chunk-decoder-finish-input"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-finish-input -->

Reports input EOF. Returns unexpected_eof if the message has not reached its final chunk and trailer terminator.

### `riwo::http::v1::chunk_decoder::reset` <a name="v1-chunk-decoder-reset"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-reset -->

Resets framing state for a new chunked message.

### `riwo::http::v1::chunk_decoder::complete` <a name="v1-chunk-decoder-complete"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-complete -->

Whether the final chunk and trailers have been processed.

### `riwo::http::v1::chunk_encoder` <a name="v1-chunk-encoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-encoder -->

Stateless helper for encoding body data and the final chunk.

### `riwo::http::v1::chunk_encoder::encode` <a name="v1-chunk-encoder-encode"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-encoder-encode -->

Formats one chunk for the supplied payload, including its hexadecimal length and CRLF delimiters. Use a nonempty payload here and call `finish()` to emit the terminating chunk and optional trailers.

### `riwo::http::v1::chunk_encoder::finish` <a name="v1-chunk-encoder-finish"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-encoder-finish -->

Formats the zero-length final chunk and any trailer fields.

## Errors <a name="errors"></a>

The expected result reports invalid start lines, headers, framing, parser misuse and configured limit failures. An unfinished chunked message at EOF returns unexpected_eof.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
