## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/body/file_handle.h>`
- `<riwo/http/body/file_source.h>`
- `<riwo/http/body/file_sink.h>`
- `<riwo/http/body/memory.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

Use an owning source for a replayable upload. A path or moved stream belongs to the adapter. A borrowed stream or `FILE*` still belongs to the caller, who must leave it open and avoid changing its position during transfer. A sink created from a path opens the file when prepared. Query `random_access()` before writing at an explicit offset.

## Declarations <a name="declarations"></a>

### Concept constraints <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::input_file_stream` <a name="runtime-body-file-handle-concepts-input-file-stream"></a>

<!-- signature:riwo.http.runtime.body-file-handle.concepts-input-file-stream -->

Accepts ifstream and fstream after removing cv/ref qualifiers.

#### `riwo::http::concepts::output_file_stream` <a name="runtime-body-file-handle-concepts-output-file-stream"></a>

<!-- signature:riwo.http.runtime.body-file-handle.concepts-output-file-stream -->

Accepts ofstream and fstream after removing cv/ref qualifiers.

#### `riwo::http::concepts::body_sink_model` <a name="runtime-body-file-sink-concepts-body-sink-model"></a>

<!-- signature:riwo.http.runtime.body-file-sink.concepts-body-sink-model -->

Requires synchronous and callback forms of write and finish, plus noexcept cancel.

#### `riwo::http::concepts::body_sink_model_p` <a name="runtime-body-file-sink-concepts-body-sink-model-p"></a>

<!-- signature:riwo.http.runtime.body-file-sink.concepts-body-sink-model-p -->

Applies body_sink_model after removing cv/ref qualifiers.

### `borrowed_file_ref` <a name="members-borrowed-file-ref"></a>

#### `riwo::http::borrowed_file_ref` <a name="runtime-body-file-handle-borrowed-file-ref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref -->

Move-only reference to an open C++ file stream. It never closes the stream.

#### `riwo::http::borrowed_file_ref::borrowed_file_ref` <a name="runtime-body-file-handle-borrowed-file-ref-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-2 -->

Stores the supplied non-owning stream or pointer. The original owner must keep it usable.

#### `riwo::http::borrowed_file_ref::borrowed_file_ref` <a name="runtime-body-file-handle-borrowed-file-ref-3"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-3 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::borrowed_file_ref::operator =` <a name="runtime-body-file-handle-borrowed-file-ref-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::borrowed_file_ref::get` <a name="runtime-body-file-handle-borrowed-file-ref-get"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-get -->

Returns the held pointer, which can be null. This access does not transfer ownership.

#### `riwo::http::borrowed_file_ref::operator*` <a name="runtime-body-file-handle-borrowed-file-ref-operator-deref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-operator-deref -->

Returns the stored pointer, with the same semantics as get().

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::borrowed_file` <a name="runtime-body-file-handle-borrowed-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file -->

Wraps the supplied stream or FILE pointer without taking ownership. It must remain open while the wrapper is used.

#### `riwo::http::owned_file` <a name="runtime-body-file-handle-owned-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-file -->

Takes ownership of FILE. The wrapper closes it unless release() transfers the pointer back.

#### `riwo::http::borrowed_file` <a name="runtime-body-file-handle-borrowed-file-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-2 -->

Wraps the supplied stream or FILE pointer without taking ownership. It must remain open while the wrapper is used.

### `owned_c_file` <a name="members-owned-c-file"></a>

#### `riwo::http::owned_c_file` <a name="runtime-body-file-handle-owned-c-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file -->

Move-only owner of a C file handle. Destruction closes any retained non-null FILE pointer.

#### `riwo::http::owned_c_file::owned_c_file` <a name="runtime-body-file-handle-owned-c-file-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-2 -->

Takes ownership of the supplied FILE pointer. The default null pointer represents no file.

#### `riwo::http::owned_c_file::~owned_c_file` <a name="runtime-body-file-handle-owned-c-file-destroy-owned-c-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-destroy-owned-c-file -->

Releases resources held by the owned_c_file object according to its ownership contract.

#### `riwo::http::owned_c_file::owned_c_file` <a name="runtime-body-file-handle-owned-c-file-3"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-3 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::owned_c_file::operator =` <a name="runtime-body-file-handle-owned-c-file-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::owned_c_file::get` <a name="runtime-body-file-handle-owned-c-file-get"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-get -->

Returns the held pointer, which can be null. This access does not transfer ownership.

#### `riwo::http::owned_c_file::release` <a name="runtime-body-file-handle-owned-c-file-release"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-release -->

Returns the owned FILE pointer and clears this wrapper. The caller now owns the handle.

#### `riwo::http::owned_c_file::operator*` <a name="runtime-body-file-handle-owned-c-file-operator-deref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-operator-deref -->

Returns the stored pointer, with the same semantics as get().

### `borrowed_c_file` <a name="members-borrowed-c-file"></a>

#### `riwo::http::borrowed_c_file` <a name="runtime-body-file-handle-borrowed-c-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file -->

Move-only reference to a C file handle. The caller remains responsible for fclose().

#### `riwo::http::borrowed_c_file::borrowed_c_file` <a name="runtime-body-file-handle-borrowed-c-file-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-2 -->

Stores the supplied non-owning stream or pointer. The original owner must keep it usable.

#### `riwo::http::borrowed_c_file::borrowed_c_file` <a name="runtime-body-file-handle-borrowed-c-file-3"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-3 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::borrowed_c_file::operator =` <a name="runtime-body-file-handle-borrowed-c-file-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::borrowed_c_file::get` <a name="runtime-body-file-handle-borrowed-c-file-get"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-get -->

Returns the held pointer, which can be null. This access does not transfer ownership.

#### `riwo::http::borrowed_c_file::operator*` <a name="runtime-body-file-handle-borrowed-c-file-operator-deref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-operator-deref -->

Returns the stored pointer, with the same semantics as get().

### `file_sink` <a name="members-file-sink"></a>

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink -->

Moves the open C++ file stream into the adapter. The adapter owns its file resource.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-2 -->

Moves the open C++ file stream into the adapter. The adapter owns its file resource.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-3"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-3 -->

Borrows the supplied C++ stream. Keep it open and avoid using it independently while this adapter is transferring data.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-4"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-4 -->

Borrows the supplied C++ stream. Keep it open and avoid using it independently while this adapter is transferring data.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-5"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-5 -->

Takes ownership of the C file handle by moving the wrapper into the adapter.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-6"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-6 -->

Borrows the C file handle without taking ownership. Its lifetime and position remain the caller's responsibility.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-7"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-7 -->

Constructs a sink for the destination path. The backend opens the file during preparation or first I/O.

#### `riwo::http::file_sink::~file_sink` <a name="runtime-body-file-sink-file-sink-destroy-file-sink"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-destroy-file-sink -->

Releases owned sink resources. Use finish() before destruction to observe flush or close errors.

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-8"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-8 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_sink::operator =` <a name="runtime-body-file-sink-file-sink-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_sink::prepare` <a name="runtime-body-file-sink-file-sink-prepare"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-prepare -->

Prepares the destination, opening a path-backed sink if required. Reports cancellation or invalid sink state through `error_code`.

#### `riwo::http::file_sink::random_access` <a name="runtime-body-file-sink-file-sink-random-access"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-random-access -->

Indicates whether the underlying sink supports explicit-offset writes.

#### `riwo::http::file_sink::write` <a name="runtime-body-file-sink-file-sink-write"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write -->

Writes from the supplied buffer at the current position. The count can be smaller on failure; inspect the returned error. Completion is delivered to the supplied handler.

#### `riwo::http::file_sink::write` <a name="runtime-body-file-sink-file-sink-write-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write-2 -->

Writes from the supplied buffer at the current position. The count can be smaller on failure; inspect the returned error.

#### `riwo::http::file_sink::write_at` <a name="runtime-body-file-sink-file-sink-write-at"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write-at -->

Writes at the given byte offset. Check random_access() before calling. Completion is delivered to the supplied handler.

#### `riwo::http::file_sink::write_at` <a name="runtime-body-file-sink-file-sink-write-at-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write-at-2 -->

Writes at the given byte offset. Check random_access() before calling.

#### `riwo::http::file_sink::finish` <a name="runtime-body-file-sink-file-sink-finish"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-finish -->

Finalizes output and reports any flush or close failure. Completed sinks reject further writes.

#### `riwo::http::file_sink::finish` <a name="runtime-body-file-sink-file-sink-finish-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-finish-2 -->

Finalizes output and reports any flush or close failure. Completed sinks reject further writes. Completion is delivered to the supplied handler.

#### `riwo::http::file_sink::cancel` <a name="runtime-body-file-sink-file-sink-cancel"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-cancel -->

Marks this sink cancelled. Subsequent writes and finish report operation_aborted.

### `file_span` <a name="members-file-span"></a>

#### `riwo::http::file_span::offset` <a name="runtime-body-file-source-file-span-offset"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-span-offset -->

Starting byte offset of the selected file interval relative to the adapter's captured starting position.

#### `riwo::http::file_span::length` <a name="runtime-body-file-source-file-span-length"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-span-length -->

Length in bytes of the selected interval. Zero selects no bytes.

### `file_body_source` <a name="members-file-body-source"></a>

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source -->

Moves the open C++ file stream into the adapter. The adapter owns its file resource.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-2"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-2 -->

Moves the open C++ file stream into the adapter. The adapter owns its file resource.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-3"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-3 -->

Borrows the supplied C++ stream. Keep it open and avoid using it independently while this adapter is transferring data.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-4"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-4 -->

Borrows the supplied C++ stream. Keep it open and avoid using it independently while this adapter is transferring data.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-5"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-5 -->

Takes ownership of the C file handle by moving the wrapper into the adapter.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-6"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-6 -->

Borrows the C file handle without taking ownership. Its lifetime and position remain the caller's responsibility.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-7"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-7 -->

Constructs a source for the path and limits it to the optional file span.

#### `riwo::http::file_body_source::~file_body_source` <a name="runtime-body-file-source-file-body-source-destroy-file-body-source"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-destroy-file-body-source -->

Releases owned file resources. Use finish() before destruction to observe deferred file errors.

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-8"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-8 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_body_source::operator =` <a name="runtime-body-file-source-file-body-source-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::file_body_source::read_some` <a name="runtime-body-file-source-file-body-source-read-some"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-read-some -->

Reads into the supplied buffer within the active file span. Inspect EOF and any file error before interpreting the count. Completion is delivered to the supplied handler.

#### `riwo::http::file_body_source::read_some` <a name="runtime-body-file-source-file-body-source-read-some-2"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-read-some-2 -->

Reads into the supplied buffer within the active file span. Inspect EOF and any file error before interpreting the count.

#### `riwo::http::file_body_source::rewind` <a name="runtime-body-file-source-file-body-source-rewind"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-rewind -->

Attempts to reset the read position for replay. The completion handler receives any seek or state error.

#### `riwo::http::file_body_source::finish` <a name="runtime-body-file-source-file-body-source-finish"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-finish -->

Finalizes the file backend and reports a deferred error if present.

#### `riwo::http::file_body_source::finish` <a name="runtime-body-file-source-file-body-source-finish-2"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-finish-2 -->

Finalizes the file backend and reports a deferred error if present. Completion is delivered to the supplied handler.

#### `riwo::http::file_body_source::cancel` <a name="runtime-body-file-source-file-body-source-cancel"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-cancel -->

Marks the source cancelled. Check the read or finalization error before using transferred bytes.

#### `riwo::http::file_body_source::size` <a name="runtime-body-file-source-file-body-source-size"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-size -->

Returns the known span length when available. An empty optional means the length is unknown.

#### `riwo::http::file_body_source::replayable` <a name="runtime-body-file-source-file-body-source-replayable"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-replayable -->

Indicates whether this backend can rewind for another transfer.

### `memory_body_source` <a name="members-memory-body-source"></a>

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source -->

Moves the supplied vector into the source.

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-2"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-2 -->

Copies the bytes. The caller may release the original buffer after construction.

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-3"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-3 -->

Initializes the memory_body_source object in its default state.

#### `riwo::http::memory_body_source::~memory_body_source` <a name="runtime-body-memory-memory-body-source-destroy-memory-body-source"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-destroy-memory-body-source -->

Releases resources held by the memory_body_source object according to its ownership contract.

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-4"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-4 -->

Copies the supplied object and its state.

#### `riwo::http::memory_body_source::operator =` <a name="runtime-body-memory-memory-body-source-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-operator-assign -->

Copies the other object's state into this object.

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-5"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-5 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::memory_body_source::operator =` <a name="runtime-body-memory-memory-body-source-operator-assign-2"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-operator-assign-2 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::memory_body_source::read_some` <a name="runtime-body-memory-memory-body-source-read-some"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-read-some -->

Copies unread bytes into the supplied buffer. At the end a nonempty read reports EOF, and a cancelled read reports operation_aborted. Completion is delivered to the supplied handler.

#### `riwo::http::memory_body_source::read_some` <a name="runtime-body-memory-memory-body-source-read-some-2"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-read-some-2 -->

Copies unread bytes into the supplied buffer. At the end a nonempty read reports EOF, and a cancelled read reports operation_aborted.

#### `riwo::http::memory_body_source::rewind` <a name="runtime-body-memory-memory-body-source-rewind"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-rewind -->

Resets the read position to zero, clears cancellation and completes the callback successfully.

#### `riwo::http::memory_body_source::cancel` <a name="runtime-body-memory-memory-body-source-cancel"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-cancel -->

Marks future reads aborted until rewind() is called.

#### `riwo::http::memory_body_source::size` <a name="runtime-body-memory-memory-body-source-size"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-size -->

Returns the exact count of stored bytes, including bytes already read.

#### `riwo::http::memory_body_source::replayable` <a name="runtime-body-memory-memory-body-source-replayable"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-replayable -->

Always true. The source owns its bytes and can reset the read offset.

## Errors and lifetimes <a name="errors"></a>

Synchronous I/O returns counts through the return value and failures through error_code. Asynchronous handlers receive the error and a count, or only an error for finalization. Keep buffers valid until completion, and call `finish()` where available to observe deferred file errors.

## Related pages <a name="related"></a>

- [HTTP body readers, writers, sources and sinks](body-api.md)
- [HTTP client file transfer example](client-file-example.md)
