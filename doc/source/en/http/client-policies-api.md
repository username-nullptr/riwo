`client_config` sets the defaults used by an HTTP client. A request can override proxy, redirect, retry and decompression settings for one operation.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/client/config.h>` for client policy types and `<riwo/http/client/request.h>` for per-request options. Link the HTTP component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations {#declarations}

The following sections describe client-wide defaults, per-request overrides and progress callbacks.

## Client defaults {#client-defaults}

#### `riwo::http::client_config` {#client-config}

`<riwo/http/client/config.h>`

{{signature:riwo.http.client-config}}

Collects defaults for client requests, response handling, and connection management.

#### `riwo::http::client_config::protocols` {#client-config-protocols}

{{signature:riwo.http.client-config.protocols}}

Sets HTTP version requirements and negotiation preference.

#### `riwo::http::client_config::proxy` {#client-config-proxy}

{{signature:riwo.http.client-config.proxy}}

Supplies default proxy selection, bypass, and authentication settings.

#### `riwo::http::client_config::tls` {#client-config-tls}

{{signature:riwo.http.client-config.tls}}

Sets the default peer-verification and trust policy for TLS connections.

#### `riwo::http::client_config::timeout` {#client-config-timeout}

{{signature:riwo.http.client-config.timeout}}

Supplies connection and I/O timeouts for client operations.

#### `riwo::http::client_config::pool` {#client-config-pool}

{{signature:riwo.http.client-config.pool}}

Sets the session capacity, waiter capacity, and idle lifetime of pooled connections.

#### `riwo::http::client_config::redirects` {#client-config-redirects}

{{signature:riwo.http.client-config.redirects}}

Controls automatic redirects for requests without an override.

#### `riwo::http::client_config::retries` {#client-config-retries}

{{signature:riwo.http.client-config.retries}}

Defines default transport retry limits and eligible request methods.

#### `riwo::http::client_config::cookies` {#client-config-cookies}

{{signature:riwo.http.client-config.cookies}}

Controls automatic Cookie storage and selection and can supply a shared jar.

#### `riwo::http::client_config::reply_limits` {#client-config-reply-limits}

{{signature:riwo.http.client-config.reply-limits}}

Limits incoming response parsing and body sizes.

#### `riwo::http::client_config::h2` {#client-config-h2}

{{signature:riwo.http.client-config.h2}}

Sets HTTP/2-specific session parameters when HTTP/2 support is compiled in.

#### `riwo::http::client_config::auto_decompression` {#client-config-auto-decompression}

{{signature:riwo.http.client-config.auto-decompression}}

Pass a `client_config` to the `basic_client` constructor or `set_config()`. It groups protocol negotiation, proxy and TLS policy, timeouts, connection pooling, redirects, retries, cookies and response limits. `h2` is present when the library is built with HTTP/2 support. `auto_decompression` defaults to `true`.

The `basic_client::config()` accessor returns a copy. Update a copy and pass it to `set_config()` to apply new defaults. A request copies the policy that applies when the operation is initiated. Set policy before starting a request when a caller needs deterministic behavior.

#### `riwo::http::pool_config` {#pool-config}

`<riwo/http/client/config.h>`

{{signature:riwo.http.pool-config}}

Configures capacity and idle expiry for reusable client sessions.

#### `riwo::http::pool_config::max_sessions_per_origin` {#pool-config-max-sessions-per-origin}

{{signature:riwo.http.pool-config.max-sessions-per-origin}}

Caps pooled sessions for a single origin. The default is four.

#### `riwo::http::pool_config::max_waiters_per_origin` {#pool-config-max-waiters-per-origin}

{{signature:riwo.http.pool-config.max-waiters-per-origin}}

Caps requests queued while waiting for session capacity for an origin.

#### `riwo::http::pool_config::idle_timeout` {#pool-config-idle-timeout}

{{signature:riwo.http.pool-config.idle-timeout}}

The client pool is partitioned by origin. `max_sessions_per_origin` limits active and connecting sessions for one origin and defaults to four. `max_waiters_per_origin` bounds requests waiting for a session and defaults to 1024. A zero session limit disables pooled sessions. `idle_timeout` controls how long an unused session remains eligible for reuse and defaults to 60 seconds. Pool wait duration is bounded separately by `timeout_policy::pool_wait`.

Reuse a client to reuse its pool. Replacing the client configuration recreates internal request state, including its internal pool. If several clients should share connections, construct them with the same externally managed session instead of relying on separate internal pools.

#### `riwo::http::redirect_policy` {#redirect-policy}

`<riwo/http/client/config.h>`

{{signature:riwo.http.redirect-policy}}

Sets the maximum number of redirects and whether HTTPS may downgrade to HTTP.

#### `riwo::http::redirect_policy::max_redirects` {#redirect-policy-max-redirects}

{{signature:riwo.http.redirect-policy.max-redirects}}

Limits the number of redirects followed per request. Zero disables redirect following.

#### `riwo::http::redirect_policy::allow_https_to_http` {#redirect-policy-allow-https-to-http}

{{signature:riwo.http.redirect-policy.allow-https-to-http}}

The default redirect budget is five. The client follows HTTP redirect responses with status 301, 302, 303, 307 or 308 when a `Location` header is present. A 303 changes a non-HEAD method to GET. A 301 or 302 changes POST to GET. A 307 or 308 preserves the method and body. Replaying a body requires a replayable source. Cross-origin redirects remove credential headers. HTTPS-to-HTTP redirects are rejected unless `allow_https_to_http` is enabled.

#### `riwo::http::retry_policy` {#retry-policy}

`<riwo/http/client/config.h>`

{{signature:riwo.http.retry-policy}}

Controls the total attempt budget and the methods eligible for retry after a transport failure.

#### `riwo::http::retry_policy::max_attempts` {#retry-policy-max-attempts}

{{signature:riwo.http.retry-policy.max-attempts}}

Caps total attempts, including the original request.

#### `riwo::http::retry_policy::retry_idempotent` {#retry-policy-retry-idempotent}

{{signature:riwo.http.retry-policy.retry-idempotent}}

Allows eligible idempotent requests to be retried. Delivery and body replay constraints still apply.

#### `riwo::http::retry_policy::retry_non_idempotent` {#retry-policy-retry-non-idempotent}

{{signature:riwo.http.retry-policy.retry-non-idempotent}}

`max_attempts` is the total attempt limit, including the first attempt, and defaults to two. Idempotent methods are eligible for retry by default. Other methods require `retry_non_idempotent = true`. The client retries only when the previous attempt was not known to have been processed. A request with a body source also requires that source to be replayable. These checks prevent an automatic retry from silently duplicating a request whose delivery is uncertain.

## Per-request options {#request-options}

Use `request_options` to override a client policy for one request while preserving the defaults for subsequent requests.

### `riwo::http::request_options` {#request-options-type}

`<riwo/http/client/request.h>`

{{signature:riwo.http.request-options}}

Stores per-request policy overrides and observers. Unset optional overrides inherit client settings.

#### `riwo::http::request_options::proxy` {#request-options-proxy}

{{signature:riwo.http.request-options.proxy}}

Overrides the client's proxy policy for this request when present.

#### `riwo::http::request_options::redirects` {#request-options-redirects}

{{signature:riwo.http.request-options.redirects}}

Overrides automatic redirect handling for this request when present.

#### `riwo::http::request_options::retries` {#request-options-retries}

{{signature:riwo.http.request-options.retries}}

Overrides transport retry policy for this request when present.

#### `riwo::http::request_options::auto_decompression` {#request-options-auto-decompression}

{{signature:riwo.http.request-options.auto-decompression}}

Controls automatic response-body decompression for this request when set.

#### `riwo::http::request_options::upload_progress` {#request-options-upload-progress}

{{signature:riwo.http.request-options.upload-progress}}

Callback notified as request-body bytes are transferred. The reported total is optional for unknown-length bodies.

#### `riwo::http::request_options::download_progress` {#request-options-download-progress}

{{signature:riwo.http.request-options.download-progress}}

Each optional policy overrides the corresponding client default when it has a value. An unset option inherits from `client_config`. The progress callbacks are request-specific and are copied into the operation when it starts. Keep state captured by a callback alive until the request completes.

Use `request::set_options()` to replace the whole options object. Convenience setters such as `set_proxy()`, `set_redirects()`, `set_retries()` and `set_auto_decompression()` update one option. `on_upload_progress()` and `on_download_progress()` install callbacks without changing other options.

#### `riwo::http::progress_observer` {#progress-observer}

`<riwo/http/client/request.h>`

{{signature:riwo.http.progress-observer}}

The callback receives bytes transferred and the total length. A total of zero means that the length is unknown. Progress values describe the active transfer attempt, so redirects or retries can start a new transfer. Keep the callback inexpensive because it may be called repeatedly as chunks are moved.

## Behavior {#behavior}

Configure a reusable client with policy that is common to its requests. Put differences that depend on a particular URL, body or user action in `request_options`. For example, a download can raise its response limit, disable decompression, and install a download observer without changing the defaults used by other requests.

```cpp
#include <riwo/http/client.h>
#include <cstdint>
#include <iostream>
#include <utility>

int main()
{
	riwo::http::client client;
	riwo::url url {"https://example.com/download"};
	riwo::http::request request {riwo::http::method::get, url};
	riwo::http::request_options options;
	options.redirects = riwo::http::redirect_policy {.max_redirects = 2};
	options.download_progress = [](uint64_t transferred, uint64_t total) {
		std::cout << transferred << " / " << total << '\n';
	};
	request.set_options(std::move(options));
	auto reply = client.send(std::move(request));
	if( reply.status().code() >= 400 )
		std::cerr << "HTTP status: " << reply.status().code() << '\n';
}
```

The synchronous call throws `riwo::system_error` on operation failure. For asynchronous use, pass `riwo::use_awaitable` or a completion handler and keep the client's executor running until completion. A received HTTP error status is still a successful HTTP exchange. Inspect `reply.status()` separately from the operation error.

## Errors {#errors}

Transport, timeout, TLS, protocol and response-limit failures are operation errors. The synchronous token reports them by throwing `riwo::system_error`; asynchronous tokens deliver them through the completion result. Redirect exhaustion, a non-replayable body that would need to be resent, or a pool wait timeout can also end the operation with an error. An HTTP status such as 404 or 503 is response data and must be checked through `reply.status()`.

## Related pages {#related}

- {{api:riwo.http.client}}
- {{api:riwo.http.request}}
- {{api:riwo.http.reply}}
- {{page:api.http.cookies}}
- {{page:api.http.transport}}
