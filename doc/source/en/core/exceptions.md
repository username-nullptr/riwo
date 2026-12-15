Riwo exception classes preserve the corresponding standard exception interface and can attach a source location to a diagnostic.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/cxx/exception.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

Use a formatting constructor to build a message from arguments. Use `loc_throw()` at the failure site to include the file, line and function. A wrapper can accept a `std::source_location` defaulted to `current()` and pass it through so the message identifies the wrapper’s caller.

### Example {#example}

```cpp
void validate_port(int port)
{
	if( port < 1 or port > 65535 )
		riwo::out_of_range::loc_throw("Port outside 1..65535");
}
```

## Errors and lifetime {#errors}

The message-only `loc_throw()` functions always throw. The system and filesystem forms test the supplied error code first. Catch the Riwo class for an exact match or its standard base to share a handler.

## Declarations {#declarations}

### `riwo::with_location` {#with-location}

{{signature:riwo.core.exceptions.with-location}}

Returns a string containing the message, source file, line number and function. By default the location is captured at the call site.

### `riwo::runtime_error` {#runtime-error}

{{signature:riwo.core.exceptions.runtime-error}}

Reports a runtime failure. Inherits constructors from `std::runtime_error` and has a defaulted non-throwing destructor.

### `runtime_error(fmt, args...)` {#runtime-error-format}

{{signature:riwo.core.exceptions.runtime-error-format}}

Formats `fmt` and the arguments with `std::format` to construct the exception message.

### `riwo::runtime_error::loc_throw` {#runtime-error-loc-throw}

{{signature:riwo.core.exceptions.runtime-error-loc-throw}}

Throws `riwo::runtime_error` with the message and the provided source location.

### `riwo::invalid_argument` {#invalid-argument}

{{signature:riwo.core.exceptions.invalid-argument}}

Reports an argument that violates a required condition. Inherits constructors from `std::invalid_argument` and has a defaulted non-throwing destructor.

### `invalid_argument(fmt, args...)` {#invalid-argument-format}

{{signature:riwo.core.exceptions.invalid-argument-format}}

Formats `fmt` and the arguments with `std::format` to construct the exception message.

### `riwo::invalid_argument::loc_throw` {#invalid-argument-loc-throw}

{{signature:riwo.core.exceptions.invalid-argument-loc-throw}}

Throws `riwo::invalid_argument` with the message and the provided source location.

### `riwo::logic_error` {#logic-error}

{{signature:riwo.core.exceptions.logic-error}}

Reports a violation of a program invariant. Inherits constructors from `std::logic_error` and has a defaulted non-throwing destructor.

### `logic_error(fmt, args...)` {#logic-error-format}

{{signature:riwo.core.exceptions.logic-error-format}}

Formats `fmt` and the arguments with `std::format` to construct the exception message.

### `riwo::logic_error::loc_throw` {#logic-error-loc-throw}

{{signature:riwo.core.exceptions.logic-error-loc-throw}}

Throws `riwo::logic_error` with the message and the provided source location.

### `riwo::length_error` {#length-error}

{{signature:riwo.core.exceptions.length-error}}

Reports a request exceeding a supported size. Inherits constructors from `std::length_error` and has a defaulted non-throwing destructor.

### `length_error(fmt, args...)` {#length-error-format}

{{signature:riwo.core.exceptions.length-error-format}}

Formats `fmt` and the arguments with `std::format` to construct the exception message.

### `riwo::length_error::loc_throw` {#length-error-loc-throw}

{{signature:riwo.core.exceptions.length-error-loc-throw}}

Throws `riwo::length_error` with the message and the provided source location.

### `riwo::out_of_range` {#out-of-range}

{{signature:riwo.core.exceptions.out-of-range}}

Reports an index or value outside its permitted range. Inherits constructors from `std::out_of_range` and has a defaulted non-throwing destructor.

### `out_of_range(fmt, args...)` {#out-of-range-format}

{{signature:riwo.core.exceptions.out-of-range-format}}

Formats `fmt` and the arguments with `std::format` to construct the exception message.

### `riwo::out_of_range::loc_throw` {#out-of-range-loc-throw}

{{signature:riwo.core.exceptions.out-of-range-loc-throw}}

Throws `riwo::out_of_range` with the message and the provided source location.

### `riwo::system_error` {#system-error}

{{signature:riwo.core.exceptions.system-error}}

Carries a system error code and message. The `loc_throw` overloads return normally for a clear code. Inherits constructors from `std::system_error` and has a defaulted non-throwing destructor.

### `system_error(ec, fmt, args...)` {#system-format}

{{signature:riwo.core.exceptions.system-format}}

Preserves `ec` and formats the additional message.

### `system_error(value, category, fmt, args...)` {#system-category-format}

{{signature:riwo.core.exceptions.system-category-format}}

Combines an integer and an error category with a formatted message.

### `system_error::loc_throw(ec, loc)` {#system-location}

{{signature:riwo.core.exceptions.system-location}}

Throws `riwo::system_error` for a nonzero error code, with the source file, line, and function in the message.

### `system_error::loc_throw(ec, msg, loc)` {#system-message}

{{signature:riwo.core.exceptions.system-message}}

Adds a caller-supplied message to the source location when throwing for a nonzero error code.

### `riwo::filesystem_error` {#filesystem-error}

{{signature:riwo.core.exceptions.filesystem-error}}

Carries a file-system error code and up to two paths. The `loc_throw` overloads return normally for a clear code. Inherits constructors from `std::filesystem::filesystem_error` and has a defaulted non-throwing destructor.

### `filesystem_error::loc_throw(msg, ec, loc)` {#filesystem-location}

{{signature:riwo.core.exceptions.filesystem-location}}

Throws a filesystem exception for a nonzero code with the supplied message and source location.

### `filesystem_error::loc_throw(msg, path, ec, loc)` {#filesystem-path}

{{signature:riwo.core.exceptions.filesystem-path}}

On error includes the affected path in `path1()`.

### `filesystem_error::loc_throw(msg, path1, path2, ec, loc)` {#filesystem-paths}

{{signature:riwo.core.exceptions.filesystem-paths}}

On error preserves both paths for operations such as a rename. Read them using `path1()` and `path2()`.

## See also {#related}

- {{page:api.core.error-code-adapter}}
- {{page:api.core.result-types}}
- {{page:api.core.async-expected}}
