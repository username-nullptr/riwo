`riwo::http::request` describes an outgoing HTTP request. Choose the method, destination URL, and headers, then attach a body if the server expects one. Move the request into the client to submit it.

- [Configure the request head](#request-head)
- [Choose a body source](#request-body)
- [Configure one request](#request-options)
- [See a POST example](#send-post)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/client/request.h>`. Include `<riwo/http/client.h>` when the same file also uses the HTTP client.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations <a name="declarations"></a>

### `riwo::http::request` <a name="request"></a>

<!-- signature:riwo.http.request -->

A request is move-only. Finish preparing it before submission. Configuration methods return `request&`, so they can be chained. References returned by `url()`, `headers()`, and `options()` borrow from the request object.

### Construction and request head <a name="request-head"></a>

#### `request(method, url)` <a name="constructor"></a>

<!-- signature:riwo.http.request.constructor -->

Constructs a request for the given method and destination. `method_t` is an alias for `http::method` and `url_t` is an alias for `riwo::url`. A new request has no body or per-request policy overrides.

#### `method_t` <a name="request-method-type"></a>

<!-- signature:riwo.http.request.method-type -->

Aliases `http::method`, the method type stored by the request and returned by `method()`.

#### `url_t` <a name="request-url-type"></a>

<!-- signature:riwo.http.request.url-type -->

Aliases `riwo::url`, the URL type owned by the request and returned by reference from `url()`.

#### `~request()` <a name="request-destructor"></a>

<!-- signature:riwo.http.request.destructor -->

Releases the owning request metadata and its body-source binding. The request does not own bytes supplied through `set_borrowed_body()`.

#### `request(request&&)` <a name="request-move-constructor"></a>

<!-- signature:riwo.http.request.move-constructor -->

Transfers the source request, including its body description, headers and options. The source resets to a GET request with an empty URL and default fields. Any borrowed request bytes still belong to their original storage.

#### `operator=(request&&)` <a name="request-move-assignment"></a>

<!-- signature:riwo.http.request.move-assignment -->

Replaces this request, resets the source as in the move constructor and returns `*this`. Self-assignment has no effect.

#### `method()` <a name="method"></a>

<!-- signature:riwo.http.request.method -->

Returns the request method by value.

#### `url()` <a name="url"></a>

<!-- signature:riwo.http.request.url -->

Returns a reference to the destination URL stored in the request.

#### `headers()` <a name="headers"></a>

<!-- signature:riwo.http.request.headers -->

Returns the mutable header fields. For example, use `headers().add("Content-Type", "application/json")` before submitting a JSON request. Set the content type to match the bytes you supply.

#### `headers() const` <a name="headers-const"></a>

<!-- signature:riwo.http.request.headers-const -->

Returns a read-only reference to the same header fields.

### Request body and trailers <a name="request-body"></a>

#### `set_body()` <a name="set-body"></a>

<!-- signature:riwo.http.request.set-body -->

Sets a body with the buffer’s byte length. The request stores a view of the bytes. Keep the backing storage alive and its contents unchanged until `send()` or `fetch()` completes, including after moving the request into the client.

#### `set_borrowed_body()` <a name="set-borrowed-body"></a>

<!-- signature:riwo.http.request.set-borrowed-body -->

Calls `set_body()` with the same lifetime requirements. Use this spelling to make the borrowing explicit at the call site.

#### `set_file()` <a name="set-file"></a>

<!-- signature:riwo.http.request.set-file -->

Stores the path of a file to upload. The client opens the file and determines its length when preparing to send, then reads it incrementally. Keep the file readable and its contents stable through completion. An open or read failure is reported through the client operation.

#### `set_source()` <a name="set-source"></a>

<!-- signature:riwo.http.request.set-source -->

Stores a body source. If its `size()` has a value, the request records the length. Otherwise, the body is treated as a stream of unknown length. Use `memory_body_source` to keep the bytes with the request. The `const_buffer` constructor of that source copies the bytes, and the vector constructor takes an owning `std::vector<std::byte>` by value. A custom source supplies `size()`, `replayable()`, `read_some()`, `rewind()`, and `cancel()`. Its `replayable()` result determines whether the client can resend the source.

#### `set_trailers()` <a name="set-trailers"></a>

<!-- signature:riwo.http.request.set-trailers -->

Sets fields to transmit after the body. Call it after choosing a body because each body setter clears previously configured trailers. A request whose body description is `body_spec::empty()` rejects nonempty trailers.

#### `body_description()` <a name="body-description"></a>

<!-- signature:riwo.http.request.body-description -->

Returns the current framing description by value, including the optional byte length and configured trailer names. A file chosen with `set_file()` has no recorded length until the client prepares it.

#### `has_body_source()` <a name="has-body-source"></a>

<!-- signature:riwo.http.request.has-body-source -->

Returns whether there is a configured buffer, body source, or nonempty file path. For example, a selected zero-byte buffer still counts as a body source.

### Per-request options <a name="request-options"></a>

#### `set_options()` <a name="set-options"></a>

<!-- signature:riwo.http.request.set-options -->

Replaces the whole `request_options` value, including progress observers. Empty optional fields keep the client’s corresponding defaults. Call an individual setter when changing a single option.

#### `options()` <a name="options"></a>

<!-- signature:riwo.http.request.options -->

Returns a read-only reference to the request options. This shows the overrides stored on this object, before the client combines them with its defaults.

#### `set_proxy()` <a name="set-proxy"></a>

<!-- signature:riwo.http.request.set-proxy -->

Overrides the client’s proxy policy for this request. The proxy example uses this member to specify an HTTP forward proxy. [Proxy example](proxy-client-example.md)

#### `set_redirects()` <a name="set-redirects"></a>

<!-- signature:riwo.http.request.set-redirects -->

Overrides the redirect policy. Set `redirect_policy::max_redirects` to `0` to handle redirects yourself. The default client follows up to five redirects and disallows changing from HTTPS to HTTP.

#### `set_retries()` <a name="set-retries"></a>

<!-- signature:riwo.http.request.set-retries -->

Overrides the retry policy. `retry_policy::max_attempts` includes the original attempt. By default, the client allows up to two attempts for eligible idempotent requests and disables retries for non-idempotent requests.

#### `set_auto_decompression()` <a name="set-auto-decompression"></a>

<!-- signature:riwo.http.request.set-auto-decompression -->

Overrides automatic response decompression. Calling without an argument enables it. Decoding requires the corresponding codec to be enabled in the HTTP build. [HTTP module](../modules/http-index.md)

#### `on_upload_progress()` <a name="on-upload-progress"></a>

<!-- signature:riwo.http.request.on-upload-progress -->

Registers an observer that receives the transferred and total byte counts during upload. The total is `0` when the length is unknown. Keep any objects captured by reference alive through the client operation.

#### `on_download_progress()` <a name="on-download-progress"></a>

<!-- signature:riwo.http.request.on-download-progress -->

Registers an observer for the response body with the same byte-count arguments. After `send()` returns the response head, notifications can continue as the caller reads the body. Keep any objects captured by reference alive through the body reads. [File transfer example](client-file-example.md)

### Protocol options <a name="protocol-options"></a>

#### `set_connect_protocol()` <a name="set-connect-protocol"></a>

<!-- signature:riwo.http.request.set-connect-protocol -->

Records the protocol for an extended `CONNECT` request. Use method `CONNECT` and supply a nonempty protocol name. Use a transport and peer that support the extended CONNECT exchange.

#### `connect_protocol()` <a name="connect-protocol"></a>

<!-- signature:riwo.http.request.connect-protocol -->

Returns the optional extended CONNECT protocol name by value.

#### `set_upgrade_protocol()` <a name="set-upgrade-protocol"></a>

<!-- signature:riwo.http.request.set-upgrade-protocol -->

Records a nonempty protocol name for an HTTP Upgrade request. Protocol negotiation takes place when the request is submitted.

#### `upgrade_protocol()` <a name="upgrade-protocol"></a>

<!-- signature:riwo.http.request.upgrade-protocol -->

Returns the optional Upgrade protocol name by value.

## Detailed description <a name="behavior"></a>

Call `send()` for a response whose body you want to read incrementally. Call `fetch()` to receive the entire body in a bounded buffer. The two operations take the request by value, so submit an existing request with `std::move(request)`.

Use `set_body()` for a literal or another stable buffer. For a dynamically built payload that may go out of scope, copy the bytes into `memory_body_source` and pass the source to `set_source()`. Use `set_file()` to upload a large file without loading it all into a memory buffer.

### Send a POST request <a name="send-post"></a>

The client example sends text to the local server’s `/echo` route. After adding `Content-Type` and attaching a string literal, it moves the POST request into `fetch()` and inspects the echoed bytes. The second request shows how to read a streamed reply and its trailers. [Build and run the client example](client-example.md)

<!-- snippet:http.client.buffered-and-streaming -->
[`examples/http/client.cpp`](../../../../examples/http/client.cpp)
<!-- /snippet -->

### Redirects, retries, and body replay <a name="retry-and-redirect"></a>

The client considers redirects with `Location` for statuses `301`, `302`, `303`, `307`, and `308`. It converts POST to GET for `301` and `302`, and converts non-HEAD requests to GET for `303`. When it switches to GET this way, it drops the body. For a redirect that retains a body, a body source must support replay. A buffer body is reused as-is, so its backing storage must remain valid through the whole operation. When following a redirect to a different origin, the client removes the supplied `Authorization`, `Proxy-Authorization`, and `Cookie` headers.

The retry policy is applied to eligible failures. Requests marked `request_delivery::possibly_processed` are ineligible for automatic retry because the peer may already have processed them. A body source must report that it is replayable before the client retries it. Buffer bodies can be resent from the same borrowed bytes, so keep their storage valid through all attempts. For example, a source that reads a one-pass stream can return `false` from `replayable()` to avoid resending bytes that it cannot regenerate.

## Errors <a name="errors"></a>

`set_connect_protocol()` throws `riwo::invalid_argument` for a method other than CONNECT or an empty protocol name. `set_upgrade_protocol()` throws the same exception for an empty name. `set_trailers()` throws it when adding nonempty trailers to a request with no body configured.

URL, file, protocol, and transfer failures during submission are reported by the completion token of `send()` or `fetch()`. Pass an `error_code` lvalue to check a synchronous error explicitly. After a successful operation, inspect the reply status to handle an HTTP response such as `404` separately. [HTTP errors](protocol-api.md#errc)

## Related documentation <a name="related"></a>

- [`riwo::http::basic_client`](basic-client.md#client)
- [`riwo::http::basic_reply`](basic-reply.md#reply)
- [Build your first HTTP client](first-client.md)
- [HTTP client file transfer example](client-file-example.md)
