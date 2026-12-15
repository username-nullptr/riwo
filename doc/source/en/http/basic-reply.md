`riwo::http::basic_reply` holds the status and headers returned by an HTTP client and provides access to the response body. Inspect the head, then choose the appropriate way to consume the body.

- [Inspect status, headers, and protocol](#response-metadata)
- [Read, save, or skip the body](#body-transfer)
- [Understand lifetime and ownership](#lifetime)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/client/reply.h>` for the reply type. The umbrella header `<riwo/http/client.h>` also provides it.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations <a name="declarations"></a>

### `riwo::http::basic_reply` <a name="reply"></a>

<!-- signature:riwo.http.reply -->

A `basic_reply<Exec>` can be moved. `basic_client<Exec>` returns a reply associated with the same executor type. The default constructor, when available for `Exec`, and the executor-only constructor create an empty reply. Client code typically obtains a readable reply from `send()`, `get()`, or `fetch()`.

### `riwo::http::reply` <a name="reply-alias"></a>

<!-- signature:riwo.http.reply.alias -->

`reply` is the default specialization, using `asio::any_io_executor`.

### Member types <a name="member-types"></a>

#### `riwo::http::reply_head` <a name="reply-head-alias"></a>

<!-- signature:riwo.http.reply.head-alias -->

Aliases [`riwo::http::response_head`](server-api.md#response-head), which stores the status and response fields.

#### `executor_type` <a name="reply-executor-type"></a>

<!-- signature:riwo.http.reply.executor-type -->

Executor type supplied as `Exec` to `basic_reply<Exec>`.

#### `executor_t` <a name="reply-executor-t"></a>

<!-- signature:riwo.http.reply.executor-t -->

Shorthand for `executor_type`.

#### `status_t` <a name="reply-status-t"></a>

<!-- signature:riwo.http.reply.status-t -->

Aliases `http::status`, the type returned by `status()`.

#### `body_reader_t` <a name="reply-body-reader-t"></a>

<!-- signature:riwo.http.reply.body-reader-t -->

The [`riwo::http::basic_body_reader`](body-api.md#body-reader) specialization for the reply's executor. `body()` returns a reference to this reader.

### Construction and lifetime <a name="construction-and-lifetime"></a>

#### `basic_reply(executor)` <a name="reply-executor-constructor"></a>

<!-- signature:riwo.http.reply.executor-constructor -->

Creates an empty reply associated with the supplied executor or compatible scheduler. Its status is the default response-head status and does not describe a received response.

#### `basic_reply()` <a name="reply-default-constructor"></a>

<!-- signature:riwo.http.reply.default-constructor -->

Creates an empty reply bound to Riwo's default executor, when that executor can be used as `executor_t`.

#### `~basic_reply()` <a name="reply-destructor"></a>

<!-- signature:riwo.http.reply.destructor -->

Releases the reply's ownership of its response state. Finish operations that use a borrowed `body()`, `headers()` or `buffered_body()` result while the relevant state remains alive.

#### `basic_reply(basic_reply&&)` <a name="reply-move-constructor"></a>

<!-- signature:riwo.http.reply.move-constructor -->

Transfers the response head, body reader, buffered bytes and owning state. The source becomes an empty reply on the original executor, with default response head and both protocol values set to HTTP/1.1.

#### `operator=(basic_reply&&)` <a name="reply-move-assignment"></a>

<!-- signature:riwo.http.reply.move-assignment -->

Replaces the current reply, empties the source as in the move constructor and returns `*this`. Self-assignment has no effect.

### Response metadata <a name="response-metadata"></a>

#### `status()` <a name="status"></a>

<!-- signature:riwo.http.reply.status -->

Returns the HTTP status by value. Use `status().code()` to get the numeric code and decide whether to process the payload. For example, a response can have status `404` even though the client received it successfully.

#### `headers()` <a name="headers"></a>

<!-- signature:riwo.http.reply.headers -->

Returns a read-only reference to the response headers. Use `headers().find_first("Content-Type")` to look up a header before choosing how to parse the body. Trailer fields use the body reader’s `trailers()` operation.

#### `selected_protocol()` <a name="selected-protocol"></a>

<!-- signature:riwo.http.reply.selected-protocol -->

Returns the protocol selected by the client for the exchange, such as `protocol::v1_1` or, with HTTP/2 support, `protocol::v2`.

#### `http_version()` <a name="http-version"></a>

<!-- signature:riwo.http.reply.http-version -->

Returns the HTTP version of the received message. Use it when recording or inspecting the response’s wire version.

#### `get_executor()` <a name="get-executor"></a>

<!-- signature:riwo.http.reply.get-executor -->

Returns the associated executor by value. `executor_t` and `executor_type` both name the `Exec` template argument.

### Body access and transfer <a name="body-transfer"></a>

#### `body()` <a name="body"></a>

<!-- signature:riwo.http.reply.body -->

Returns a reference to the reply’s `body_reader_t`, an alias for `basic_body_reader<executor_t>`. Read into your own buffer with `read_some()`, drain skipped bytes with `discard()`, and obtain trailing fields with `trailers()` after EOF. Each consuming operation advances the same reader.

#### `buffered_body()` <a name="buffered-body"></a>

<!-- signature:riwo.http.reply.buffered-body -->

Returns a `std::span<const std::byte>` backed by the reply. Use it after `fetch()` completes successfully. The span can be empty for a response with zero bytes. `read_all()` returns a separate owned vector and leaves the span unchanged.

#### `read_all()` <a name="read-all"></a>

<!-- signature:riwo.http.reply.read-all -->

Reads from the current body position through EOF and gives the caller an owned `std::vector<std::byte>`. After an earlier `body().read_some()` call, the vector contains only the remaining bytes. The configured buffering limit applies to each call.

#### `save_file(path)` <a name="save-file"></a>

<!-- signature:riwo.http.reply.save-file -->

Streams the remaining body to a path and reports the number of bytes saved as `uint64_t`. This overload creates or truncates the destination as a binary file. Inspect the HTTP status before calling it when the path must contain only a successful response’s payload.

#### `save_file(file)` <a name="save-file-stream"></a>

<!-- signature:riwo.http.reply.save-file-stream -->

Streams the remaining body to an object accepted by `file_sink`, such as a moved `std::ofstream` or a borrowed file handle. Keep a borrowed file alive until the operation completes. The result is the number of bytes saved.

#### `cancel()` <a name="cancel"></a>

<!-- signature:riwo.http.reply.cancel -->

Requests cancellation of this reply’s body reader. Use it to stop reading the body. If you want to finish receiving the body while ignoring its content, use `body().discard()` and check its result.

## Detailed description <a name="behavior"></a>

Use `send()` or `get()` to act as soon as the response head has arrived. Check its status and headers, then call `read_all()` for a small body, `save_file()` for a download, or `body().read_some()` for incremental parsing.

Use `fetch()` when all bytes must be available before your request operation completes. A successful call stores the collected bytes in the reply and leaves the reader at EOF. Use `buffered_body()` to access those bytes, or copy them into your own storage if you need them after the reply goes out of scope.

### Receive and check a reply <a name="read-a-reply"></a>

This synchronous example calls `get()` and handles a possible error at each I/O step. A program that only accepts a successful HTTP status can check `reply.status().code()` after `get()` and decide whether to read the body as a result or as an error message. [Run the synchronous example](client-sync-example.md)

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

For an awaited request and read, pass `riwo::use_awaitable` at both I/O steps. [Coroutine client example](client-awaitable-example.md)

### Process a large body in chunks <a name="read-in-chunks"></a>

Keep one nonempty buffer for the read loop. Pass it to `body().read_some()` and check the operation error. Consume the first `result.bytes` bytes before testing `result.eof`, because the final successful read can report both data and EOF. For an asynchronous read, keep that buffer valid until the operation completes.

This synchronous loop counts the bytes from the local example server’s `/stream` route. Replace the count with processing of each chunk when you need to parse or transform a stream.

```cpp
riwo::http::client client;
auto reply = client.get("http://127.0.0.1:8080/stream");
std::array<std::byte,4096> buffer {};
uint64_t received = 0;

for(;;)
{
	const auto result = reply.body().read_some(riwo::buffer(buffer));
	received += result.bytes;
	if( result.eof )
		break;
}
auto trailers = reply.body().trailers();
```

If the response body is unnecessary, use `body().discard()` to drain it. The operation reports `http::errc::buffer_limit_exceeded` if the discarded bytes exceed `reply_limits.max_discard_body`. For a download, `save_file()` streams to a sink while bypassing the whole-body buffering limit. [File transfer example](client-file-example.md)

### Ownership and lifetime <a name="lifetime"></a>

Keep the reply alive while using references from `headers()` and `body()` or a span from `buffered_body()`. After moving a reply, obtain these values from the destination object. A vector returned from a successful `read_all()` owns its bytes independently.

Keep the reply alive until any pending async operation on it completes. Wait for each read, discard, save, or trailer operation before starting the next operation on the same reader. Use the associated executor for asynchronous work.

## Errors <a name="errors"></a>

Handle an I/O failure through the completion token. Omit the token for an exception on synchronous failure, or pass an `error_code` lvalue to receive the error explicitly. Separately check the HTTP status on a successfully received response. A write failure from `save_file()` can leave a partial file at the destination.

`read_all()` and `fetch()` report `http::errc::buffer_limit_exceeded` if collecting the body would exceed `client_config::reply_limits.max_buffered_body`, which defaults to 8 MiB. With an `error_code` token, `read_all()` can return bytes collected before the error. Use them as a complete body only if the error code indicates success. Because the reader advances during collection, choose streaming before starting a potentially large read.

A second operation on a reader with an operation already pending reports `http::errc::operation_in_progress`. Calling `trailers()` before EOF reports `http::errc::operation_not_permitted`. [HTTP error codes](protocol-api.md#errc)

## Related documentation <a name="related"></a>

- [`riwo::http::basic_client::send`](basic-client.md#client-send)
- [`riwo::http::basic_client::fetch`](basic-client.md#client-fetch)
- [`riwo::http::request`](request.md#request)
- [HTTP buffered and streaming client example](client-example.md)
- [HTTP client file transfer example](client-file-example.md)
