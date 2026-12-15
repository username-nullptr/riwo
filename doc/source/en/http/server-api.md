Register an HTTP route on a `server`. Its handler receives a `server_exchange` for reading the request and sending the response.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/server.h>` and link the installed HTTP component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations {#declarations}

### `riwo::http::basic_server` {#server}

`<riwo/http/server/server.h>`

{{signature:riwo.http.server}}

The `basic_server` class binds an endpoint, dispatches requests to routes and accepts custom transports. `server` uses the default executor for acceptance and service. Call `bind()`, register routes with `on_request()`, then call `start()` and run the I/O context. `on_default()` sets the fallback handler.

### `riwo::http::basic_server::on_request` {#server-on-request}

`<riwo/http/server/server.h>`

{{signature:riwo.http.server.on-request}}

Associates `path` and the specified methods with `func`. A handler takes a `basic_server_exchange<ServiceExec>&` and returns a void-valued awaitable. The method-taking overload also accepts a runtime `method`. Attach route-specific middleware after the handler. The return value is a reference to the server, suitable for chaining.

### `riwo::http::basic_server_exchange` {#server-exchange}

`<riwo/http/server/exchange.h>`

{{signature:riwo.http.server-exchange}}

The `basic_server_exchange` class represents one request and its response. Read the request head through `request()`, captured variables through `path_parameter(name)`, repeated query parameters through `query_parameters().find_all(name)`, and incoming bytes through `request_body()`. `respond_file()` sends a file. `response_started()` reports whether a final response has started or is pending.

### `riwo::http::basic_server_exchange::respond` {#server-exchange-respond}

`<riwo/http/server/exchange.h>`

{{signature:riwo.http.server-exchange.respond}}

Sends `head` followed by the bytes in `body`. Asynchronous sends borrow the bytes until completion. The detached form owns a copy. To stream a response, pass `body_spec::streaming()` instead of a buffer, write chunks through `response_body().write()`, then call `response_body().finish()`. Additional overloads accept a body source or use the default response head.

### `riwo::http::response_head` {#response-head}

`<riwo/http/protocol/response_head.h>`

{{signature:riwo.http.response-head}}

Holds the status, header fields and optional upgrade protocol. A default head starts with `status::ok` and empty headers. Set `head.status` and use `head.headers.add(name, value)` before sending. `content_length()` returns an empty optional when the field is missing or cannot be parsed as an unsigned length.

### `riwo::http::body_spec` {#body-spec}

`<riwo/http/protocol/body_spec.h>`

{{signature:riwo.http.body-spec}}

Describes body framing. `empty()` declares an empty body. `known(size)` records an exact size. `streaming(trailers)` leaves the length unspecified and declares any trailer names. `head(content_length)` records the length described by a HEAD response. Read the mode, optional length and declared names with `type()`, `length()` and `trailers()`.

### `riwo::http::server` {#server-alias}

{{signature:riwo.http.server.alias}}

Use this spelling for the default specialization of {{api:riwo.http.server}}.

### `riwo::http::server_exchange` {#server-exchange-alias}

{{signature:riwo.http.server-exchange.alias}}

Use this spelling for the default specialization of {{api:riwo.http.server-exchange}}.

## Behavior {#behavior}

For `GET /hello/{name}`, match the route, obtain `name` from the path and count the `tag` query values. The example's `respond_text()` helper constructs a response head, sets `Content-Type`, and awaits `exchange.respond(head, body, token)`.

{{snippet:http.server.hello-route}}

## Errors {#errors}

`on_request()` throws `riwo::invalid_argument` for an empty path or for the same route string registered with overlapping methods. `respond()` reports `errc::operation_in_progress` while another final response is pending and `errc::operation_not_permitted` after one has started. Use `on_server_error()` for server errors and `on_service_error()` for exceptions raised while handling a request.

## Related pages {#related}

- {{page:http.example.server}}
- {{page:http.example.server-file}}
- {{page:api.http.body}}
- {{page:api.http.server-routing}}
- {{page:api.http.client}}
