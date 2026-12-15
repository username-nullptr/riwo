A body_spec tells the protocol engine how to frame a message body.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/body_spec.h>`, `<riwo/http/protocol/capabilities.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Use known() when the body size is predetermined, streaming() when the framing is determined while sending, and head() to describe the representation length in a bodyless HEAD response. Trailers are declared separately from actual trailer fields.

## Public API {#declarations}

### `riwo::http::body_spec::trailer_spec` {#body-spec-trailer-spec}

{{signature:riwo.http.protocol.body-spec.body-spec-trailer-spec}}

Names of fields that may be sent after the message body.

### `riwo::http::body_spec::trailer_spec::names` {#body-spec-trailer-spec-names}

{{signature:riwo.http.protocol.body-spec.body-spec-trailer-spec-names}}

Ordered list of trailer names to announce when framing the message.

### `riwo::http::operator==` {#operator-equals}

{{signature:riwo.http.protocol.body-spec.operator-equals}}

Compares the stored trailer-name list.

### `riwo::http::body_spec::mode` {#body-spec-mode}

{{signature:riwo.http.protocol.body-spec.body-spec-mode}}

Identifies which length and trailer rules apply to a body description.

### `riwo::http::body_spec::mode::empty` {#body-spec-mode-empty}

{{signature:riwo.http.protocol.body-spec.body-spec-mode-empty}}

Represents a message with no body bytes.

### `riwo::http::body_spec::mode::known_length` {#body-spec-mode-known-length}

{{signature:riwo.http.protocol.body-spec.body-spec-mode-known-length}}

Represents a body with a predetermined length.

### `riwo::http::body_spec::mode::streaming` {#body-spec-mode-streaming}

{{signature:riwo.http.protocol.body-spec.body-spec-mode-streaming}}

Represents a body supplied incrementally without a declared total length.

### `riwo::http::body_spec::mode::head` {#body-spec-mode-head}

{{signature:riwo.http.protocol.body-spec.body-spec-mode-head}}

Represents a HEAD response with a representation length and no body bytes.

### `riwo::http::body_spec::body_spec` {#body-spec-body-spec}

{{signature:riwo.http.protocol.body-spec.body-spec-body-spec}}

Copies the mode, stored length and trailer names.

### `riwo::http::body_spec::operator =` {#body-spec-assign}

{{signature:riwo.http.protocol.body-spec.body-spec-assign}}

Replaces the stored description with a copy.

### `riwo::http::body_spec::body_spec` {#body-spec-body-spec-2}

{{signature:riwo.http.protocol.body-spec.body-spec-body-spec-2}}

Moves the stored body description and trailer names.

### `riwo::http::body_spec::operator =` {#body-spec-assign-2}

{{signature:riwo.http.protocol.body-spec.body-spec-assign-2}}

Replaces the stored description by moving the supplied value.

### `riwo::http::body_spec::empty` {#body-spec-empty}

{{signature:riwo.http.protocol.body-spec.body-spec-empty}}

Constructs a description without a body payload.

### `riwo::http::body_spec::known` {#body-spec-known}

{{signature:riwo.http.protocol.body-spec.body-spec-known}}

Sets the total body byte count and any declared trailer names.

### `riwo::http::body_spec::streaming` {#body-spec-streaming}

{{signature:riwo.http.protocol.body-spec.body-spec-streaming}}

Describes a streaming payload with optional trailer names.

### `riwo::http::body_spec::head` {#body-spec-head}

{{signature:riwo.http.protocol.body-spec.body-spec-head}}

Gives the corresponding representation length for an empty HEAD response.

### `riwo::http::body_spec::type` {#body-spec-type}

{{signature:riwo.http.protocol.body-spec.body-spec-type}}

Returns the configured body mode.

### `riwo::http::body_spec::length` {#body-spec-length}

{{signature:riwo.http.protocol.body-spec.body-spec-length}}

Returns the configured length for known-length or HEAD modes. Streaming and empty modes leave it unset.

### `riwo::http::body_spec::trailers` {#body-spec-trailers}

{{signature:riwo.http.protocol.body-spec.body-spec-trailers}}

Borrows the object's trailer-name specification.

### `riwo::http::stream_capabilities` {#stream-capabilities}

{{signature:riwo.http.protocol.body-spec.stream-capabilities}}

Flags advertising what the current stream mode supports. All flags default to false before capabilities are supplied.

### `riwo::http::stream_capabilities::trailers` {#stream-capabilities-trailers}

{{signature:riwo.http.protocol.body-spec.stream-capabilities-trailers}}

Indicates trailer-field support.

### `riwo::http::stream_capabilities::full_duplex` {#stream-capabilities-full-duplex}

{{signature:riwo.http.protocol.body-spec.stream-capabilities-full-duplex}}

Indicates support for reading and writing concurrently at the stream level.

### `riwo::http::stream_capabilities::tunnel` {#stream-capabilities-tunnel}

{{signature:riwo.http.protocol.body-spec.stream-capabilities-tunnel}}

Indicates support for a tunnel on the stream.

### `riwo::http::stream_capabilities::extended_connect` {#stream-capabilities-extended-connect}

{{signature:riwo.http.protocol.body-spec.stream-capabilities-extended-connect}}

Indicates that extended CONNECT is available for the stream.

## Errors {#errors}

The factories that accept trailers validate the field names and throw `riwo::invalid_argument` for invalid names, case-insensitive duplicates, or forbidden names such as `Content-Length`, `Transfer-Encoding`, `Host`, and `Trailer`. Protocol actions can fail if they conflict with the body mode, the number of bytes differs from the declared length, or the selected protocol lacks a required capability.

## See also {#related}

{{page:api.http.protocol}}
