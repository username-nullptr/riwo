Core re-exports Asio's mutable buffer view, adds a const buffer wrapper, and provides `riwo::buffer()` as a forwarding helper. These types describe memory ranges and do not own the storage they reference.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/asio/buffer.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations <a name="declarations"></a>

```cpp
std::string body = "hello";
auto bytes = riwo::buffer(body);
riwo::const_buffer read_only(body);
```

`bytes` and `read_only` refer to `body` storage. Keep `body` alive and do not resize it while an asynchronous operation uses either view.

## Buffer lifetime <a name="behavior"></a>

Buffer objects copy pointer-and-size metadata. They do not extend the lifetime of strings, arrays, or other storage passed to them. For asynchronous reads and writes, keep the storage alive and stable until completion. Use a writable buffer only for storage that the operation may modify.

### Buffer types <a name="buffer-types"></a>

#### `mutable_buffer` <a name="mutable-buffer"></a>

<!-- signature:riwo.core.asio.mutable-buffer -->

An alias for `asio::mutable_buffer`. The view can be passed to APIs that write into caller-provided storage; keep the storage alive until the operation finishes.

#### `const_buffer` <a name="const-buffer"></a>

<!-- signature:riwo.core.asio.const-buffer -->

A read-only buffer view derived from `asio::const_buffer`. Its convenience constructors accept Asio buffers, a mutable buffer, a null-terminated string, `std::string`, and `std::string_view`.

### Construct and assign a const buffer <a name="const-buffer-constructors"></a>

#### `Inherited Asio constructors` <a name="const-buffer-inherited-constructors"></a>

<!-- signature:riwo.core.asio.const-buffer-inherited-constructors -->

Makes the constructors of `asio::const_buffer` available on `riwo::const_buffer`, including pointer-and-size construction.

#### `Copy constructor` <a name="const-buffer-copy-constructor"></a>

<!-- signature:riwo.core.asio.const-buffer-copy-constructor -->

Copies the pointer-and-size view. It does not copy the referenced bytes.

#### `Copy assignment` <a name="const-buffer-copy-assignment"></a>

<!-- signature:riwo.core.asio.const-buffer-copy-assignment -->

Copies the pointer-and-size view from another `const_buffer`.

#### `Construct from asio::const_buffer` <a name="const-buffer-from-asio"></a>

<!-- signature:riwo.core.asio.const-buffer-from-asio -->

Copies the Asio buffer's data pointer and size into the wrapper.

#### `Construct from mutable_buffer` <a name="const-buffer-from-mutable"></a>

<!-- signature:riwo.core.asio.const-buffer-from-mutable -->

Creates a read-only view over the same memory range as the mutable buffer.

#### `Construct from a null-terminated string` <a name="const-buffer-from-c-string"></a>

<!-- signature:riwo.core.asio.const-buffer-from-c-string -->

Uses `strlen` to determine the view length. The input must be null-terminated and remain valid while the buffer is used.

#### `Construct from std::string` <a name="const-buffer-from-string"></a>

<!-- signature:riwo.core.asio.const-buffer-from-string -->

Uses the string's data and size. The string is not copied and must remain alive while the buffer is used.

#### `Construct from std::string_view` <a name="const-buffer-from-string-view"></a>

<!-- signature:riwo.core.asio.const-buffer-from-string-view -->

Uses the view's data and size. The underlying storage must outlive every operation that uses the buffer.

#### `Assign from mutable_buffer` <a name="const-buffer-assign-mutable"></a>

<!-- signature:riwo.core.asio.const-buffer-assign-mutable -->

Replaces this view with a read-only view over the mutable buffer's memory range.

### Create buffers and obtain executors <a name="buffer-helpers"></a>

#### `buffer(args...)` <a name="buffer"></a>

<!-- signature:riwo.core.asio.buffer -->

Forwards its arguments to `asio::buffer`. A `nullptr` first argument is handled specially and produces a zero-length buffer.

#### `get_executor_helper(exec)` <a name="get-executor-helper"></a>

<!-- signature:riwo.core.asio.get-executor-helper -->

Returns the argument itself when it is an executor. For a scheduler or execution object, returns its `get_executor()` result.

## Errors and constraints <a name="errors"></a>

Creating a view does not validate that its pointer refers to a live range of the stated size. A null pointer represents an empty range only where the constructor or helper explicitly permits it. Passing an expired view to an I/O operation can cause invalid memory access.

## Related <a name="related"></a>

- [Completion tokens and adapters](operation-tokens-api.md)
- [HTTP body readers, writers, sources and sinks](../http/body-api.md)
