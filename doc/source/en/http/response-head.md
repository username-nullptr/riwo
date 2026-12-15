response_head stores the status and fields for a protocol-engine response.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/response_head.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Set the status and response metadata before submitting send_response_action. Use add_header() when multiple field lines must be kept. A status classification only describes the received response; handle transport or codec errors separately.

## Public API {#declarations}

### `riwo::http::response_head::status` {#response-head-status}

{{signature:riwo.http.protocol.response-head.response-head-status}}

Response status, initialized to 200 OK.

### `riwo::http::response_head::headers` {#response-head-headers}

{{signature:riwo.http.protocol.response-head.response-head-headers}}

Owned mutable fields for the response.

### `riwo::http::response_head::upgrade_protocol` {#response-head-upgrade-protocol}

{{signature:riwo.http.protocol.response-head.response-head-upgrade-protocol}}

Optional destination protocol for an upgrade response.

### `riwo::http::response_head::header` {#response-head-header}

{{signature:riwo.http.protocol.response-head.response-head-header}}

Borrows the first matching field value, or an empty optional if absent.

### `riwo::http::response_head::has_header` {#response-head-has-header}

{{signature:riwo.http.protocol.response-head.response-head-has-header}}

Tests whether there is a field with the given name.

### `riwo::http::response_head::contains_header` {#response-head-contains-header}

{{signature:riwo.http.protocol.response-head.response-head-contains-header}}

Equivalent field-presence check using case-insensitive field names.

### `riwo::http::response_head::set_header` {#response-head-set-header}

{{signature:riwo.http.protocol.response-head.response-head-set-header}}

Replaces all fields of this name by one value, preserving the first matching position.

### `riwo::http::response_head::add_header` {#response-head-add-header}

{{signature:riwo.http.protocol.response-head.response-head-add-header}}

Appends one field line, preserving earlier values with the same name.

### `riwo::http::response_head::erase_header` {#response-head-erase-header}

{{signature:riwo.http.protocol.response-head.response-head-erase-header}}

Removes all matching fields and returns this head for chaining.

### `riwo::http::response_head::unset_header` {#response-head-unset-header}

{{signature:riwo.http.protocol.response-head.response-head-unset-header}}

Equivalent to erase_header() for the supplied name.

### `riwo::http::response_head::set_cookie` {#response-head-set-cookie}

{{signature:riwo.http.protocol.response-head.response-head-set-cookie}}

Adds a response cookie from a name and value, leaving additional Set-Cookie lines available.

### `riwo::http::response_head::set_cookie` {#response-head-set-cookie-2}

{{signature:riwo.http.protocol.response-head.response-head-set-cookie-2}}

Serializes a response_cookie with its attributes into the response fields.

### `riwo::http::response_head::content_type` {#response-head-content-type}

{{signature:riwo.http.protocol.response-head.response-head-content-type}}

Borrows the first Content-Type field value.

### `riwo::http::response_head::content_length` {#response-head-content-length}

{{signature:riwo.http.protocol.response-head.response-head-content-length}}

Parses the first Content-Length value as unsigned decimal and returns an empty optional on missing or invalid input.

### `riwo::http::response_head::location` {#response-head-location}

{{signature:riwo.http.protocol.response-head.response-head-location}}

Borrows the first Location field value if present.

### `riwo::http::response_head::is_informational` {#response-head-is-informational}

{{signature:riwo.http.protocol.response-head.response-head-is-informational}}

Tests whether the numeric status is below 200.

### `riwo::http::response_head::is_success` {#response-head-is-success}

{{signature:riwo.http.protocol.response-head.response-head-is-success}}

Tests whether the numeric status is in the 200–299 range.

### `riwo::http::response_head::is_redirection` {#response-head-is-redirection}

{{signature:riwo.http.protocol.response-head.response-head-is-redirection}}

Tests whether the numeric status is in the 300–399 range.

### `riwo::http::response_head::is_client_error` {#response-head-is-client-error}

{{signature:riwo.http.protocol.response-head.response-head-is-client-error}}

Tests whether the numeric status is in the 400–499 range.

### `riwo::http::response_head::is_server_error` {#response-head-is-server-error}

{{signature:riwo.http.protocol.response-head.response-head-is-server-error}}

Tests whether the numeric status is at least 500.

### `riwo::http::response_head::allows_body` {#response-head-allows-body}

{{signature:riwo.http.protocol.response-head.response-head-allows-body}}

Delegates the body permission check to the status. The request method also matters for exchanges such as HEAD.

### `riwo::http::response_head::is_error` {#response-head-is-error}

{{signature:riwo.http.protocol.response-head.response-head-is-error}}

Tests whether the numeric status is at least 400.

## Errors {#errors}

Header mutations validate through fields. A missing or malformed Content-Length returns an empty optional.

## See also {#related}

See {{api:riwo.http.response-head}}, {{api:riwo.http.status}} and {{page:api.http.protocol-events}}.
