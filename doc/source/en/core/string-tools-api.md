The `riwo::strtls` functions cover text adaptation, numeric conversion, inspection and edits. Their type constraints recognize supported character types, string objects, views and in some cases single characters.

## Header and CMake {#header-and-cmake}

Include the relevant header `<riwo/core/string_tools.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

`as_string()` forwards an existing standard string with its value category. Other forms produce an owning string. `as_view()` borrows character storage and forwards an existing standard string view. Keep the source alive while the result is in use.

Numeric parsers trim the input and return an optional result. The fixed-width integer forms check their result width. Some integer parsers accept an entirely parsed floating representation and convert it to the integer result. Boolean text is recognized case-insensitively. The numeric parsing templates call narrow or wide standard library conversions. Use `char` or a supported wide overload for parsing; the text concept alone does not ensure a standard numeric conversion for the input character type.

`to_lower()`, `to_upper()` and case-insensitive comparisons operate on ASCII code points. Character predicates such as `is_alpha()` and `is_alnum()` use C character classification. `trimmed()` removes boundary code units in the numeric range 1 through 32. These operations do not perform Unicode normalization.

### Example {#example}

Parse a trimmed integer, render a hexadecimal value with uppercase digits and fold an ASCII label to lowercase.

```cpp
#include <riwo/core/string_tools.h>
void check() {
	auto number = riwo::strtls::to_int32(" 42 ");
	auto hex = riwo::strtls::to_string(42, 16, true);
	auto label = riwo::strtls::to_lower("LABEL");
}
```

## Errors and boundary cases {#errors}

Integer formatting rejects bases outside 2 through 36. Parsing may return an empty optional. For text replacement use a non-empty match, and leave `step` enabled when the replacement may contain the match. The implementation can repeatedly revisit the same match otherwise. Path helpers work lexically and do not access the filesystem.

## Declarations {#declarations}

### `RIWO_WCHAR` {#tools-riwo-wchar}

{{signature:riwo.core.tools.riwo-wchar}}

Prefixes the supplied literal for wchar_t.

### `RIWO_CHAR8` {#tools-riwo-char8}

{{signature:riwo.core.tools.riwo-char8}}

Prefixes the supplied literal for char8_t.

### `RIWO_CHAR16` {#tools-riwo-char16}

{{signature:riwo.core.tools.riwo-char16}}

Prefixes the supplied literal for char16_t.

### `RIWO_CHAR32` {#tools-riwo-char32}

{{signature:riwo.core.tools.riwo-char32}}

Prefixes the supplied literal for char32_t.

### `string_literal` {#tools-string-literal}

{{signature:riwo.core.tools.string-literal}}

Selects the literal prefix for the named character type at compile time.

### `l_str` {#tools-l-str}

{{signature:riwo.core.tools.l-str}}

Short form of string_literal for selecting the literal character type.

### `riwo::strtls::get_char` {#tools-get-char}

{{signature:riwo.core.tools.get-char}}

The primary lookup template. For supported text, use get_char_t to name the character type.

### `riwo::strtls::get_char_t` {#tools-get-char-t}

{{signature:riwo.core.tools.get-char-t}}

Extracts the character type associated with a supported character, string or view type after qualifier normalization.

### `riwo::strtls::to_string (format)` {#tools-integer-format}

{{signature:riwo.core.tools.integer-format}}

Formats an integer in base 2 through 36, with a minus sign for negative values. `uppercase` selects the alphabet for digits above nine.

### `riwo::strtls::to_string (format)` {#tools-floating-format}

{{signature:riwo.core.tools.floating-format}}

Formats a floating-point value with a basic output string stream and its default format settings.

### `riwo::strtls::as_string` {#tools-as-string}

{{signature:riwo.core.tools.as-string}}

Forwards an existing standard string, preserving reference and value category. Constructs an owning string for a view, pointer, array or single character.

### `riwo::strtls::as_view` {#tools-as-view}

{{signature:riwo.core.tools.as-view}}

Forwards an existing standard string view or constructs a view over the input. Keep the referenced bytes or character alive.

### `riwo::strtls::is_alpha` {#tools-is-alpha}

{{signature:riwo.core.tools.is-alpha}}

Checks that every code unit passes the C alphabetic predicate. Empty strings satisfy the all-character check.

### `riwo::strtls::is_digit` {#tools-is-digit}

{{signature:riwo.core.tools.is-digit}}

Checks that every code unit passes the C digit predicate. Empty strings satisfy the all-character check.

### `riwo::strtls::is_rlnum` {#tools-is-rlnum}

{{signature:riwo.core.tools.is-rlnum}}

Recognizes an optional sign followed by a digit, then digits and at most one decimal point. The check excludes exponent syntax and leading whitespace.

### `riwo::strtls::is_alnum` {#tools-is-alnum}

{{signature:riwo.core.tools.is-alnum}}

Checks that every code unit passes the C alphanumeric predicate. Empty strings satisfy the all-character check.

### `riwo::strtls::is_ascii` {#tools-is-ascii}

{{signature:riwo.core.tools.is-ascii}}

Checks that each code unit has an unsigned value no greater than `0x7F`.

### `riwo::strtls::to_int8` {#tools-to-int8}

{{signature:riwo.core.tools.to-int8}}

Parses a int8_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint8` {#tools-to-uint8}

{{signature:riwo.core.tools.to-uint8}}

Parses a uint8_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_int16` {#tools-to-int16}

{{signature:riwo.core.tools.to-int16}}

Parses a int16_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint16` {#tools-to-uint16}

{{signature:riwo.core.tools.to-uint16}}

Parses a uint16_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_int32` {#tools-to-int32}

{{signature:riwo.core.tools.to-int32}}

Parses a int32_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint32` {#tools-to-uint32}

{{signature:riwo.core.tools.to-uint32}}

Parses a uint32_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_int64` {#tools-to-int64}

{{signature:riwo.core.tools.to-int64}}

Parses a int64_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint64` {#tools-to-uint64}

{{signature:riwo.core.tools.to-uint64}}

Parses a uint64_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_float` {#tools-to-float}

{{signature:riwo.core.tools.to-float}}

Parses a float result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_double` {#tools-to-double}

{{signature:riwo.core.tools.to-double}}

Parses a double result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_ldouble` {#tools-to-ldouble}

{{signature:riwo.core.tools.to-ldouble}}

Parses a long double result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_bool` {#tools-to-bool}

{{signature:riwo.core.tools.to-bool}}

For a single character, zero and `'0'` map to false. String input recognizes boolean words or converts a parsed numeric value to zero/nonzero. A failed conversion returns an empty optional.

### `riwo::strtls::to_arith (integral)` {#tools-arith-integral}

{{signature:riwo.core.tools.arith-integral}}

Parses an integral or enum result with the selected base. The enum branch parses `int` before casting to the enum type; it does not validate named enumerators.

### `riwo::strtls::to_arith (float)` {#tools-arith-float}

{{signature:riwo.core.tools.arith-float}}

Parses a floating result of type `T` and returns an optional value.

### `riwo::strtls::to_lower` {#tools-to-lower}

{{signature:riwo.core.tools.to-lower}}

Maps ASCII uppercase letters to lowercase. The character overload behavior returns one code unit; a string input produces an owning string.

### `riwo::strtls::to_upper` {#tools-to-upper}

{{signature:riwo.core.tools.to-upper}}

Maps ASCII lowercase letters to uppercase. Other code units pass through.

### `riwo::strtls::ascii_equal` {#tools-ascii-equal}

{{signature:riwo.core.tools.ascii-equal}}

Compares equally long text of the same character type. `cs = false` folds ASCII case.

### `riwo::strtls::ascii_inequal` {#tools-ascii-inequal}

{{signature:riwo.core.tools.ascii-inequal}}

Returns the negation of `ascii_equal()` using the same case setting.

### `riwo::strtls::replace` {#tools-replace}

{{signature:riwo.core.tools.replace}}

Returns the string after replacing occurrences of `find`. With `step = true`, the next search starts after the inserted segment.

### `riwo::strtls::replace (count)` {#tools-replace-count}

{{signature:riwo.core.tools.replace-count}}

Performs the same replacement and writes the number of successful replacements to `count`.

### `riwo::strtls::trimmed` {#tools-trimmed}

{{signature:riwo.core.tools.trimmed}}

Returns an owning string with boundary code units in the range 1 through 32 removed.

### `riwo::strtls::remove` {#tools-remove}

{{signature:riwo.core.tools.remove}}

Returns a copy with occurrences of `find` replaced by empty text. The implementation reads `data()` and `size()` from its input, so use a string object or view.

### `riwo::strtls::file_name` {#tools-file-name}

{{signature:riwo.core.tools.file-name}}

Returns the text after the last slash, or after the last backslash when no slash appears. Without a separator it returns the input text.

### `riwo::strtls::file_path` {#tools-file-path}

{{signature:riwo.core.tools.file-path}}

Returns the path prefix including its separator, or `./` when no separator appears. Slash takes precedence over backslash in the lexical split.

## Related documentation {#related}

- {{page:module.core}}
- {{page:api.core.values-and-parameters}}
