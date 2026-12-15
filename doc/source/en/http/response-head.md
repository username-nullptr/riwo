response_head stores the status and fields for a protocol-engine response.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/response_head.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Set the status and response metadata before submitting send_response_action. Use add_header() when multiple field lines must be kept. A status classification only describes the received response; handle transport or codec errors separately.

## Public API <a name="declarations"></a>

### `riwo::http::response_head::status` <a name="response-head-status"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-status -->

Response status, initialized to 200 OK.

### `riwo::http::response_head::headers` <a name="response-head-headers"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-headers -->

Owned mutable fields for the response.

### `riwo::http::response_head::upgrade_protocol` <a name="response-head-upgrade-protocol"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-upgrade-protocol -->

Optional destination protocol for an upgrade response.

### `riwo::http::response_head::header` <a name="response-head-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-header -->

Borrows the first matching field value, or an empty optional if absent.

### `riwo::http::response_head::has_header` <a name="response-head-has-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-has-header -->

Tests whether there is a field with the given name.

### `riwo::http::response_head::contains_header` <a name="response-head-contains-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-contains-header -->

Equivalent field-presence check using case-insensitive field names.

### `riwo::http::response_head::set_header` <a name="response-head-set-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-set-header -->

Replaces all fields of this name by one value, preserving the first matching position.

### `riwo::http::response_head::add_header` <a name="response-head-add-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-add-header -->

Appends one field line, preserving earlier values with the same name.

### `riwo::http::response_head::erase_header` <a name="response-head-erase-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-erase-header -->

Removes all matching fields and returns this head for chaining.

### `riwo::http::response_head::unset_header` <a name="response-head-unset-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-unset-header -->

Equivalent to erase_header() for the supplied name.

### `riwo::http::response_head::set_cookie` <a name="response-head-set-cookie"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-set-cookie -->

Adds a response cookie from a name and value, leaving additional Set-Cookie lines available.

### `riwo::http::response_head::set_cookie` <a name="response-head-set-cookie-2"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-set-cookie-2 -->

Serializes a response_cookie with its attributes into the response fields.

### `riwo::http::response_head::content_type` <a name="response-head-content-type"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-content-type -->

Borrows the first Content-Type field value.

### `riwo::http::response_head::content_length` <a name="response-head-content-length"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-content-length -->

Parses the first Content-Length value as unsigned decimal and returns an empty optional on missing or invalid input.

### `riwo::http::response_head::location` <a name="response-head-location"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-location -->

Borrows the first Location field value if present.

### `riwo::http::response_head::is_informational` <a name="response-head-is-informational"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-informational -->

Tests whether the numeric status is below 200.

### `riwo::http::response_head::is_success` <a name="response-head-is-success"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-success -->

Tests whether the numeric status is in the 200–299 range.

### `riwo::http::response_head::is_redirection` <a name="response-head-is-redirection"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-redirection -->

Tests whether the numeric status is in the 300–399 range.

### `riwo::http::response_head::is_client_error` <a name="response-head-is-client-error"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-client-error -->

Tests whether the numeric status is in the 400–499 range.

### `riwo::http::response_head::is_server_error` <a name="response-head-is-server-error"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-server-error -->

Tests whether the numeric status is at least 500.

### `riwo::http::response_head::allows_body` <a name="response-head-allows-body"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-allows-body -->

Delegates the body permission check to the status. The request method also matters for exchanges such as HEAD.

### `riwo::http::response_head::is_error` <a name="response-head-is-error"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-error -->

Tests whether the numeric status is at least 400.

## Errors <a name="errors"></a>

Header mutations validate through fields. A missing or malformed Content-Length returns an empty optional.

## See also <a name="related"></a>

See [`riwo::http::response_head`](server-api.md#response-head), [`riwo::http::status`](status.md#status) and [Protocol events and actions](protocol-events.md).
