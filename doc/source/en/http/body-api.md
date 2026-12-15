## Overview <a name="overview"></a>

HTTP bodies are streamed through reader, writer, source, and sink objects. These interfaces let an application forward or persist large bodies without collecting the whole payload in memory.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/body/reader.h>`, `<riwo/http/body/writer.h>`, or `<riwo/http/body/source.h>` for the corresponding API. File adapters are declared by `<riwo/http/body/file.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

## Declarations <a name="declarations"></a>

The following entries document the public reader, writer, source, and sink declarations.

## Body readers <a name="readers"></a>

### `riwo::http::basic_body_reader` <a name="body-reader"></a>

<!-- signature:riwo.http.body-reader -->

The reader consumes the incoming message body. It is non-copyable and non-movable, and its facade refers to shared reader state. Use `read_some()` to fill a caller-owned mutable buffer. The result reports the number of bytes produced and whether the body reached EOF. A successful read may return zero bytes with `eof == false`, so continue until EOF. A zero-capacity buffer does not make progress.

### `basic_body_reader::read_some()` <a name="reader-read-some"></a>

<!-- signature:riwo.http.body-reader.read-some -->

The buffer must remain writable until asynchronous completion. The completion result is `body_read_result`; check `error_code` before using it.

### `body_read_result` <a name="body-read-result"></a>

<!-- signature:riwo.http.body-read-result -->

`bytes` is the number of bytes produced in the supplied buffer. `eof` becomes true when the complete message body has been consumed.

### `basic_body_reader::discard()` <a name="reader-discard"></a>

<!-- signature:riwo.http.body-reader.discard -->

Consumes the unread body and trailers without retaining the payload. Use this when an application rejects or ignores a request body but needs the session to reach a reusable message boundary. Cancellation or a transport error completes the operation with an error.

### `basic_body_reader::trailers()` <a name="reader-trailers"></a>

<!-- signature:riwo.http.body-reader.trailers -->

Waits until the message body is consumed and returns its trailing header fields. Call it after reading or discarding the body. A trailer field declared by `body_spec::streaming()` may still be absent from the received message.

### `body_reader` <a name="body-reader-alias"></a>

<!-- signature:riwo.http.body-reader.alias -->

The default-executor specialization of `basic_body_reader`.

## Body writers <a name="writers"></a>

### `riwo::http::basic_body_writer` <a name="body-writer"></a>

<!-- signature:riwo.http.body-writer -->

The writer sends a streaming request or response body. It is a non-copyable, non-movable facade over shared writer state. Call `write()` zero or more times, then call `finish()` once to finish the body and optionally send trailers. Each write borrows its buffer until its completion handler runs. Detached completion tokens copy the input because no completion lifetime barrier is available.

### `basic_body_writer::write()` <a name="writer-write"></a>

<!-- signature:riwo.http.body-writer.write -->

Returns the number of accepted bytes when the write completes. A transport failure, cancellation, or completed writer reports an error. Do not reuse or release the buffer before asynchronous completion.

### `basic_body_writer::finish()` <a name="writer-finish"></a>

<!-- signature:riwo.http.body-writer.finish -->

Ends the message body and can attach trailing fields. Trailers must be compatible with the declared `body_spec`. A second finish or a write after finishing reports an operation error.

### `body_writer` <a name="body-writer-alias"></a>

<!-- signature:riwo.http.body-writer.alias -->

The default-executor specialization of `basic_body_writer`.

## Sources and sinks <a name="sources"></a>

### Body source model <a name="source-model"></a>

<!-- signature:riwo.http.body-source-model -->

A body source provides `size()`, `replayable()`, `read_some()`, `rewind()`, and `cancel()`. `size()` returns an empty optional when the length is unknown. A retry or redirect that resends a body requires a replayable source that can rewind successfully. File sources may also expose `finish()` so they can report deferred I/O errors after their final read.

### `memory_body_source` <a name="memory-source"></a>

<!-- signature:riwo.http.memory-body-source -->

Owns the bytes when constructed from a vector or buffer. It is replayable and reports the exact size. `rewind()` resets its read position. The source copies data from the input buffer, so the caller may release that input after construction.

### `file_body_source` <a name="file-source"></a>

<!-- signature:riwo.http.file-body-source -->

Reads from a path, C++ file stream, or C `FILE*`. Path and owned-file forms retain their own file resource. `borrowed_file()` forms refer to the supplied stream or `FILE*`, which must outlive the source. Check the final operation result because file errors may surface while reading or finishing.

### `file_span` <a name="file-span"></a>

<!-- signature:riwo.http.file-span -->

Sets the starting byte offset and maximum length for a file source. It is passed by value through `optional<file_span>` and does not own the file.

### `file_sink` <a name="file-sink"></a>

<!-- signature:riwo.http.file-sink -->

Writes body bytes to a path, stream, or C file. The path form opens the destination when prepared. A borrowed stream must outlive the sink. `write_at()` is available only when `random_access()` is true. Call `finish()` to report delayed output errors and `cancel()` to stop the operation.

### `pipe()` <a name="pipe"></a>

<!-- signature:riwo.http.body-pipe -->

Copies bytes from a body reader into a body sink and finishes the sink when the reader reaches EOF. The result is the total byte count. Errors from either side complete the operation with an error; cancellation is forwarded to the active read or write.

## Errors and lifetimes <a name="errors"></a>

Read and write operations report transport, file, and cancellation errors through their completion token. Keep borrowed buffers and borrowed file objects alive until the associated operation completes. `cancel()` stops I/O, while `detach()` releases a facade without cancelling shared state and is intended for ownership transfer by protocol adapters.

## Related pages <a name="related"></a>

- [HTTP requests and replies](client-api.md)
- [HTTP request handlers and responses](server-api.md)
- [HTTP client file transfer example](client-file-example.md)
- [HTTP server file example](server-file-example.md)
