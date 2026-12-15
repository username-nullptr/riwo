Core re-exports Asio's mutable buffer view, adds a const buffer wrapper, and provides `riwo::buffer()` as a forwarding helper. These types describe memory ranges and do not own the storage they reference.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/asio/buffer.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations {#declarations}

```cpp
std::string body = "hello";
auto bytes = riwo::buffer(body);
riwo::const_buffer read_only(body);
```

`bytes` and `read_only` refer to `body` storage. Keep `body` alive and do not resize it while an asynchronous operation uses either view.

## Buffer lifetime {#behavior}

Buffer objects copy pointer-and-size metadata. They do not extend the lifetime of strings, arrays, or other storage passed to them. For asynchronous reads and writes, keep the storage alive and stable until completion. Use a writable buffer only for storage that the operation may modify.

### Buffer types {#buffer-types}

#### `mutable_buffer` {#mutable-buffer}

{{signature:riwo.core.asio.mutable-buffer}}

An alias for `asio::mutable_buffer`. The view can be passed to APIs that write into caller-provided storage; keep the storage alive until the operation finishes.

#### `const_buffer` {#const-buffer}

{{signature:riwo.core.asio.const-buffer}}

A read-only buffer view derived from `asio::const_buffer`. Its convenience constructors accept Asio buffers, a mutable buffer, a null-terminated string, `std::string`, and `std::string_view`.

### Construct and assign a const buffer {#const-buffer-constructors}

#### `Inherited Asio constructors` {#const-buffer-inherited-constructors}

{{signature:riwo.core.asio.const-buffer-inherited-constructors}}

Makes the constructors of `asio::const_buffer` available on `riwo::const_buffer`, including pointer-and-size construction.

#### `Copy constructor` {#const-buffer-copy-constructor}

{{signature:riwo.core.asio.const-buffer-copy-constructor}}

Copies the pointer-and-size view. It does not copy the referenced bytes.

#### `Copy assignment` {#const-buffer-copy-assignment}

{{signature:riwo.core.asio.const-buffer-copy-assignment}}

Copies the pointer-and-size view from another `const_buffer`.

#### `Construct from asio::const_buffer` {#const-buffer-from-asio}

{{signature:riwo.core.asio.const-buffer-from-asio}}

Copies the Asio buffer's data pointer and size into the wrapper.

#### `Construct from mutable_buffer` {#const-buffer-from-mutable}

{{signature:riwo.core.asio.const-buffer-from-mutable}}

Creates a read-only view over the same memory range as the mutable buffer.

#### `Construct from a null-terminated string` {#const-buffer-from-c-string}

{{signature:riwo.core.asio.const-buffer-from-c-string}}

Uses `strlen` to determine the view length. The input must be null-terminated and remain valid while the buffer is used.

#### `Construct from std::string` {#const-buffer-from-string}

{{signature:riwo.core.asio.const-buffer-from-string}}

Uses the string's data and size. The string is not copied and must remain alive while the buffer is used.

#### `Construct from std::string_view` {#const-buffer-from-string-view}

{{signature:riwo.core.asio.const-buffer-from-string-view}}

Uses the view's data and size. The underlying storage must outlive every operation that uses the buffer.

#### `Assign from mutable_buffer` {#const-buffer-assign-mutable}

{{signature:riwo.core.asio.const-buffer-assign-mutable}}

Replaces this view with a read-only view over the mutable buffer's memory range.

### Create buffers and obtain executors {#buffer-helpers}

#### `buffer(args...)` {#buffer}

{{signature:riwo.core.asio.buffer}}

Forwards its arguments to `asio::buffer`. A `nullptr` first argument is handled specially and produces a zero-length buffer.

#### `get_executor_helper(exec)` {#get-executor-helper}

{{signature:riwo.core.asio.get-executor-helper}}

Returns the argument itself when it is an executor. For a scheduler or execution object, returns its `get_executor()` result.

## Errors and constraints {#errors}

Creating a view does not validate that its pointer refers to a live range of the stated size. A null pointer represents an empty range only where the constructor or helper explicitly permits it. Passing an expired view to an I/O operation can cause invalid memory access.

## Related {#related}

- {{page:api.core.operation-tokens}}
- {{page:api.http.body}}
