These helpers parse validators and evaluate conditional HTTP requests.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/conditional.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Pass the request method, conditional fields and current representation metadata to evaluate_preconditions(). Route proceed through normal handling, not_modified to a 304 response, and precondition_failed to 412.

## Public API <a name="declarations"></a>

### `riwo::http::entity_tag` <a name="entity-tag"></a>

<!-- signature:riwo.http.protocol.http-preconditions.entity-tag -->

Parsed entity-tag components for comparison or inspection.

### `riwo::http::entity_tag::weak` <a name="entity-tag-weak"></a>

<!-- signature:riwo.http.protocol.http-preconditions.entity-tag-weak -->

Indicates the presence of the weak W/ prefix.

### `riwo::http::entity_tag::opaque` <a name="entity-tag-opaque"></a>

<!-- signature:riwo.http.protocol.http-preconditions.entity-tag-opaque -->

Owns the quoted entity tag's contents without the delimiting quotes.

### `riwo::http::precondition_result` <a name="precondition-result"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result -->

Decision returned after evaluating supported request validators.

### `riwo::http::precondition_result::proceed` <a name="precondition-result-proceed"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result-proceed -->

The request may proceed through its normal handler.

### `riwo::http::precondition_result::not_modified` <a name="precondition-result-not-modified"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result-not-modified -->

For a conditional GET or HEAD, the representation is not modified.

### `riwo::http::precondition_result::precondition_failed` <a name="precondition-result-precondition-failed"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result-precondition-failed -->

A precondition does not match the selected representation or existence state.

### `riwo::http::parse_entity_tag` <a name="parse-entity-tag"></a>

<!-- signature:riwo.http.protocol.http-preconditions.parse-entity-tag -->

Parses a quoted tag with an optional weak prefix and returns an empty optional for malformed input.

### `riwo::http::strong_entity_tag_equal` <a name="strong-entity-tag-equal"></a>

<!-- signature:riwo.http.protocol.http-preconditions.strong-entity-tag-equal -->

Requires two valid, non-weak tags with matching opaque values.

### `riwo::http::weak_entity_tag_equal` <a name="weak-entity-tag-equal"></a>

<!-- signature:riwo.http.protocol.http-preconditions.weak-entity-tag-equal -->

Compares the opaque values of two valid tags without requiring the same weakness flag.

### `riwo::http::parse_http_date` <a name="parse-http-date"></a>

<!-- signature:riwo.http.protocol.http-preconditions.parse-http-date -->

Parses supported HTTP date formats into a time point and returns an empty optional on failure.

### `riwo::http::format_http_date` <a name="format-http-date"></a>

<!-- signature:riwo.http.protocol.http-preconditions.format-http-date -->

Formats a time point as an HTTP-date in GMT.

### `riwo::http::evaluate_preconditions` <a name="evaluate-preconditions"></a>

<!-- signature:riwo.http.protocol.http-preconditions.evaluate-preconditions -->

Applies If-Match, If-Unmodified-Since, If-None-Match and If-Modified-Since using the request method and representation metadata. Pass false when no representation exists.

## Errors <a name="errors"></a>

Unrecognized validator text yields an empty optional or a false comparison. The precondition result represents an HTTP decision rather than a transport error.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
