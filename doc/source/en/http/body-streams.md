## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/body/reader.h>`
- `<riwo/http/body/source.h>`
- `<riwo/http/body/writer.h>`
- `<riwo/http/body/pipe.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

An exchange exposes shared reader or writer state through a facade. Read until the result reports `eof`, or call `discard()` to reach the next message boundary. Call `finish()` after writing the last chunk. Protocol adapters can call `detach()` on the facade during transfer of its shared state.

## Declarations <a name="declarations"></a>

### `body_read_result` <a name="members-body-read-result"></a>

#### `riwo::http::body_read_result::bytes` <a name="runtime-body-reader-body-read-result-bytes"></a>

<!-- signature:riwo.http.runtime.body-reader.body-read-result-bytes -->

Count of bytes produced by this read. A zero count does not by itself mean EOF.

#### `riwo::http::body_read_result::eof` <a name="runtime-body-reader-body-read-result-eof"></a>

<!-- signature:riwo.http.runtime.body-reader.body-read-result-eof -->

True once the incoming message body has been consumed.

### `basic_body_reader` <a name="members-basic-body-reader"></a>

#### `riwo::http::basic_body_reader::executor_type` <a name="runtime-body-reader-basic-body-reader-executor-type"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_body_reader::executor_t` <a name="runtime-body-reader-basic-body-reader-executor-t"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_body_reader::reader_state_ptr` <a name="runtime-body-reader-basic-body-reader-reader-state-ptr"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-reader-state-ptr -->

Shared ownership alias for `std::shared_ptr<detail::body_reader_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader -->

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader-2"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-2 -->

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader-3"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-3 -->

Attaches to the supplied shared protocol state for reading.

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader-4"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-4 -->

Attaches to the supplied shared protocol state for reading.

#### `riwo::http::basic_body_reader::~basic_body_reader` <a name="runtime-body-reader-basic-body-reader-destroy-basic-body-reader"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-destroy-basic-body-reader -->

Requests cancellation when attached reader state has not finished. Detach first when transferring that state to another adapter.

#### `riwo::http::basic_body_reader::cancel` <a name="runtime-body-reader-basic-body-reader-cancel"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-cancel -->

Requests cancellation of the currently attached body state.

#### `riwo::http::basic_body_reader::detach` <a name="runtime-body-reader-basic-body-reader-detach"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-detach -->

Releases the facade's shared-state association without cancelling it. Stop using the detached facade for I/O.

#### `riwo::http::basic_body_reader::get_executor` <a name="runtime-body-reader-basic-body-reader-get-executor"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-get-executor -->

Returns the executor associated with this object.

#### `riwo::http::basic_body_reader::is_finished` <a name="runtime-body-reader-basic-body-reader-is-finished"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-is-finished -->

Returns whether the attached state reached the end of the body. This accessor requires an attached state.

### Concept constraints <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::body_source_model_p` <a name="runtime-body-source-concepts-body-source-model-p"></a>

<!-- signature:riwo.http.runtime.body-source.concepts-body-source-model-p -->

Applies body_source_model after removing cv/ref qualifiers.

#### `riwo::http::concepts::finalizable_body_source_model` <a name="runtime-body-source-concepts-finalizable-body-source-model"></a>

<!-- signature:riwo.http.runtime.body-source.concepts-finalizable-body-source-model -->

Requires synchronous and callback forms of finish, so a source can report deferred errors.

#### `riwo::http::concepts::finalizable_body_source_model_p` <a name="runtime-body-source-concepts-finalizable-body-source-model-p"></a>

<!-- signature:riwo.http.runtime.body-source.concepts-finalizable-body-source-model-p -->

Applies finalizable_body_source_model after removing cv/ref qualifiers.

### `basic_body_writer` <a name="members-basic-body-writer"></a>

#### `riwo::http::basic_body_writer::executor_type` <a name="runtime-body-writer-basic-body-writer-executor-type"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-executor-type -->

Names the executor type used by this interface.

#### `riwo::http::basic_body_writer::executor_t` <a name="runtime-body-writer-basic-body-writer-executor-t"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-executor-t -->

Aliases executor_type.

#### `riwo::http::basic_body_writer::writer_state_ptr` <a name="runtime-body-writer-basic-body-writer-writer-state-ptr"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-writer-state-ptr -->

Shared ownership alias for `std::shared_ptr<detail::body_writer_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer -->

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer-2"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-2 -->

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer-3"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-3 -->

Attaches to the supplied shared protocol state for writing.

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer-4"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-4 -->

Attaches to the supplied shared protocol state for writing.

#### `riwo::http::basic_body_writer::~basic_body_writer` <a name="runtime-body-writer-basic-body-writer-destroy-basic-body-writer"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-destroy-basic-body-writer -->

Requests cancellation when the attached writer has not ended. Call finish() explicitly to complete the message framing before destruction.

#### `riwo::http::basic_body_writer::cancel` <a name="runtime-body-writer-basic-body-writer-cancel"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-cancel -->

Requests cancellation of the currently attached body state.

#### `riwo::http::basic_body_writer::detach` <a name="runtime-body-writer-basic-body-writer-detach"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-detach -->

Releases the facade's shared-state association without cancelling it. Stop using the detached facade for I/O.

#### `riwo::http::basic_body_writer::get_executor` <a name="runtime-body-writer-basic-body-writer-get-executor"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-get-executor -->

Returns the executor associated with this object.

## Errors and lifetimes <a name="errors"></a>

A read reports `bytes` and `eof` independently. Check the completion error even if the read transferred bytes. `cancel()` requests interruption of active state. `detach()` releases the facade's association without requesting cancellation.

## Related pages <a name="related"></a>

- [HTTP body readers, writers, sources and sinks](body-api.md)
- [HTTP request handlers and responses](server-api.md)
- [HTTP requests and replies](client-api.md)
- [HTTP server example](server-example.md)
