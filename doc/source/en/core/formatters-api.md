`<riwo/core/formatters.h>` provides formatting adapters used through `std::format` or `std::format_to`. Find the specialization for the type being formatted below.

## Header and CMake {#header-and-cmake}

Include the relevant header `<riwo/core/formatters.h>`, `<riwo/core/cxx/formatter.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

Use `{}` as the portable form within this set of adapters. An adapter can delegate to another formatter, for example the unsigned integer formatter for enums or the string formatter for paths, and inherit the delegated formatter's supported presentation options. Adapters based on `no_parse_formatter` skip input up to the closing brace and format with a fixed presentation.

The expected adapters select the value or error at format time. Their parse implementations default to the error formatter before a value has been inspected, so type-specific format specifications should not be relied on for both alternatives. The listed compile-time conditions identify which optional standard type adapters are declared.

### Example {#example}

Format empty and populated optionals, then format a filesystem path through the same entry point.

```cpp
#include <riwo/core/formatters.h>
void check() {
	auto empty = std::format("{}", std::optional<int>{});
	auto filled = std::format("{}", std::optional<int>{42});
	auto path = std::format("{}", std::filesystem::path("report.txt"));
}
```

## Errors and boundary cases {#errors}

Template instantiation still requires the delegated formatter and its operations to support the type and character form. The current `riwo::expected<void, E>` specialization has a success branch that returns a string instead of a format output iterator. Use an explicit success/error branch when formatting this type.

## Declarations {#declarations}

### `riwo::no_parse_formatter` {#formatters-no-parse-formatter}

{{signature:riwo.core.formatters.no-parse-formatter}}

Provides an inherited parser for adapters with fixed output syntax.

### `riwo::no_parse_formatter::parse` {#formatters-parse}

{{signature:riwo.core.formatters.parse}}

Returns an iterator at the closing brace, or the end of the supplied parse range.

### `riwo::concepts::formatter` {#formatters-formatter}

{{signature:riwo.core.formatters.formatter}}

Tests whether a nonempty pack satisfies the stated `std::format` expression per argument for `CharT`. Successful instantiation depends on the library's formatter support.

### `riwo::concepts::any_formatter` {#formatters-any-formatter}

{{signature:riwo.core.formatters.any-formatter}}

Combines the format-expression checks across the five character types.

### `std::formatter<Enum, CharT>` {#formatters-enum}

{{signature:riwo.core.formatters.enum}}

Formats `static_cast<uint32_t>(value)` with the unsigned integer formatter. The integer formatter parses the presentation.

### `std::formatter<T*, CharT>` {#formatters-pointer}

{{signature:riwo.core.formatters.pointer}}

Formats the address with the `void*` formatter. The implementation casts to `void*`, so this works for pointer types that support that conversion.

### `std::formatter<std::thread::id, CharT>` {#formatters-thread-id}

{{signature:riwo.core.formatters.thread-id}}

Uses the thread ID's implementation-specific representation as `uint64_t` and delegates to its integer formatter. Compile condition `!defined(_MSC_VER) || !_HAS_CXX23`.

### `std::formatter<std::optional<T>, CharT>` {#formatters-optional}

{{signature:riwo.core.formatters.optional}}

Delegates the contained value to its formatter, or emits `optional(null)` for an empty optional.

### `std::formatter<riwo::optional<T>, CharT>` {#formatters-riwo-optional}

{{signature:riwo.core.formatters.riwo-optional}}

Formats the contained value through its formatter. An empty optional emits `optional(null)`.

### `std::formatter<riwo::unexpected<E>, CharT>` {#formatters-unexpected}

{{signature:riwo.core.formatters.unexpected}}

Formats the stored error using the formatter for `E`, including delegation of format-specification parsing.

### `std::formatter<riwo::expected<T, E>, CharT>` {#formatters-riwo-expected}

{{signature:riwo.core.formatters.riwo-expected}}

Delegates to the contained value or error formatter. The branch is selected during `format()`.

### `std::formatter<riwo::expected<void, E>, CharT>` {#formatters-riwo-expected-void}

{{signature:riwo.core.formatters.riwo-expected-void}}

The implementation intends `OK` on success and error formatting otherwise. The success branch currently has the wrong return type for a standard formatter output iterator.

### `std::formatter<std::expected<T, E>, CharT>` {#formatters-expected}

{{signature:riwo.core.formatters.expected}}

Delegates to the contained value or error formatter when declared in the selected C++23 mode. Compile condition `RIWO_STD_CXX >= 23`.

### `std::formatter<std::atomic<T>, CharT>` {#formatters-atomic}

{{signature:riwo.core.formatters.atomic}}

Loads the atomic value once with the default load ordering and delegates both formatting and parsing to the formatter for `T`.

### `std::formatter<riwo::error_code, CharT>` {#formatters-error-code}

{{signature:riwo.core.formatters.error-code}}

Emits the error message followed by its numeric value in parentheses. It uses the inherited fixed-syntax parser.

### `std::formatter<asio::ip::basic_endpoint<Protocol>, CharT>` {#formatters-endpoint}

{{signature:riwo.core.formatters.endpoint}}

Emits the address string followed by a colon and port. This display form also uses the literal separator for IPv6 addresses.

### `std::formatter<asio::ip::address, CharT>` {#formatters-address}

{{signature:riwo.core.formatters.address}}

Converts the address to text and delegates to a string formatter.

### `std::formatter<std::pair<First, Second>, CharT>` {#formatters-pair}

{{signature:riwo.core.formatters.pair}}

Formats both members in the fixed form `'first'-'second'`. The members must be individually formattable.

### `std::formatter<std::shared_ptr<T>, CharT>` {#formatters-shared-ptr}

{{signature:riwo.core.formatters.shared-ptr}}

Emits a type name and pointer address separated by a colon. The implementation does not dereference the pointer.

### `std::formatter<std::filesystem::path, CharT>` {#formatters-path}

{{signature:riwo.core.formatters.path}}

Uses `path.string<CharT>()` and the corresponding string formatter.

### `std::formatter<std::vector<std::byte>, CharT>` {#formatters-bytes}

{{signature:riwo.core.formatters.bytes}}

Emits a comma-separated `0x` hexadecimal list, or `empty[std::vector<std::byte>]` for an empty vector.

## Related documentation {#related}

- {{page:module.core}}
- {{page:api.core.values-and-parameters}}
