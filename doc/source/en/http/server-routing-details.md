## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/server/router.h>`
- `<riwo/http/server/middleware.h>`
- `<riwo/http/server/file.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

`route_pattern::match()` matches a request path and produces parameters and ranking metadata. Middleware can run around request handling and use `exception()` to report whether it handled an exception. File responses use request metadata to choose a normal, conditional, or byte-range result. `file_response_source::response()` returns the response head separately from the body bytes.

## Declarations <a name="declarations"></a>

### `file_response_options` <a name="members-file-response-options"></a>

#### `riwo::http::file_response_options::content_type` <a name="runtime-server-file-file-response-options-content-type"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-options-content-type -->

Optional Content-Type override for the file response.

#### `riwo::http::file_response_options::content_disposition` <a name="runtime-server-file-file-response-options-content-disposition"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-options-content-disposition -->

Optional Content-Disposition header for the file response.

#### `riwo::http::file_response_options::cache_control` <a name="runtime-server-file-file-response-options-cache-control"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-options-cache-control -->

Optional Cache-Control header for the file response.

#### `riwo::http::file_response_options::max_ranges` <a name="runtime-server-file-file-response-options-max-ranges"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-options-max-ranges -->

Upper limit on the number of byte ranges accepted for a range response.

#### `riwo::http::file_response_options::max_range_overhead` <a name="runtime-server-file-file-response-options-max-range-overhead"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-options-max-range-overhead -->

Limits the extra bytes allowed when evaluating range responses.

### `file_response_source` <a name="members-file-response-source"></a>

#### `riwo::http::file_response_source::file_response_source` <a name="runtime-server-file-file-response-source"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source -->

Constructs a file response from the path and request headers, applying conditional and Range semantics under the supplied options.

#### `riwo::http::file_response_source::~file_response_source` <a name="runtime-server-file-file-response-source-destroy-file-response-source"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-destroy-file-response-source -->

Releases owned file resources. Use finish() before destruction to observe deferred file errors.

#### `riwo::http::file_response_source::file_response_source` <a name="runtime-server-file-file-response-source-2"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-2 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_response_source::operator =` <a name="runtime-server-file-file-response-source-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_response_source::read_some` <a name="runtime-server-file-file-response-source-read-some"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-read-some -->

Reads the next bytes of the selected representation, including multipart framing when applicable.

#### `riwo::http::file_response_source::read_some` <a name="runtime-server-file-file-response-source-read-some-2"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-read-some-2 -->

Reads the next bytes of the selected representation, including multipart framing when applicable. Completion is delivered to the supplied handler.

#### `riwo::http::file_response_source::finish` <a name="runtime-server-file-file-response-source-finish"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-finish -->

Finalizes the response source and reports a file error if one remains.

#### `riwo::http::file_response_source::finish` <a name="runtime-server-file-file-response-source-finish-2"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-finish-2 -->

Finalizes the response source and reports a file error if one remains. Completion is delivered to the supplied handler.

#### `riwo::http::file_response_source::rewind` <a name="runtime-server-file-file-response-source-rewind"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-rewind -->

Attempts to reset the selected representation for replay. Completion is delivered to the supplied handler.

#### `riwo::http::file_response_source::cancel` <a name="runtime-server-file-file-response-source-cancel"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-cancel -->

Cancels reads from this file source.

#### `riwo::http::file_response_source::response` <a name="runtime-server-file-file-response-source-response"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-response -->

Returns a borrowed response head containing the status and headers selected for the request.

#### `riwo::http::file_response_source::has_body` <a name="runtime-server-file-file-response-source-has-body"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-has-body -->

Indicates whether the planned response includes a body to be transferred.

#### `riwo::http::file_response_source::size` <a name="runtime-server-file-file-response-source-size"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-size -->

Returns the planned body size when known.

#### `riwo::http::file_response_source::replayable` <a name="runtime-server-file-file-response-source-replayable"></a>

<!-- signature:riwo.http.runtime.server-file.file-response-source-replayable -->

Reports whether the selected file response can be read again from the beginning.

### `basic_middleware` <a name="members-basic-middleware"></a>

#### `riwo::http::basic_middleware::executor_type` <a name="runtime-server-middleware-basic-middleware-executor-type"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_middleware::executor_t` <a name="runtime-server-middleware-basic-middleware-executor-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_middleware::exchange_t` <a name="runtime-server-middleware-basic-middleware-exchange-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware-exchange-t -->

Names the server exchange passed to the request callback.

#### `riwo::http::basic_middleware::ptr_t` <a name="runtime-server-middleware-basic-middleware-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware-ptr-t -->

Shared ownership alias for `std::shared_ptr<basic_middleware>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_middleware::basic_middleware` <a name="runtime-server-middleware-basic-middleware"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware -->

Initializes the basic_middleware object in its default state.

#### `riwo::http::basic_middleware::~basic_middleware` <a name="runtime-server-middleware-basic-middleware-destroy-basic-middleware"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware-destroy-basic-middleware -->

Releases resources held by the basic_middleware object according to its ownership contract.

#### `riwo::http::basic_middleware::exception` <a name="runtime-server-middleware-basic-middleware-exception"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-middleware-exception -->

Called on a service exception. Return true to signal that the middleware handled it; the default implementation returns false.

### `basic_controller` <a name="members-basic-controller"></a>

#### `riwo::http::basic_controller::exchange_t` <a name="runtime-server-middleware-basic-controller-exchange-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-controller-exchange-t -->

Names the server exchange passed to the request callback.

#### `riwo::http::basic_controller::ptr_t` <a name="runtime-server-middleware-basic-controller-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-controller-ptr-t -->

Shared ownership alias for `std::shared_ptr<basic_controller>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_controller::service` <a name="runtime-server-middleware-basic-controller-service"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-controller-service -->

Implement this coroutine to handle a request for a registered controller route.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::basic_aop` <a name="runtime-server-middleware-basic-aop"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-aop -->

Alias for `basic_middleware<Exec>` in this interface.

#### `riwo::http::basic_ctrlr_aop` <a name="runtime-server-middleware-basic-ctrlr-aop"></a>

<!-- signature:riwo.http.runtime.server-middleware.basic-ctrlr-aop -->

Alias for `basic_controller<Exec>` in this interface.

#### `riwo::http::middleware` <a name="runtime-server-middleware-middleware"></a>

<!-- signature:riwo.http.runtime.server-middleware.middleware -->

Default-executor specialization of `basic_middleware`.

#### `riwo::http::middleware_ptr_t` <a name="runtime-server-middleware-middleware-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.middleware-ptr-t -->

Shared ownership alias for `middleware::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::controller` <a name="runtime-server-middleware-controller"></a>

<!-- signature:riwo.http.runtime.server-middleware.controller -->

Default-executor specialization of `basic_controller`.

#### `riwo::http::controller_ptr_t` <a name="runtime-server-middleware-controller-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.controller-ptr-t -->

Shared ownership alias for `controller::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::aop` <a name="runtime-server-middleware-aop"></a>

<!-- signature:riwo.http.runtime.server-middleware.aop -->

Alias for `middleware` in this interface.

#### `riwo::http::aop_ptr_t` <a name="runtime-server-middleware-aop-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.aop-ptr-t -->

Shared ownership alias for `middleware_ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::ctrlr_aop` <a name="runtime-server-middleware-ctrlr-aop"></a>

<!-- signature:riwo.http.runtime.server-middleware.ctrlr-aop -->

Alias for `controller` in this interface.

#### `riwo::http::ctrlr_aop_ptr_t` <a name="runtime-server-middleware-ctrlr-aop-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-middleware.ctrlr-aop-ptr-t -->

Shared ownership alias for `controller_ptr_t`. Retaining it keeps the referenced object alive.

### Concept constraints <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::middleware_list` <a name="runtime-server-middleware-concepts-middleware-list"></a>

<!-- signature:riwo.http.runtime.server-middleware.concepts-middleware-list -->

Requires each supplied middleware argument to form a shared pointer for the chosen executor specialization.

### `route_match` <a name="members-route-match"></a>

#### `riwo::http::route_match::path_parameters` <a name="runtime-server-router-route-match-path-parameters"></a>

<!-- signature:riwo.http.runtime.server-router.route-match-path-parameters -->

Contains named parameters extracted by the pattern match.

#### `riwo::http::route_match::specificity` <a name="runtime-server-router-route-match-specificity"></a>

<!-- signature:riwo.http.runtime.server-router.route-match-specificity -->

Specificity score used when selecting among matching routes.

#### `riwo::http::route_match::wildcard_rank` <a name="runtime-server-router-route-match-wildcard-rank"></a>

<!-- signature:riwo.http.runtime.server-router.route-match-wildcard-rank -->

Ranking information derived from wildcard matching.

### `route_pattern` <a name="members-route-pattern"></a>

#### `riwo::http::route_pattern::route_pattern` <a name="runtime-server-router-route-pattern"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern -->

Stores and parses the supplied route pattern. Invalid named argument syntax can fail construction.

#### `riwo::http::route_pattern::~route_pattern` <a name="runtime-server-router-route-pattern-destroy-route-pattern"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-destroy-route-pattern -->

Releases resources held by the route_pattern object according to its ownership contract.

#### `riwo::http::route_pattern::route_pattern` <a name="runtime-server-router-route-pattern-2"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-2 -->

Copies the supplied object and its state.

#### `riwo::http::route_pattern::operator =` <a name="runtime-server-router-route-pattern-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-operator-assign -->

Copies the other object's state into this object.

#### `riwo::http::route_pattern::route_pattern` <a name="runtime-server-router-route-pattern-3"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-3 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::route_pattern::operator =` <a name="runtime-server-router-route-pattern-operator-assign-2"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-operator-assign-2 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::route_pattern::text` <a name="runtime-server-router-route-pattern-text"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-text -->

Returns a borrowed view of the stored route pattern.

#### `riwo::http::route_pattern::exact` <a name="runtime-server-router-route-pattern-exact"></a>

<!-- signature:riwo.http.runtime.server-router.route-pattern-exact -->

True for a pattern with no wildcard or named path argument.

## Errors and lifetimes <a name="errors"></a>

Malformed route patterns can fail during construction. File responses can represent a status that has no body. If a response includes a body, check errors from `read_some()` and `finish()` and retain output buffers through asynchronous completion.

## Related pages <a name="related"></a>

- [HTTP routing, middleware and file responses](server-routing-api.md)
- [HTTP request handlers and responses](server-api.md)
- [HTTP server file example](server-file-example.md)
- [HTTP middleware and controller example](server-aop-example.md)
