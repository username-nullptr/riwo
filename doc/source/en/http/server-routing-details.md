## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/server/router.h>`
- `<riwo/http/server/middleware.h>`
- `<riwo/http/server/file.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

`route_pattern::match()` matches a request path and produces parameters and ranking metadata. Middleware can run around request handling and use `exception()` to report whether it handled an exception. File responses use request metadata to choose a normal, conditional, or byte-range result. `file_response_source::response()` returns the response head separately from the body bytes.

## Declarations {#declarations}

### `file_response_options` {#members-file-response-options}

#### `riwo::http::file_response_options::content_type` {#runtime-server-file-file-response-options-content-type}

{{signature:riwo.http.runtime.server-file.file-response-options-content-type}}

Optional Content-Type override for the file response.

#### `riwo::http::file_response_options::content_disposition` {#runtime-server-file-file-response-options-content-disposition}

{{signature:riwo.http.runtime.server-file.file-response-options-content-disposition}}

Optional Content-Disposition header for the file response.

#### `riwo::http::file_response_options::cache_control` {#runtime-server-file-file-response-options-cache-control}

{{signature:riwo.http.runtime.server-file.file-response-options-cache-control}}

Optional Cache-Control header for the file response.

#### `riwo::http::file_response_options::max_ranges` {#runtime-server-file-file-response-options-max-ranges}

{{signature:riwo.http.runtime.server-file.file-response-options-max-ranges}}

Upper limit on the number of byte ranges accepted for a range response.

#### `riwo::http::file_response_options::max_range_overhead` {#runtime-server-file-file-response-options-max-range-overhead}

{{signature:riwo.http.runtime.server-file.file-response-options-max-range-overhead}}

Limits the extra bytes allowed when evaluating range responses.

### `file_response_source` {#members-file-response-source}

#### `riwo::http::file_response_source::file_response_source` {#runtime-server-file-file-response-source}

{{signature:riwo.http.runtime.server-file.file-response-source}}

Constructs a file response from the path and request headers, applying conditional and Range semantics under the supplied options.

#### `riwo::http::file_response_source::~file_response_source` {#runtime-server-file-file-response-source-destroy-file-response-source}

{{signature:riwo.http.runtime.server-file.file-response-source-destroy-file-response-source}}

Releases owned file resources. Use finish() before destruction to observe deferred file errors.

#### `riwo::http::file_response_source::file_response_source` {#runtime-server-file-file-response-source-2}

{{signature:riwo.http.runtime.server-file.file-response-source-2}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_response_source::operator =` {#runtime-server-file-file-response-source-operator-assign}

{{signature:riwo.http.runtime.server-file.file-response-source-operator-assign}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_response_source::read_some` {#runtime-server-file-file-response-source-read-some}

{{signature:riwo.http.runtime.server-file.file-response-source-read-some}}

Reads the next bytes of the selected representation, including multipart framing when applicable.

#### `riwo::http::file_response_source::read_some` {#runtime-server-file-file-response-source-read-some-2}

{{signature:riwo.http.runtime.server-file.file-response-source-read-some-2}}

Reads the next bytes of the selected representation, including multipart framing when applicable. Completion is delivered to the supplied handler.

#### `riwo::http::file_response_source::finish` {#runtime-server-file-file-response-source-finish}

{{signature:riwo.http.runtime.server-file.file-response-source-finish}}

Finalizes the response source and reports a file error if one remains.

#### `riwo::http::file_response_source::finish` {#runtime-server-file-file-response-source-finish-2}

{{signature:riwo.http.runtime.server-file.file-response-source-finish-2}}

Finalizes the response source and reports a file error if one remains. Completion is delivered to the supplied handler.

#### `riwo::http::file_response_source::rewind` {#runtime-server-file-file-response-source-rewind}

{{signature:riwo.http.runtime.server-file.file-response-source-rewind}}

Attempts to reset the selected representation for replay. Completion is delivered to the supplied handler.

#### `riwo::http::file_response_source::cancel` {#runtime-server-file-file-response-source-cancel}

{{signature:riwo.http.runtime.server-file.file-response-source-cancel}}

Cancels reads from this file source.

#### `riwo::http::file_response_source::response` {#runtime-server-file-file-response-source-response}

{{signature:riwo.http.runtime.server-file.file-response-source-response}}

Returns a borrowed response head containing the status and headers selected for the request.

#### `riwo::http::file_response_source::has_body` {#runtime-server-file-file-response-source-has-body}

{{signature:riwo.http.runtime.server-file.file-response-source-has-body}}

Indicates whether the planned response includes a body to be transferred.

#### `riwo::http::file_response_source::size` {#runtime-server-file-file-response-source-size}

{{signature:riwo.http.runtime.server-file.file-response-source-size}}

Returns the planned body size when known.

#### `riwo::http::file_response_source::replayable` {#runtime-server-file-file-response-source-replayable}

{{signature:riwo.http.runtime.server-file.file-response-source-replayable}}

Reports whether the selected file response can be read again from the beginning.

### `basic_middleware` {#members-basic-middleware}

#### `riwo::http::basic_middleware::executor_type` {#runtime-server-middleware-basic-middleware-executor-type}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_middleware::executor_t` {#runtime-server-middleware-basic-middleware-executor-t}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_middleware::exchange_t` {#runtime-server-middleware-basic-middleware-exchange-t}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-exchange-t}}

Names the server exchange passed to the request callback.

#### `riwo::http::basic_middleware::ptr_t` {#runtime-server-middleware-basic-middleware-ptr-t}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-ptr-t}}

Shared ownership alias for `std::shared_ptr<basic_middleware>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_middleware::basic_middleware` {#runtime-server-middleware-basic-middleware}

{{signature:riwo.http.runtime.server-middleware.basic-middleware}}

Initializes the basic_middleware object in its default state.

#### `riwo::http::basic_middleware::~basic_middleware` {#runtime-server-middleware-basic-middleware-destroy-basic-middleware}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-destroy-basic-middleware}}

Releases resources held by the basic_middleware object according to its ownership contract.

#### `riwo::http::basic_middleware::exception` {#runtime-server-middleware-basic-middleware-exception}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-exception}}

Called on a service exception. Return true to signal that the middleware handled it; the default implementation returns false.

### `basic_controller` {#members-basic-controller}

#### `riwo::http::basic_controller::exchange_t` {#runtime-server-middleware-basic-controller-exchange-t}

{{signature:riwo.http.runtime.server-middleware.basic-controller-exchange-t}}

Names the server exchange passed to the request callback.

#### `riwo::http::basic_controller::ptr_t` {#runtime-server-middleware-basic-controller-ptr-t}

{{signature:riwo.http.runtime.server-middleware.basic-controller-ptr-t}}

Shared ownership alias for `std::shared_ptr<basic_controller>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_controller::service` {#runtime-server-middleware-basic-controller-service}

{{signature:riwo.http.runtime.server-middleware.basic-controller-service}}

Implement this coroutine to handle a request for a registered controller route.

### Types and free functions {#members-types-and-free-functions}

#### `riwo::http::basic_aop` {#runtime-server-middleware-basic-aop}

{{signature:riwo.http.runtime.server-middleware.basic-aop}}

Alias for `basic_middleware<Exec>` in this interface.

#### `riwo::http::basic_ctrlr_aop` {#runtime-server-middleware-basic-ctrlr-aop}

{{signature:riwo.http.runtime.server-middleware.basic-ctrlr-aop}}

Alias for `basic_controller<Exec>` in this interface.

#### `riwo::http::middleware` {#runtime-server-middleware-middleware}

{{signature:riwo.http.runtime.server-middleware.middleware}}

Default-executor specialization of `basic_middleware`.

#### `riwo::http::middleware_ptr_t` {#runtime-server-middleware-middleware-ptr-t}

{{signature:riwo.http.runtime.server-middleware.middleware-ptr-t}}

Shared ownership alias for `middleware::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::controller` {#runtime-server-middleware-controller}

{{signature:riwo.http.runtime.server-middleware.controller}}

Default-executor specialization of `basic_controller`.

#### `riwo::http::controller_ptr_t` {#runtime-server-middleware-controller-ptr-t}

{{signature:riwo.http.runtime.server-middleware.controller-ptr-t}}

Shared ownership alias for `controller::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::aop` {#runtime-server-middleware-aop}

{{signature:riwo.http.runtime.server-middleware.aop}}

Alias for `middleware` in this interface.

#### `riwo::http::aop_ptr_t` {#runtime-server-middleware-aop-ptr-t}

{{signature:riwo.http.runtime.server-middleware.aop-ptr-t}}

Shared ownership alias for `middleware_ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::ctrlr_aop` {#runtime-server-middleware-ctrlr-aop}

{{signature:riwo.http.runtime.server-middleware.ctrlr-aop}}

Alias for `controller` in this interface.

#### `riwo::http::ctrlr_aop_ptr_t` {#runtime-server-middleware-ctrlr-aop-ptr-t}

{{signature:riwo.http.runtime.server-middleware.ctrlr-aop-ptr-t}}

Shared ownership alias for `controller_ptr_t`. Retaining it keeps the referenced object alive.

### Concept constraints {#members-concept-constraints}

#### `riwo::http::concepts::middleware_list` {#runtime-server-middleware-concepts-middleware-list}

{{signature:riwo.http.runtime.server-middleware.concepts-middleware-list}}

Requires each supplied middleware argument to form a shared pointer for the chosen executor specialization.

### `route_match` {#members-route-match}

#### `riwo::http::route_match::path_parameters` {#runtime-server-router-route-match-path-parameters}

{{signature:riwo.http.runtime.server-router.route-match-path-parameters}}

Contains named parameters extracted by the pattern match.

#### `riwo::http::route_match::specificity` {#runtime-server-router-route-match-specificity}

{{signature:riwo.http.runtime.server-router.route-match-specificity}}

Specificity score used when selecting among matching routes.

#### `riwo::http::route_match::wildcard_rank` {#runtime-server-router-route-match-wildcard-rank}

{{signature:riwo.http.runtime.server-router.route-match-wildcard-rank}}

Ranking information derived from wildcard matching.

### `route_pattern` {#members-route-pattern}

#### `riwo::http::route_pattern::route_pattern` {#runtime-server-router-route-pattern}

{{signature:riwo.http.runtime.server-router.route-pattern}}

Stores and parses the supplied route pattern. Invalid named argument syntax can fail construction.

#### `riwo::http::route_pattern::~route_pattern` {#runtime-server-router-route-pattern-destroy-route-pattern}

{{signature:riwo.http.runtime.server-router.route-pattern-destroy-route-pattern}}

Releases resources held by the route_pattern object according to its ownership contract.

#### `riwo::http::route_pattern::route_pattern` {#runtime-server-router-route-pattern-2}

{{signature:riwo.http.runtime.server-router.route-pattern-2}}

Copies the supplied object and its state.

#### `riwo::http::route_pattern::operator =` {#runtime-server-router-route-pattern-operator-assign}

{{signature:riwo.http.runtime.server-router.route-pattern-operator-assign}}

Copies the other object's state into this object.

#### `riwo::http::route_pattern::route_pattern` {#runtime-server-router-route-pattern-3}

{{signature:riwo.http.runtime.server-router.route-pattern-3}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::route_pattern::operator =` {#runtime-server-router-route-pattern-operator-assign-2}

{{signature:riwo.http.runtime.server-router.route-pattern-operator-assign-2}}

Transfers the source object's held state and resources to the destination.

#### `riwo::http::route_pattern::text` {#runtime-server-router-route-pattern-text}

{{signature:riwo.http.runtime.server-router.route-pattern-text}}

Returns a borrowed view of the stored route pattern.

#### `riwo::http::route_pattern::exact` {#runtime-server-router-route-pattern-exact}

{{signature:riwo.http.runtime.server-router.route-pattern-exact}}

True for a pattern with no wildcard or named path argument.

## Errors and lifetimes {#errors}

Malformed route patterns can fail during construction. File responses can represent a status that has no body. If a response includes a body, check errors from `read_some()` and `finish()` and retain output buffers through asynchronous completion.

## Related pages {#related}

- {{page:api.http.server-routing}}
- {{page:api.http.server}}
- {{page:http.example.server-file}}
- {{page:http.example.server-aop}}
