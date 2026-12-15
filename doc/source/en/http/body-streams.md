## Header and CMake {#header-and-cmake}

Include the SDK header appropriate to the interface.

- `<riwo/http/body/reader.h>`
- `<riwo/http/body/source.h>`
- `<riwo/http/body/writer.h>`
- `<riwo/http/body/pipe.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior {#behavior}

An exchange exposes shared reader or writer state through a facade. Read until the result reports `eof`, or call `discard()` to reach the next message boundary. Call `finish()` after writing the last chunk. Protocol adapters can call `detach()` on the facade during transfer of its shared state.

## Declarations {#declarations}

### `body_read_result` {#members-body-read-result}

#### `riwo::http::body_read_result::bytes` {#runtime-body-reader-body-read-result-bytes}

{{signature:riwo.http.runtime.body-reader.body-read-result-bytes}}

Count of bytes produced by this read. A zero count does not by itself mean EOF.

#### `riwo::http::body_read_result::eof` {#runtime-body-reader-body-read-result-eof}

{{signature:riwo.http.runtime.body-reader.body-read-result-eof}}

True once the incoming message body has been consumed.

### `basic_body_reader` {#members-basic-body-reader}

#### `riwo::http::basic_body_reader::executor_type` {#runtime-body-reader-basic-body-reader-executor-type}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_body_reader::executor_t` {#runtime-body-reader-basic-body-reader-executor-t}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_body_reader::reader_state_ptr` {#runtime-body-reader-basic-body-reader-reader-state-ptr}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-reader-state-ptr}}

Shared ownership alias for `std::shared_ptr<detail::body_reader_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_body_reader::basic_body_reader` {#runtime-body-reader-basic-body-reader}

{{signature:riwo.http.runtime.body-reader.basic-body-reader}}

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_body_reader::basic_body_reader` {#runtime-body-reader-basic-body-reader-2}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-2}}

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_body_reader::basic_body_reader` {#runtime-body-reader-basic-body-reader-3}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-3}}

Attaches to the supplied shared protocol state for reading.

#### `riwo::http::basic_body_reader::basic_body_reader` {#runtime-body-reader-basic-body-reader-4}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-4}}

Attaches to the supplied shared protocol state for reading.

#### `riwo::http::basic_body_reader::~basic_body_reader` {#runtime-body-reader-basic-body-reader-destroy-basic-body-reader}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-destroy-basic-body-reader}}

Requests cancellation when attached reader state has not finished. Detach first when transferring that state to another adapter.

#### `riwo::http::basic_body_reader::cancel` {#runtime-body-reader-basic-body-reader-cancel}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-cancel}}

Requests cancellation of the currently attached body state.

#### `riwo::http::basic_body_reader::detach` {#runtime-body-reader-basic-body-reader-detach}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-detach}}

Releases the facade's shared-state association without cancelling it. Stop using the detached facade for I/O.

#### `riwo::http::basic_body_reader::get_executor` {#runtime-body-reader-basic-body-reader-get-executor}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-get-executor}}

Returns the executor associated with this object.

#### `riwo::http::basic_body_reader::is_finished` {#runtime-body-reader-basic-body-reader-is-finished}

{{signature:riwo.http.runtime.body-reader.basic-body-reader-is-finished}}

Returns whether the attached state reached the end of the body. This accessor requires an attached state.

### Concept constraints {#members-concept-constraints}

#### `riwo::http::concepts::body_source_model_p` {#runtime-body-source-concepts-body-source-model-p}

{{signature:riwo.http.runtime.body-source.concepts-body-source-model-p}}

Applies body_source_model after removing cv/ref qualifiers.

#### `riwo::http::concepts::finalizable_body_source_model` {#runtime-body-source-concepts-finalizable-body-source-model}

{{signature:riwo.http.runtime.body-source.concepts-finalizable-body-source-model}}

Requires synchronous and callback forms of finish, so a source can report deferred errors.

#### `riwo::http::concepts::finalizable_body_source_model_p` {#runtime-body-source-concepts-finalizable-body-source-model-p}

{{signature:riwo.http.runtime.body-source.concepts-finalizable-body-source-model-p}}

Applies finalizable_body_source_model after removing cv/ref qualifiers.

### `basic_body_writer` {#members-basic-body-writer}

#### `riwo::http::basic_body_writer::executor_type` {#runtime-body-writer-basic-body-writer-executor-type}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-executor-type}}

Names the executor type used by this interface.

#### `riwo::http::basic_body_writer::executor_t` {#runtime-body-writer-basic-body-writer-executor-t}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-executor-t}}

Aliases executor_type.

#### `riwo::http::basic_body_writer::writer_state_ptr` {#runtime-body-writer-basic-body-writer-writer-state-ptr}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-writer-state-ptr}}

Shared ownership alias for `std::shared_ptr<detail::body_writer_state>`. Retaining it keeps the referenced object alive.

#### `riwo::http::basic_body_writer::basic_body_writer` {#runtime-body-writer-basic-body-writer}

{{signature:riwo.http.runtime.body-writer.basic-body-writer}}

Initializes the object with the default Riwo executor when compatible.

#### `riwo::http::basic_body_writer::basic_body_writer` {#runtime-body-writer-basic-body-writer-2}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-2}}

Initializes the object with the supplied compatible executor.

#### `riwo::http::basic_body_writer::basic_body_writer` {#runtime-body-writer-basic-body-writer-3}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-3}}

Attaches to the supplied shared protocol state for writing.

#### `riwo::http::basic_body_writer::basic_body_writer` {#runtime-body-writer-basic-body-writer-4}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-4}}

Attaches to the supplied shared protocol state for writing.

#### `riwo::http::basic_body_writer::~basic_body_writer` {#runtime-body-writer-basic-body-writer-destroy-basic-body-writer}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-destroy-basic-body-writer}}

Requests cancellation when the attached writer has not ended. Call finish() explicitly to complete the message framing before destruction.

#### `riwo::http::basic_body_writer::cancel` {#runtime-body-writer-basic-body-writer-cancel}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-cancel}}

Requests cancellation of the currently attached body state.

#### `riwo::http::basic_body_writer::detach` {#runtime-body-writer-basic-body-writer-detach}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-detach}}

Releases the facade's shared-state association without cancelling it. Stop using the detached facade for I/O.

#### `riwo::http::basic_body_writer::get_executor` {#runtime-body-writer-basic-body-writer-get-executor}

{{signature:riwo.http.runtime.body-writer.basic-body-writer-get-executor}}

Returns the executor associated with this object.

## Errors and lifetimes {#errors}

A read reports `bytes` and `eof` independently. Check the completion error even if the read transferred bytes. `cancel()` requests interruption of active state. `detach()` releases the facade's association without requesting cancellation.

## Related pages {#related}

- {{page:api.http.body}}
- {{page:api.http.server}}
- {{page:api.http.client}}
- {{page:http.example.server}}
