## Overview {#overview}

HTTP server routes match a request method and path, then run a handler with a per-request exchange. This page covers route patterns, middleware, server policy, and file responses.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/server.h>` and link `Riwo::http`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

## Declarations {#declarations}

The following entries describe route matching, middleware, server policy, and file response declarations.

## Route patterns {#patterns}

### `riwo::http::route_pattern` {#route-pattern}

{{signature:riwo.http.route-pattern}}

Compiles a path pattern for reuse. Matching considers only the path, never the query. Literal routes take precedence over patterns. `*` matches zero or more path characters, `?` matches one character, and `{name}` captures one non-empty path segment. The type is copyable and movable. Construction may throw `riwo::invalid_argument` for an invalid pattern.

### `route_pattern::match()` {#route-match}

{{signature:riwo.http.route-pattern.match}}

Returns an empty optional when the path does not match. A successful `route_match` contains named path parameters and a specificity score. If two patterns have equal specificity, lower `wildcard_rank` is preferred. The returned parameter view borrows from the match result and should not outlive it.

### `route_match` {#route-match-type}

{{signature:riwo.http.route-match}}

Contains the captured `path_parameters`, pattern `specificity`, and `wildcard_rank` used to order equally specific patterns.

## Middleware and controllers {#middleware}

### `riwo::http::basic_middleware` {#middleware-type}

{{signature:riwo.http.middleware}}

Subclass this type to run asynchronous work around a request handler. `before()` runs before the remaining chain and handler. Returning `true` means the middleware completed the exchange and stops the remaining chain. `after()` runs after the handler, and `exception()` handles a handler exception. The dispatcher awaits `after()` but ignores its boolean result. A middleware instance is shared through `shared_ptr` and must be safe for the server's service executor usage.

### `basic_middleware::before()` {#middleware-before}

{{signature:riwo.http.middleware.before}}

Return `true` after producing a response to short-circuit the request. Return `false` to continue to the next middleware or handler.

### `basic_middleware::after()` {#middleware-after}

{{signature:riwo.http.middleware.after}}

Runs after successful handler processing. The dispatcher awaits this hook but ignores its boolean result. Use it for cleanup, metrics, or other post-processing that does not replace the response.

### `riwo::http::basic_controller` {#controller}

{{signature:riwo.http.controller}}

Derive from `basic_controller` and implement `service(exchange)` to combine middleware hooks with a required asynchronous service handler. Register the controller on routes that share this behavior.

## Server policy and file responses {#server-policy}

### `riwo::http::server_config` {#server-config}

{{signature:riwo.http.server-config}}

Controls protocol support, request limits, timeouts, sessions, default responses, compression, resource root, and HTTP/1 pipelining. The defaults enable the server's default response and compression when gzip support is available. HTTP/2 fields are present only when `RIWO_HTTP_HTTP2_SUPPORT` is enabled.

### `riwo::http::file_response_options` {#file-response-options}

{{signature:riwo.http.file-response-options}}

Overrides content type, disposition, and cache control for a file response. `max_ranges` bounds the number of requested byte ranges and `max_range_overhead` limits additional bytes sent for multipart ranges.

### `riwo::http::file_response_source` {#file-response-source}

{{signature:riwo.http.file-response-source}}

Builds a response source from a path and request head. The response head accounts for conditional requests and byte ranges. Use `response()` to inspect the generated status and headers, then send the source through the normal response API. `has_body()` is false for responses that do not carry a body. The source is move-only and can be rewound for a retry when its backing file remains readable.

### `basic_server_exchange::respond_file()` {#respond-file}

{{signature:riwo.http.server-exchange.respond-file}}

Streams a file as the response body and applies the supplied file response options. The path and options are owned by the operation. File access, response framing, and transport failures are reported through the completion token. Cancel the exchange to interrupt an active transfer.

## Errors {#errors}

A failed route handler reports its error through the server request operation. File responses can also fail while opening or reading the selected file.

## Related pages {#related}

- {{page:api.http.server}}
- {{page:api.http.body}}
- {{page:http.example.server}}
- {{page:http.example.server-aop}}
- {{page:http.example.server-file}}
