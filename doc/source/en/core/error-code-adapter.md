Use `riwo::adapt_error_code(error)` when synchronous code accepts a `riwo::error_code` or `std::error_code` lvalue, but the operation writes through a `riwo::error_code&`.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/operation/error_code_adapter.h>` for the adapter or `<riwo/core/asio/type_traits.h>` for the error type aliases alone. Link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Keep the caller's error variable alive until the adapter is destroyed. Pass `adapter.get()` to the operation and read the caller's variable after leaving the scope. The adapter writes back on ordinary exit and during stack unwinding.

```cpp
std::error_code error;
{
	auto adapter = riwo::adapt_error_code(error);
	run_operation(adapter.get());
}
if( error )
{
	handle_error(error);
}
```

The application supplies `run_operation` and `handle_error`.

## Errors and lifetime <a name="errors"></a>

`get()` exposes the value the operation reads or writes. The adapter preserves its initial value if the operation leaves it untouched. Synchronize access to the error reference if it can be shared, and keep every use of the reference returned by `get()` inside the adapter's lifetime.

## Declarations <a name="declarations"></a>

### `error_code_adapter` <a name="error-code-adapter"></a>

<!-- signature:riwo.core.operation.error-code-adapter.error-code-adapter -->

Scope-bound bridge from a supported caller-owned error reference to a writable `riwo::error_code`. The adapter cannot be copied or moved.

### `error_code_adapter(Error)` <a name="constructor"></a>

<!-- signature:riwo.core.operation.error-code-adapter.constructor -->

Borrows the supplied lvalue and initializes the writable error from its current value.

### `~error_code_adapter` <a name="destructor"></a>

<!-- signature:riwo.core.operation.error-code-adapter.destructor -->

Writes the adapter's current error back to the borrowed lvalue. For `std::error_code&`, this writes the standard error-code representation.

### `get` <a name="get"></a>

<!-- signature:riwo.core.operation.error-code-adapter.get -->

Returns a writable reference to the adapter's error. The reference is valid until the adapter is destroyed.

### `adapt_error_code` <a name="adapt-error-code"></a>

<!-- signature:riwo.core.operation.error-code-adapter.adapt-error-code -->

Returns an `error_code_adapter<Error&>` borrowing the supplied lvalue. Keep the adapter in scope until the operation has written the error.

### Provider-selected error types <a name="provider-errors"></a>

#### `error_code` <a name="error-code"></a>

Standalone Asio

<!-- signature:riwo.core.error-code -->

Boost.Asio

```cpp
using error_code = boost::system::error_code;
```

Type of the error carried by Riwo completion signatures. It is `std::error_code` with standalone Asio and `boost::system::error_code` with Boost.Asio.


#### `error_category_t` <a name="error-category"></a>

Standalone Asio

<!-- signature:riwo.core.error-category -->

Boost.Asio

```cpp
using error_category_t = boost::system::error_category;
```

Alias for the selected provider's error category base type. Compare categories as part of error-code identity.


#### `system_category()` <a name="system-category"></a>

Standalone Asio

<!-- signature:riwo.core.system-category -->

Boost.Asio

```cpp
using boost::system::system_category;
```

Imports the selected provider's system error category accessor. Keep the provider's category type when passing its result to Riwo.


#### `make_system_error_code(std::errc)` <a name="make-system-error-code"></a>

<!-- signature:riwo.core.make-system-error-code -->

Converts a `std::errc` through `std::make_error_code` to the selected `riwo::error_code` type. The function does not read the current operating-system error.


#### `errc` <a name="errc"></a>

<!-- signature:riwo.core.errc -->

Namespace alias for the configured Asio provider's `asio::error`. For example, use `riwo::errc::operation_aborted` when a documented Riwo operation reports that cancellation result.

## See also <a name="related"></a>

- [Completion tokens and adapters](operation-tokens-api.md)
- [Completion token concepts and traits](operation-token-concepts-api.md)
- [Result and optional value types](result-types-api.md)
