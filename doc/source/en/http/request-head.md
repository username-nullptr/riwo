request_head stores the start-line data and fields for a protocol-engine request.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/request_head.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Set the method and effective target before submitting an open_request_action. The engine uses the version and target form to serialize the request; body size and framing are described separately by body_spec. Header lookups use case-insensitive ASCII field names.

## Public API {#declarations}

### `riwo::http::request_head` {#request-head}

{{signature:riwo.http.protocol.request-head.request-head}}

Value containing request routing metadata and field lines.

### `riwo::http::request_head::method` {#request-head-method}

{{signature:riwo.http.protocol.request-head.request-head-method}}

Request method, GET by default.

### `riwo::http::request_head::url` {#request-head-url}

{{signature:riwo.http.protocol.request-head.request-head-url}}

Parsed or supplied URL, also consulted by the host and scheme accessors when explicit fields are absent.

### `riwo::http::request_head::scheme` {#request-head-scheme}

{{signature:riwo.http.protocol.request-head.request-head-scheme}}

Explicit scheme, taking precedence over the URL scheme when set.

### `riwo::http::request_head::authority` {#request-head-authority}

{{signature:riwo.http.protocol.request-head.request-head-authority}}

Authority that takes precedence in host().

### `riwo::http::request_head::target` {#request-head-target}

{{signature:riwo.http.protocol.request-head.request-head-target}}

Request-target text. The default is a single slash.

### `riwo::http::request_head::headers` {#request-head-headers}

{{signature:riwo.http.protocol.request-head.request-head-headers}}

Owned mutable fields for the request.

### `riwo::http::request_head::connect_protocol` {#request-head-connect-protocol}

{{signature:riwo.http.protocol.request-head.request-head-connect-protocol}}

Optional protocol name for Extended CONNECT.

### `riwo::http::request_head::upgrade_protocol` {#request-head-upgrade-protocol}

{{signature:riwo.http.protocol.request-head.request-head-upgrade-protocol}}

Optional protocol name for a request upgrade.

### `riwo::http::request_head::header` {#request-head-header}

{{signature:riwo.http.protocol.request-head.request-head-header}}

Borrows the first matching field value, or an empty optional if absent.

### `riwo::http::request_head::has_header` {#request-head-has-header}

{{signature:riwo.http.protocol.request-head.request-head-has-header}}

Tests whether there is a field with the given name.

### `riwo::http::request_head::contains_header` {#request-head-contains-header}

{{signature:riwo.http.protocol.request-head.request-head-contains-header}}

Equivalent field-presence check using case-insensitive field names.

### `riwo::http::request_head::set_header` {#request-head-set-header}

{{signature:riwo.http.protocol.request-head.request-head-set-header}}

Replaces all fields of this name by one value, preserving the first matching position.

### `riwo::http::request_head::add_header` {#request-head-add-header}

{{signature:riwo.http.protocol.request-head.request-head-add-header}}

Appends one field line, preserving earlier values with the same name.

### `riwo::http::request_head::erase_header` {#request-head-erase-header}

{{signature:riwo.http.protocol.request-head.request-head-erase-header}}

Removes all matching fields and returns this head for chaining.

### `riwo::http::request_head::unset_header` {#request-head-unset-header}

{{signature:riwo.http.protocol.request-head.request-head-unset-header}}

Equivalent to erase_header() for the supplied name.

### `riwo::http::request_head::add_cookie` {#request-head-add-cookie}

{{signature:riwo.http.protocol.request-head.request-head-add-cookie}}

Adds a name/value pair to the request Cookie fields and returns the request head.

### `riwo::http::request_head::set_cookies` {#request-head-set-cookies}

{{signature:riwo.http.protocol.request-head.request-head-set-cookies}}

Serializes the supplied cookie pairs into the Cookie field. An empty span removes it.

### `riwo::http::request_head::add_cookie` {#request-head-add-cookie-2}

{{signature:riwo.http.protocol.request-head.request-head-add-cookie-2}}

Parses the current Cookie fields, appends the supplied pair, then serializes the updated list.

### `riwo::http::request_head::content_type` {#request-head-content-type}

{{signature:riwo.http.protocol.request-head.request-head-content-type}}

Borrows the first Content-Type field value.

### `riwo::http::request_head::content_length` {#request-head-content-length}

{{signature:riwo.http.protocol.request-head.request-head-content-length}}

Parses the first Content-Length value as an unsigned decimal. Missing or invalid input yields an empty optional.

### `riwo::http::request_head::host` {#request-head-host}

{{signature:riwo.http.protocol.request-head.request-head-host}}

Borrows authority first, then Host, then the URL host.

### `riwo::http::request_head::path` {#request-head-path}

{{signature:riwo.http.protocol.request-head.request-head-path}}

Borrows the explicit request target first, then the URL path, with a slash fallback.

### `riwo::http::request_head::is_http` {#request-head-is-http}

{{signature:riwo.http.protocol.request-head.request-head-is-http}}

Tests for the http scheme, checking an explicit scheme before the URL.

### `riwo::http::request_head::is_https` {#request-head-is-https}

{{signature:riwo.http.protocol.request-head.request-head-is-https}}

Tests for the https scheme using the same precedence as is_http().

### `riwo::http::request_head::is_upgrade` {#request-head-is-upgrade}

{{signature:riwo.http.protocol.request-head.request-head-is-upgrade}}

Reports whether the upgrade protocol field is present.

## Errors {#errors}

Header mutation validates the name and value through fields. An invalid decimal Content-Length produces an empty optional; serialization performs its own request validation.

## See also {#related}

{{page:api.http.protocol}}
