Bridge a coroutine that returns `sys_expected` to an operation with a completion token, or start a callback-based I/O operation.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/async_expected.h>
#include <cstdint>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

Choose `initiate_expected` when the caller expects an error code and a value. Choose `initiate_preserved_expected` to keep the expected object available to a future or coroutine. `capture_async_argument` borrows lvalues, so use an owned value if the operation may outlive its input.

### Example {#example}

```cpp
std::array<std::uint8_t, 3> source{1, 2, 3};
auto bytes = riwo::copy_buffer_data<std::vector<std::uint8_t>>(source);
auto captured = riwo::capture_async_argument(std::move(bytes));
auto &stored = riwo::unwrap_async_argument(captured);
```

## Errors and lifetime {#errors}

Check the completion error before reading a value. The timed operation requests cancellation of the losing branch and may have to wait for its completion. Keep borrowed arguments and the execution context alive through completion.

## Declarations {#declarations}

### `riwo::is_array_buffer` {#is-array-buffer}

{{signature:riwo.core.async-expected.is-array-buffer}}

Recognizes a `std::array` of trivially copyable elements with neither const nor volatile qualification.

### `riwo::is_array_buffer_v` {#is-array-buffer-v}

{{signature:riwo.core.async-expected.is-array-buffer-v}}

Reads the compile-time `is_array_buffer<T>::value` result.

### `riwo::is_vector_buffer` {#is-vector-buffer}

{{signature:riwo.core.async-expected.is-vector-buffer}}

Recognizes `std::vector<T>` when `T` is trivially copyable and mutable `data()` returns `T*`. This excludes `std::vector<bool>`.

### `riwo::is_vector_buffer_v` {#is-vector-buffer-v}

{{signature:riwo.core.async-expected.is-vector-buffer-v}}

Reads the compile-time `is_vector_buffer<T>::value` result.

### `riwo::is_string_buffer` {#is-string-buffer}

{{signature:riwo.core.async-expected.is-string-buffer}}

Recognizes `std::basic_string` with a supported character type, including custom traits and allocators.

### `riwo::is_string_buffer_v` {#is-string-buffer-v}

{{signature:riwo.core.async-expected.is-string-buffer-v}}

Reads the compile-time `is_string_buffer<T>::value` result.

### `riwo::is_buffer` {#is-buffer}

{{signature:riwo.core.async-expected.is-buffer}}

Accepts any of the recognized array, vector, and string buffer types.

### `riwo::is_buffer_v` {#is-buffer-v}

{{signature:riwo.core.async-expected.is-buffer-v}}

Reads the compile-time `is_buffer<T>::value` result.

### `riwo::copy_buffer_data` {#copy-buffer-data}

{{signature:riwo.core.async-expected.copy-buffer-data}}

Returns a resizable destination buffer. For identical types it forwards the source, allowing a move. Otherwise it copies raw bytes and rounds the destination element count up to fit. An array may be the source only.

### `riwo::expected_value_or_throw` {#value-or-throw}

{{signature:riwo.core.async-expected.value-or-throw}}

Moves out a successful value. A failed result passes its normalized error code to `system_error::loc_throw()`.

### `riwo::expected_value_or_error` {#value-or-error}

{{signature:riwo.core.async-expected.value-or-error}}

On success clears `error` and moves the value out. On failure writes the normalized error and returns a value-initialized `Value`. Check `error` before using that result.

### `riwo::capture_async_argument` {#capture-async-argument}

{{signature:riwo.core.async-expected.capture-async-argument}}

Stores an lvalue as a reference wrapper. An rvalue initializes an owned object of the unqualified type.

### `riwo::unwrap_async_argument` {#unwrap-async-argument}

{{signature:riwo.core.async-expected.unwrap-async-argument}}

Returns a reference to the wrapped target or to the stored argument itself. The returned reference borrows that storage.

### `riwo::exception_error` {#exception-error}

{{signature:riwo.core.async-expected.exception-error}}

A null exception pointer yields success. A system exception preserves its normalized code, `bad_alloc` maps to `not_enough_memory`, and other exceptions map to `io_error`.

### `riwo::post_completion` {#post-completion}

{{signature:riwo.core.async-expected.post-completion}}

Invokes the completion through its associated immediate executor, falling back to `exec`. The associated allocator and forwarded arguments travel with the handler. Execution may be inline.

### `riwo::initiate_expected` {#initiate-expected}

{{signature:riwo.core.async-expected.initiate-expected}}

Runs the factory returning an awaitable system result. The completion signature is `void(error_code, Value)`. On failure the second argument is `Value{}`.

### `riwo::initiate_preserved_expected` {#initiate-preserved-expected}

{{signature:riwo.core.async-expected.initiate-preserved-expected}}

Delivers a `sys_expected<Value>` even on failure. For a recognized `redirect_error` token, the operation also supplies that error through the leading error-code channel.

### `riwo::initiate_expected_void` {#initiate-expected-void}

{{signature:riwo.core.async-expected.initiate-expected-void}}

Adapts a factory producing an awaitable `sys_expected<void>` to `void(error_code)`.

### `riwo::initiate_io` {#initiate-io}

{{signature:riwo.core.async-expected.initiate-io}}

Starts an operation with an error code and a value. A positive `redirect_time` duration enables the timed path. Zero or negative durations take the direct path.

### `riwo::initiate_timed_io` {#initiate-timed-io}

{{signature:riwo.core.async-expected.initiate-timed-io}}

Starts an operation with an explicit timeout and stores a callable fallback that can supply a `Value` if launch fails. The timeout is converted to nanoseconds.

### `riwo::initiate_io_void` {#initiate-io-void}

{{signature:riwo.core.async-expected.initiate-io-void}}

Starts an error-only I/O operation. A positive `redirect_time` duration enables the timer, with no value argument in the completion.

### `riwo::concepts::array_buffer` {#array-buffer}

{{signature:riwo.core.async-expected.array-buffer}}

Recognizes a `std::array` of trivially copyable elements with neither const nor volatile qualification.

### `riwo::concepts::vector_buffer` {#vector-buffer}

{{signature:riwo.core.async-expected.vector-buffer}}

Recognizes `std::vector<T>` when `T` is trivially copyable and mutable `data()` returns `T*`. This excludes `std::vector<bool>`.

### `riwo::concepts::string_buffer` {#string-buffer}

{{signature:riwo.core.async-expected.string-buffer}}

Recognizes `std::basic_string` with a supported character type, including custom traits and allocators.

### `riwo::concepts::buffer` {#buffer}

{{signature:riwo.core.async-expected.buffer}}

Accepts any of the recognized array, vector, and string buffer types.

## See also {#related}

- {{page:api.core.as-expected}}
- {{page:api.core.operation-tokens}}
- {{page:api.core.result-types}}
- {{page:api.core.buffers}}
