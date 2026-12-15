request_head stores the start-line data and fields for a protocol-engine request.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/request_head.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Set the method and effective target before submitting an open_request_action. The engine uses the version and target form to serialize the request; body size and framing are described separately by body_spec. Header lookups use case-insensitive ASCII field names.

## Public API <a name="declarations"></a>

### `riwo::http::request_head` <a name="request-head"></a>

<!-- signature:riwo.http.protocol.request-head.request-head -->

Value containing request routing metadata and field lines.

### `riwo::http::request_head::method` <a name="request-head-method"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-method -->

Request method, GET by default.

### `riwo::http::request_head::url` <a name="request-head-url"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-url -->

Parsed or supplied URL, also consulted by the host and scheme accessors when explicit fields are absent.

### `riwo::http::request_head::scheme` <a name="request-head-scheme"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-scheme -->

Explicit scheme, taking precedence over the URL scheme when set.

### `riwo::http::request_head::authority` <a name="request-head-authority"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-authority -->

Authority that takes precedence in host().

### `riwo::http::request_head::target` <a name="request-head-target"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-target -->

Request-target text. The default is a single slash.

### `riwo::http::request_head::headers` <a name="request-head-headers"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-headers -->

Owned mutable fields for the request.

### `riwo::http::request_head::connect_protocol` <a name="request-head-connect-protocol"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-connect-protocol -->

Optional protocol name for Extended CONNECT.

### `riwo::http::request_head::upgrade_protocol` <a name="request-head-upgrade-protocol"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-upgrade-protocol -->

Optional protocol name for a request upgrade.

### `riwo::http::request_head::header` <a name="request-head-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-header -->

Borrows the first matching field value, or an empty optional if absent.

### `riwo::http::request_head::has_header` <a name="request-head-has-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-has-header -->

Tests whether there is a field with the given name.

### `riwo::http::request_head::contains_header` <a name="request-head-contains-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-contains-header -->

Equivalent field-presence check using case-insensitive field names.

### `riwo::http::request_head::set_header` <a name="request-head-set-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-set-header -->

Replaces all fields of this name by one value, preserving the first matching position.

### `riwo::http::request_head::add_header` <a name="request-head-add-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-add-header -->

Appends one field line, preserving earlier values with the same name.

### `riwo::http::request_head::erase_header` <a name="request-head-erase-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-erase-header -->

Removes all matching fields and returns this head for chaining.

### `riwo::http::request_head::unset_header` <a name="request-head-unset-header"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-unset-header -->

Equivalent to erase_header() for the supplied name.

### `riwo::http::request_head::add_cookie` <a name="request-head-add-cookie"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-add-cookie -->

Adds a name/value pair to the request Cookie fields and returns the request head.

### `riwo::http::request_head::set_cookies` <a name="request-head-set-cookies"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-set-cookies -->

Serializes the supplied cookie pairs into the Cookie field. An empty span removes it.

### `riwo::http::request_head::add_cookie` <a name="request-head-add-cookie-2"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-add-cookie-2 -->

Parses the current Cookie fields, appends the supplied pair, then serializes the updated list.

### `riwo::http::request_head::content_type` <a name="request-head-content-type"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-content-type -->

Borrows the first Content-Type field value.

### `riwo::http::request_head::content_length` <a name="request-head-content-length"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-content-length -->

Parses the first Content-Length value as an unsigned decimal. Missing or invalid input yields an empty optional.

### `riwo::http::request_head::host` <a name="request-head-host"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-host -->

Borrows authority first, then Host, then the URL host.

### `riwo::http::request_head::path` <a name="request-head-path"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-path -->

Borrows the explicit request target first, then the URL path, with a slash fallback.

### `riwo::http::request_head::is_http` <a name="request-head-is-http"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-is-http -->

Tests for the http scheme, checking an explicit scheme before the URL.

### `riwo::http::request_head::is_https` <a name="request-head-is-https"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-is-https -->

Tests for the https scheme using the same precedence as is_http().

### `riwo::http::request_head::is_upgrade` <a name="request-head-is-upgrade"></a>

<!-- signature:riwo.http.protocol.request-head.request-head-is-upgrade -->

Reports whether the upgrade protocol field is present.

## Errors <a name="errors"></a>

Header mutation validates the name and value through fields. An invalid decimal Content-Length produces an empty optional; serialization performs its own request validation.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
