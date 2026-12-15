`riwo::http::request` describes an outgoing HTTP request. Choose the method, destination URL, and headers, then attach a body if the server expects one. Move the request into the client to submit it.

- [Configure the request head](#request-head)
- [Choose a body source](#request-body)
- [Configure one request](#request-options)
- [See a POST example](#send-post)

## Header and CMake {#header-and-cmake}

Include `<riwo/http/client/request.h>`. Include `<riwo/http/client.h>` when the same file also uses the HTTP client.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations {#declarations}

### `riwo::http::request` {#request}

{{signature:riwo.http.request}}

A request is move-only. Finish preparing it before submission. Configuration methods return `request&`, so they can be chained. References returned by `url()`, `headers()`, and `options()` borrow from the request object.

### Construction and request head {#request-head}

#### `request(method, url)` {#constructor}

{{signature:riwo.http.request.constructor}}

Constructs a request for the given method and destination. `method_t` is an alias for `http::method` and `url_t` is an alias for `riwo::url`. A new request has no body or per-request policy overrides.

#### `method_t` {#request-method-type}

{{signature:riwo.http.request.method-type}}

Aliases `http::method`, the method type stored by the request and returned by `method()`.

#### `url_t` {#request-url-type}

{{signature:riwo.http.request.url-type}}

Aliases `riwo::url`, the URL type owned by the request and returned by reference from `url()`.

#### `~request()` {#request-destructor}

{{signature:riwo.http.request.destructor}}

Releases the owning request metadata and its body-source binding. The request does not own bytes supplied through `set_borrowed_body()`.

#### `request(request&&)` {#request-move-constructor}

{{signature:riwo.http.request.move-constructor}}

Transfers the source request, including its body description, headers and options. The source resets to a GET request with an empty URL and default fields. Any borrowed request bytes still belong to their original storage.

#### `operator=(request&&)` {#request-move-assignment}

{{signature:riwo.http.request.move-assignment}}

Replaces this request, resets the source as in the move constructor and returns `*this`. Self-assignment has no effect.

#### `method()` {#method}

{{signature:riwo.http.request.method}}

Returns the request method by value.

#### `url()` {#url}

{{signature:riwo.http.request.url}}

Returns a reference to the destination URL stored in the request.

#### `headers()` {#headers}

{{signature:riwo.http.request.headers}}

Returns the mutable header fields. For example, use `headers().add("Content-Type", "application/json")` before submitting a JSON request. Set the content type to match the bytes you supply.

#### `headers() const` {#headers-const}

{{signature:riwo.http.request.headers-const}}

Returns a read-only reference to the same header fields.

### Request body and trailers {#request-body}

#### `set_body()` {#set-body}

{{signature:riwo.http.request.set-body}}

Sets a body with the buffer’s byte length. The request stores a view of the bytes. Keep the backing storage alive and its contents unchanged until `send()` or `fetch()` completes, including after moving the request into the client.

#### `set_borrowed_body()` {#set-borrowed-body}

{{signature:riwo.http.request.set-borrowed-body}}

Calls `set_body()` with the same lifetime requirements. Use this spelling to make the borrowing explicit at the call site.

#### `set_file()` {#set-file}

{{signature:riwo.http.request.set-file}}

Stores the path of a file to upload. The client opens the file and determines its length when preparing to send, then reads it incrementally. Keep the file readable and its contents stable through completion. An open or read failure is reported through the client operation.

#### `set_source()` {#set-source}

{{signature:riwo.http.request.set-source}}

Stores a body source. If its `size()` has a value, the request records the length. Otherwise, the body is treated as a stream of unknown length. Use `memory_body_source` to keep the bytes with the request. The `const_buffer` constructor of that source copies the bytes, and the vector constructor takes an owning `std::vector<std::byte>` by value. A custom source supplies `size()`, `replayable()`, `read_some()`, `rewind()`, and `cancel()`. Its `replayable()` result determines whether the client can resend the source.

#### `set_trailers()` {#set-trailers}

{{signature:riwo.http.request.set-trailers}}

Sets fields to transmit after the body. Call it after choosing a body because each body setter clears previously configured trailers. A request whose body description is `body_spec::empty()` rejects nonempty trailers.

#### `body_description()` {#body-description}

{{signature:riwo.http.request.body-description}}

Returns the current framing description by value, including the optional byte length and configured trailer names. A file chosen with `set_file()` has no recorded length until the client prepares it.

#### `has_body_source()` {#has-body-source}

{{signature:riwo.http.request.has-body-source}}

Returns whether there is a configured buffer, body source, or nonempty file path. For example, a selected zero-byte buffer still counts as a body source.

### Per-request options {#request-options}

#### `set_options()` {#set-options}

{{signature:riwo.http.request.set-options}}

Replaces the whole `request_options` value, including progress observers. Empty optional fields keep the client’s corresponding defaults. Call an individual setter when changing a single option.

#### `options()` {#options}

{{signature:riwo.http.request.options}}

Returns a read-only reference to the request options. This shows the overrides stored on this object, before the client combines them with its defaults.

#### `set_proxy()` {#set-proxy}

{{signature:riwo.http.request.set-proxy}}

Overrides the client’s proxy policy for this request. The proxy example uses this member to specify an HTTP forward proxy. [Proxy example]({{page:http.example.proxy-client}})

#### `set_redirects()` {#set-redirects}

{{signature:riwo.http.request.set-redirects}}

Overrides the redirect policy. Set `redirect_policy::max_redirects` to `0` to handle redirects yourself. The default client follows up to five redirects and disallows changing from HTTPS to HTTP.

#### `set_retries()` {#set-retries}

{{signature:riwo.http.request.set-retries}}

Overrides the retry policy. `retry_policy::max_attempts` includes the original attempt. By default, the client allows up to two attempts for eligible idempotent requests and disables retries for non-idempotent requests.

#### `set_auto_decompression()` {#set-auto-decompression}

{{signature:riwo.http.request.set-auto-decompression}}

Overrides automatic response decompression. Calling without an argument enables it. Decoding requires the corresponding codec to be enabled in the HTTP build. [HTTP module]({{page:module.http}})

#### `on_upload_progress()` {#on-upload-progress}

{{signature:riwo.http.request.on-upload-progress}}

Registers an observer that receives the transferred and total byte counts during upload. The total is `0` when the length is unknown. Keep any objects captured by reference alive through the client operation.

#### `on_download_progress()` {#on-download-progress}

{{signature:riwo.http.request.on-download-progress}}

Registers an observer for the response body with the same byte-count arguments. After `send()` returns the response head, notifications can continue as the caller reads the body. Keep any objects captured by reference alive through the body reads. [File transfer example]({{page:http.example.client-file}})

### Protocol options {#protocol-options}

#### `set_connect_protocol()` {#set-connect-protocol}

{{signature:riwo.http.request.set-connect-protocol}}

Records the protocol for an extended `CONNECT` request. Use method `CONNECT` and supply a nonempty protocol name. Use a transport and peer that support the extended CONNECT exchange.

#### `connect_protocol()` {#connect-protocol}

{{signature:riwo.http.request.connect-protocol}}

Returns the optional extended CONNECT protocol name by value.

#### `set_upgrade_protocol()` {#set-upgrade-protocol}

{{signature:riwo.http.request.set-upgrade-protocol}}

Records a nonempty protocol name for an HTTP Upgrade request. Protocol negotiation takes place when the request is submitted.

#### `upgrade_protocol()` {#upgrade-protocol}

{{signature:riwo.http.request.upgrade-protocol}}

Returns the optional Upgrade protocol name by value.

## Detailed description {#behavior}

Call `send()` for a response whose body you want to read incrementally. Call `fetch()` to receive the entire body in a bounded buffer. The two operations take the request by value, so submit an existing request with `std::move(request)`.

Use `set_body()` for a literal or another stable buffer. For a dynamically built payload that may go out of scope, copy the bytes into `memory_body_source` and pass the source to `set_source()`. Use `set_file()` to upload a large file without loading it all into a memory buffer.

### Send a POST request {#send-post}

The client example sends text to the local server’s `/echo` route. After adding `Content-Type` and attaching a string literal, it moves the POST request into `fetch()` and inspects the echoed bytes. The second request shows how to read a streamed reply and its trailers. [Build and run the client example]({{page:http.example.client}})

{{snippet:http.client.buffered-and-streaming}}

### Redirects, retries, and body replay {#retry-and-redirect}

The client considers redirects with `Location` for statuses `301`, `302`, `303`, `307`, and `308`. It converts POST to GET for `301` and `302`, and converts non-HEAD requests to GET for `303`. When it switches to GET this way, it drops the body. For a redirect that retains a body, a body source must support replay. A buffer body is reused as-is, so its backing storage must remain valid through the whole operation. When following a redirect to a different origin, the client removes the supplied `Authorization`, `Proxy-Authorization`, and `Cookie` headers.

The retry policy is applied to eligible failures. Requests marked `request_delivery::possibly_processed` are ineligible for automatic retry because the peer may already have processed them. A body source must report that it is replayable before the client retries it. Buffer bodies can be resent from the same borrowed bytes, so keep their storage valid through all attempts. For example, a source that reads a one-pass stream can return `false` from `replayable()` to avoid resending bytes that it cannot regenerate.

## Errors {#errors}

`set_connect_protocol()` throws `riwo::invalid_argument` for a method other than CONNECT or an empty protocol name. `set_upgrade_protocol()` throws the same exception for an empty name. `set_trailers()` throws it when adding nonempty trailers to a request with no body configured.

URL, file, protocol, and transfer failures during submission are reported by the completion token of `send()` or `fetch()`. Pass an `error_code` lvalue to check a synchronous error explicitly. After a successful operation, inspect the reply status to handle an HTTP response such as `404` separately. [HTTP errors]({{api:riwo.http.errc}})

## Related documentation {#related}

- {{api:riwo.http.client}}
- {{api:riwo.http.reply}}
- {{page:http.first-client}}
- {{page:http.example.client-file}}
