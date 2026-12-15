A body_spec tells the protocol engine how to frame a message body.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/body_spec.h>`, `<riwo/http/protocol/capabilities.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Use known() when the body size is predetermined, streaming() when the framing is determined while sending, and head() to describe the representation length in a bodyless HEAD response. Trailers are declared separately from actual trailer fields.

## Public API <a name="declarations"></a>

### `riwo::http::body_spec::trailer_spec` <a name="body-spec-trailer-spec"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-trailer-spec -->

Names of fields that may be sent after the message body.

### `riwo::http::body_spec::trailer_spec::names` <a name="body-spec-trailer-spec-names"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-trailer-spec-names -->

Ordered list of trailer names to announce when framing the message.

### `riwo::http::operator==` <a name="operator-equals"></a>

<!-- signature:riwo.http.protocol.body-spec.operator-equals -->

Compares the stored trailer-name list.

### `riwo::http::body_spec::mode` <a name="body-spec-mode"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode -->

Identifies which length and trailer rules apply to a body description.

### `riwo::http::body_spec::mode::empty` <a name="body-spec-mode-empty"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-empty -->

Represents a message with no body bytes.

### `riwo::http::body_spec::mode::known_length` <a name="body-spec-mode-known-length"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-known-length -->

Represents a body with a predetermined length.

### `riwo::http::body_spec::mode::streaming` <a name="body-spec-mode-streaming"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-streaming -->

Represents a body supplied incrementally without a declared total length.

### `riwo::http::body_spec::mode::head` <a name="body-spec-mode-head"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-head -->

Represents a HEAD response with a representation length and no body bytes.

### `riwo::http::body_spec::body_spec` <a name="body-spec-body-spec"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-body-spec -->

Copies the mode, stored length and trailer names.

### `riwo::http::body_spec::operator =` <a name="body-spec-assign"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-assign -->

Replaces the stored description with a copy.

### `riwo::http::body_spec::body_spec` <a name="body-spec-body-spec-2"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-body-spec-2 -->

Moves the stored body description and trailer names.

### `riwo::http::body_spec::operator =` <a name="body-spec-assign-2"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-assign-2 -->

Replaces the stored description by moving the supplied value.

### `riwo::http::body_spec::empty` <a name="body-spec-empty"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-empty -->

Constructs a description without a body payload.

### `riwo::http::body_spec::known` <a name="body-spec-known"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-known -->

Sets the total body byte count and any declared trailer names.

### `riwo::http::body_spec::streaming` <a name="body-spec-streaming"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-streaming -->

Describes a streaming payload with optional trailer names.

### `riwo::http::body_spec::head` <a name="body-spec-head"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-head -->

Gives the corresponding representation length for an empty HEAD response.

### `riwo::http::body_spec::type` <a name="body-spec-type"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-type -->

Returns the configured body mode.

### `riwo::http::body_spec::length` <a name="body-spec-length"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-length -->

Returns the configured length for known-length or HEAD modes. Streaming and empty modes leave it unset.

### `riwo::http::body_spec::trailers` <a name="body-spec-trailers"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-trailers -->

Borrows the object's trailer-name specification.

### `riwo::http::stream_capabilities` <a name="stream-capabilities"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities -->

Flags advertising what the current stream mode supports. All flags default to false before capabilities are supplied.

### `riwo::http::stream_capabilities::trailers` <a name="stream-capabilities-trailers"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-trailers -->

Indicates trailer-field support.

### `riwo::http::stream_capabilities::full_duplex` <a name="stream-capabilities-full-duplex"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-full-duplex -->

Indicates support for reading and writing concurrently at the stream level.

### `riwo::http::stream_capabilities::tunnel` <a name="stream-capabilities-tunnel"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-tunnel -->

Indicates support for a tunnel on the stream.

### `riwo::http::stream_capabilities::extended_connect` <a name="stream-capabilities-extended-connect"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-extended-connect -->

Indicates that extended CONNECT is available for the stream.

## Errors <a name="errors"></a>

The factories that accept trailers validate the field names and throw `riwo::invalid_argument` for invalid names, case-insensitive duplicates, or forbidden names such as `Content-Length`, `Transfer-Encoding`, `Host`, and `Trailer`. Protocol actions can fail if they conflict with the body mode, the number of bytes differs from the declared length, or the selected protocol lacks a required capability.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
