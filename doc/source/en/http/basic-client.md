`riwo::http::basic_client<Exec>` sends HTTP requests on an executor. Use the `riwo::http::client` alias for the default executor type, `asio::any_io_executor`.

## Header and CMake <a name="header-and-cmake"></a>

Include [`<riwo/http/client/client.h>`](../../../../riwo/http/client/client.h) or the umbrella header `<riwo/http/client.h>`. Link the HTTP component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

### Choose how to receive the body <a name="choose-an-operation"></a>

- Use [get()](#client-get) for a GET with default request settings or [post()](#client-post) to POST a borrowed buffer. Use [send()](#client-send) when you need request headers, a different method, or other options. These calls give you the reply when the response head is available. Read through `reply.body()` for a large body, or use `reply.read_all()` to collect the remaining bytes.
- Use [fetch()](#client-fetch) when you need the complete response in memory. Read the collected bytes with `reply.buffered_body()`.
- Use [open()](#client-open) when your application produces the request body in chunks. It provides an exchange with a request writer and a response reader.

Set request-specific data on [`riwo::http::request`](request.md#request) before passing it to the client. Use `client_config`, declared in `<riwo/http/client/config.h>`, to set defaults for protocols, proxies, TLS, timeouts, connection pooling, redirects, retries, cookies and response limits. Configure the client before sharing it with request handlers. Serialize configuration changes with operation initiation when sharing an instance.

### Redirect and retry defaults <a name="redirect-and-retry"></a>

`send()` and `fetch()` follow redirects for status codes 301, 302, 303, 307 and 308, up to `client_config::redirects.max_redirects`, which defaults to five. The client does not follow a redirect from HTTPS to HTTP unless `allow_https_to_http` is enabled. A 303 response changes a non-HEAD request to GET. A 301 or 302 response changes POST to GET. A 307 or 308 response keeps the method and body. The body must be replayable to follow a redirect that needs to resend it. Cross-origin redirects remove credentials from the forwarded request.

The retry limit defaults to two total attempts. Retries are enabled by default for idempotent methods and disabled for other methods. A retry requires that the previous attempt was not known to have been processed. A request body source must also be replayable before it can be sent again. The request's redirect and retry options override the corresponding client defaults when set.

### Completion and errors <a name="errors"></a>

- With the default token, the operation blocks and returns its result. An operation error is reported as `riwo::system_error`.
- Pass a `riwo::error_code` lvalue for synchronous error reporting. Check it before accessing the returned reply or exchange.
- Pass `riwo::use_awaitable` within a Riwo coroutine, or pass a completion handler accepting `(riwo::error_code, result)`. Keep the executor running to service asynchronous work. For `open()`, the result type is `exchange_t`. For the other request methods it is `reply_t`.

Always check the HTTP status separately. For example, a successfully received `404` response can have a readable body. If the request succeeds but a later body read fails, handle the body-read error at that call site.

### Request and reply lifetime <a name="lifetime"></a>

Request operations take a `request` by value. Use `std::move` to pass a prepared request. If the request borrows bytes through a buffer, keep the underlying storage alive until the operation completes. Moving the `request` moves its buffer view and leaves the bytes in your storage. Keep the returned [`riwo::http::basic_reply`](basic-reply.md#reply) alive while using views or references obtained from it.

### Example <a name="example"></a>

This synchronous excerpt assumes `client` is a `riwo::http::client`, `url` is the request URL and `error` is a `riwo::error_code`. It checks request and body errors before using the corresponding data. The complete example includes the server URL and a helper for printing bytes as text.

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

## Public members <a name="declarations"></a>

### `riwo::http::basic_client` <a name="client"></a>

<!-- signature:riwo.http.client -->

The client is move-only. Move construction or move assignment transfers its configuration and request state. Reuse a client across requests to keep its connection pool and cookie store available.

`executor_type` and `executor_t` both name the executor type `Exec`. `config_t` names `client_config`, `reply_t` names `basic_reply<executor_t>`, `exchange_t` names `basic_client_exchange<executor_t>`, and `client_session_ptr` names `std::shared_ptr<client_session>`.

### `riwo::http::client` <a name="client-alias"></a>

<!-- signature:riwo.http.client.alias -->

Use this alias with the default executor type. You can still pass a compatible executor to the constructor to choose where the client runs.

### Member types <a name="member-types"></a>

#### `executor_type` <a name="client-executor-type"></a>

<!-- signature:riwo.http.client.executor-type -->

Executor type supplied as `Exec` to `basic_client<Exec>`.

#### `executor_t` <a name="client-executor-t"></a>

<!-- signature:riwo.http.client.executor-t -->

Shorthand for `executor_type`.

#### `config_t` <a name="client-config-t"></a>

<!-- signature:riwo.http.client.config-t -->

Aliases [`riwo::http::client_config`](client-policies-api.md#client-config), the value used by constructors, `config()` and `set_config()`.

#### `exchange_t` <a name="client-exchange-t"></a>

<!-- signature:riwo.http.client.exchange-t -->

The [`riwo::http::basic_client_exchange`](transport-session-api.md#client-exchange) specialization returned by `open()` for this client's executor.

#### `reply_t` <a name="client-reply-t"></a>

<!-- signature:riwo.http.client.reply-t -->

The [`riwo::http::basic_reply`](basic-reply.md#reply) specialization returned by `send()`, `fetch()`, `get()` and `post()` for this client's executor.

#### `client_session_ptr` <a name="client-client-session-ptr"></a>

<!-- signature:riwo.http.client.client-session-ptr -->

Shared pointer to a [`riwo::http::client_session`](transport-session-api.md#client-session). Pass it to a session constructor to supply that session to the client.

### Constructors <a name="constructors"></a>

#### `basic_client(config)` <a name="client-constructor-default"></a>

<!-- signature:riwo.http.client.constructor-default -->

Uses the default Riwo I/O executor and creates a client using the supplied configuration. Calling this overload without arguments uses `client_config{}`.

#### `basic_client(executor, config)` <a name="client-constructor-executor"></a>

<!-- signature:riwo.http.client.constructor-executor -->

Constructs a client with a compatible executor or scheduler supplied by the application. The I/O context for asynchronous calls must remain valid and run while servicing their operations.

#### `basic_client(session, config)` <a name="client-constructor-session"></a>

<!-- signature:riwo.http.client.constructor-session -->

Uses the default Riwo I/O executor and the supplied session. An empty session pointer selects the client's own connection pool.

#### `basic_client(executor, session, config)` <a name="client-constructor-executor-session"></a>

<!-- signature:riwo.http.client.constructor-executor-session -->

Selects both the executor and the session. An empty session pointer selects the client's own connection pool.

#### `basic_client(connector, config)` <a name="client-constructor-connector"></a>

<!-- signature:riwo.http.client.constructor-connector -->

Uses the default Riwo I/O executor and creates a client whose connection pool opens transports through the supplied connector. An empty connector pointer causes a `riwo::invalid_argument` exception.

#### `basic_client(executor, connector, config)` <a name="client-constructor-executor-connector"></a>

<!-- signature:riwo.http.client.constructor-executor-connector -->

Selects both the executor and the connector. The connector pointer must be nonempty. For an in-memory connection example, see [HTTP custom transport example](transport-example.md).

#### `basic_client(basic_client&&)` <a name="client-move-constructor"></a>

<!-- signature:riwo.http.client.move-constructor -->

Transfers the source client's executor, configuration and session state. The source becomes a default-configured client on the same executor, without the injected session or connector.

#### `operator=(basic_client&&)` <a name="client-move-assignment"></a>

<!-- signature:riwo.http.client.move-assignment -->

Replaces this client's state with the source state and returns `*this`. The source is reset as in the move constructor. Self-assignment leaves the client as it was.

#### `~basic_client()` <a name="client-destructor"></a>

<!-- signature:riwo.http.client.destructor -->

Releases this wrapper's reference to its state. A session or cookie jar may remain alive while another owner holds it.

### `send()` <a name="client-send"></a>

<!-- signature:riwo.http.client.send -->

Submits the supplied request and completes when the response head is available. Check the completion result before inspecting `status()` or `headers()` on the reply. Use `body()` to process the response incrementally, or call `read_all()` to collect the remaining bytes. To stop reading the body, call `cancel()` on the reply.

### `fetch()` <a name="client-fetch"></a>

<!-- signature:riwo.http.client.fetch -->

Submits the request and completes after buffering the entire response body. Read those bytes through `buffered_body()`. This span borrows storage from the reply. Failures during either the request or the body read are reported through the operation's token. If the body exceeds `client_config::reply_limits.max_buffered_body`, the operation reports `http::errc::buffer_limit_exceeded`. The default buffering limit is 8 MiB. Choose `send()` and read in chunks if the response can exceed this limit.

### `get()` <a name="client-get"></a>

<!-- signature:riwo.http.client.get -->

Constructs a GET request from a value accepted by `riwo::url` and forwards it and the token to `send()`. The returned reply has a body reader. To set headers before starting a GET, construct a `request` with `method::get` and call `send()` or `fetch()` explicitly.

### `post()` <a name="client-post"></a>

<!-- signature:riwo.http.client.post -->

Constructs a POST request, attaches `body` as a borrowed buffer and calls `send()`. Keep the bytes valid until completion. Use a `request` and call `send()` or `fetch()` when you need to set `Content-Type` or use owned data or a file source.

### `open()` <a name="client-open"></a>

<!-- signature:riwo.http.client.open -->

Opens an exchange for the request and returns an `exchange_t`. Set headers and options on `request` before opening it. The [`riwo::http::body_spec`](server-api.md#body-spec) describes the body framing. Choose `body_spec::known(size)` when you know the size in advance or `body_spec::streaming()` when you produce the body as you go. Write to `exchange.request_body()`, call its `finish()` after the last chunk, then obtain the response head with `exchange.wait_reply()` and read the body with `exchange.reply_body()`. `exchange.cancel()` cancels the exchange.

### `open(method, url, spec, token)` <a name="client-open-with-method"></a>

<!-- signature:riwo.http.client.open-with-method -->

Constructs the request from `request_method` and `url`, then calls `open()` with the body specification and token. Use this overload when the method and URL are enough to describe the request head.

### `config()` <a name="client-config"></a>

<!-- signature:riwo.http.client.config -->

Returns a copy of the current `client_config`. Shared objects held by the configuration, such as a cookie jar, remain shared. Modify the copy and pass it to `set_config()` to apply new policy settings.

### `set_config()` <a name="client-set-config"></a>

<!-- signature:riwo.http.client.set-config -->

Replaces the client's configuration and recreates its request state for subsequent operations. The client keeps its executor. For a client using an internal connection pool, the replacement state starts with a new pool. Preserve `cookies.jar` in the supplied configuration if you want to reuse an enabled cookie store. The function returns a reference to the client.

### `get_executor()` <a name="client-get-executor"></a>

<!-- signature:riwo.http.client.get-executor -->

Returns a copy of the executor bound to the client. Use it to schedule work on the same executor or to construct a compatible component.

### `cookie_store()` <a name="client-cookie-store"></a>

<!-- signature:riwo.http.client.cookie-store -->

Returns the current shared cookie jar, or an empty pointer when cookies are disabled. When cookies are enabled and the configuration supplies no jar, the client creates one. Pass a shared jar in `client_config::cookies.jar` to share cookies between clients, and enable cookies for each client that uses it.

## See also <a name="related"></a>

- [`riwo::http::request`](request.md#request) and [`riwo::http::basic_reply`](basic-reply.md#reply)
- [Build your first HTTP client](first-client.md)
- [Synchronous HTTP client example](client-sync-example.md)
- [HTTP buffered and streaming client example](client-example.md) and [HTTP awaitable client example](client-awaitable-example.md)
- [HTTP client file transfer example](client-file-example.md), [HTTP client cookies example](client-cookies-example.md) and [HTTP proxy client example](proxy-client-example.md)
