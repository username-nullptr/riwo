The `riwo::strtls` functions cover text adaptation, numeric conversion, inspection and edits. Their type constraints recognize supported character types, string objects, views and in some cases single characters.

## Header and CMake <a name="header-and-cmake"></a>

Include the relevant header `<riwo/core/string_tools.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

`as_string()` forwards an existing standard string with its value category. Other forms produce an owning string. `as_view()` borrows character storage and forwards an existing standard string view. Keep the source alive while the result is in use.

Numeric parsers trim the input and return an optional result. The fixed-width integer forms check their result width. Some integer parsers accept an entirely parsed floating representation and convert it to the integer result. Boolean text is recognized case-insensitively. The numeric parsing templates call narrow or wide standard library conversions. Use `char` or a supported wide overload for parsing; the text concept alone does not ensure a standard numeric conversion for the input character type.

`to_lower()`, `to_upper()` and case-insensitive comparisons operate on ASCII code points. Character predicates such as `is_alpha()` and `is_alnum()` use C character classification. `trimmed()` removes boundary code units in the numeric range 1 through 32. These operations do not perform Unicode normalization.

### Example <a name="example"></a>

Parse a trimmed integer, render a hexadecimal value with uppercase digits and fold an ASCII label to lowercase.

```cpp
#include <riwo/core/string_tools.h>
void check() {
	auto number = riwo::strtls::to_int32(" 42 ");
	auto hex = riwo::strtls::to_string(42, 16, true);
	auto label = riwo::strtls::to_lower("LABEL");
}
```

## Errors and boundary cases <a name="errors"></a>

Integer formatting rejects bases outside 2 through 36. Parsing may return an empty optional. For text replacement use a non-empty match, and leave `step` enabled when the replacement may contain the match. The implementation can repeatedly revisit the same match otherwise. Path helpers work lexically and do not access the filesystem.

## Declarations <a name="declarations"></a>

### `RIWO_WCHAR` <a name="tools-riwo-wchar"></a>

<!-- signature:riwo.core.tools.riwo-wchar -->

Prefixes the supplied literal for wchar_t.

### `RIWO_CHAR8` <a name="tools-riwo-char8"></a>

<!-- signature:riwo.core.tools.riwo-char8 -->

Prefixes the supplied literal for char8_t.

### `RIWO_CHAR16` <a name="tools-riwo-char16"></a>

<!-- signature:riwo.core.tools.riwo-char16 -->

Prefixes the supplied literal for char16_t.

### `RIWO_CHAR32` <a name="tools-riwo-char32"></a>

<!-- signature:riwo.core.tools.riwo-char32 -->

Prefixes the supplied literal for char32_t.

### `string_literal` <a name="tools-string-literal"></a>

<!-- signature:riwo.core.tools.string-literal -->

Selects the literal prefix for the named character type at compile time.

### `l_str` <a name="tools-l-str"></a>

<!-- signature:riwo.core.tools.l-str -->

Short form of string_literal for selecting the literal character type.

### `riwo::strtls::get_char` <a name="tools-get-char"></a>

<!-- signature:riwo.core.tools.get-char -->

The primary lookup template. For supported text, use get_char_t to name the character type.

### `riwo::strtls::get_char_t` <a name="tools-get-char-t"></a>

<!-- signature:riwo.core.tools.get-char-t -->

Extracts the character type associated with a supported character, string or view type after qualifier normalization.

### `riwo::strtls::to_string (format)` <a name="tools-integer-format"></a>

<!-- signature:riwo.core.tools.integer-format -->

Formats an integer in base 2 through 36, with a minus sign for negative values. `uppercase` selects the alphabet for digits above nine.

### `riwo::strtls::to_string (format)` <a name="tools-floating-format"></a>

<!-- signature:riwo.core.tools.floating-format -->

Formats a floating-point value with a basic output string stream and its default format settings.

### `riwo::strtls::as_string` <a name="tools-as-string"></a>

<!-- signature:riwo.core.tools.as-string -->

Forwards an existing standard string, preserving reference and value category. Constructs an owning string for a view, pointer, array or single character.

### `riwo::strtls::as_view` <a name="tools-as-view"></a>

<!-- signature:riwo.core.tools.as-view -->

Forwards an existing standard string view or constructs a view over the input. Keep the referenced bytes or character alive.

### `riwo::strtls::is_alpha` <a name="tools-is-alpha"></a>

<!-- signature:riwo.core.tools.is-alpha -->

Checks that every code unit passes the C alphabetic predicate. Empty strings satisfy the all-character check.

### `riwo::strtls::is_digit` <a name="tools-is-digit"></a>

<!-- signature:riwo.core.tools.is-digit -->

Checks that every code unit passes the C digit predicate. Empty strings satisfy the all-character check.

### `riwo::strtls::is_rlnum` <a name="tools-is-rlnum"></a>

<!-- signature:riwo.core.tools.is-rlnum -->

Recognizes an optional sign followed by a digit, then digits and at most one decimal point. The check excludes exponent syntax and leading whitespace.

### `riwo::strtls::is_alnum` <a name="tools-is-alnum"></a>

<!-- signature:riwo.core.tools.is-alnum -->

Checks that every code unit passes the C alphanumeric predicate. Empty strings satisfy the all-character check.

### `riwo::strtls::is_ascii` <a name="tools-is-ascii"></a>

<!-- signature:riwo.core.tools.is-ascii -->

Checks that each code unit has an unsigned value no greater than `0x7F`.

### `riwo::strtls::to_int8` <a name="tools-to-int8"></a>

<!-- signature:riwo.core.tools.to-int8 -->

Parses a int8_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint8` <a name="tools-to-uint8"></a>

<!-- signature:riwo.core.tools.to-uint8 -->

Parses a uint8_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_int16` <a name="tools-to-int16"></a>

<!-- signature:riwo.core.tools.to-int16 -->

Parses a int16_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint16` <a name="tools-to-uint16"></a>

<!-- signature:riwo.core.tools.to-uint16 -->

Parses a uint16_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_int32` <a name="tools-to-int32"></a>

<!-- signature:riwo.core.tools.to-int32 -->

Parses a int32_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint32` <a name="tools-to-uint32"></a>

<!-- signature:riwo.core.tools.to-uint32 -->

Parses a uint32_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_int64` <a name="tools-to-int64"></a>

<!-- signature:riwo.core.tools.to-int64 -->

Parses a int64_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_uint64` <a name="tools-to-uint64"></a>

<!-- signature:riwo.core.tools.to-uint64 -->

Parses a uint64_t result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_float` <a name="tools-to-float"></a>

<!-- signature:riwo.core.tools.to-float -->

Parses a float result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_double` <a name="tools-to-double"></a>

<!-- signature:riwo.core.tools.to-double -->

Parses a double result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_ldouble` <a name="tools-to-ldouble"></a>

<!-- signature:riwo.core.tools.to-ldouble -->

Parses a long double result. Returns an empty optional if the conversion fails.

### `riwo::strtls::to_bool` <a name="tools-to-bool"></a>

<!-- signature:riwo.core.tools.to-bool -->

For a single character, zero and `'0'` map to false. String input recognizes boolean words or converts a parsed numeric value to zero/nonzero. A failed conversion returns an empty optional.

### `riwo::strtls::to_arith (integral)` <a name="tools-arith-integral"></a>

<!-- signature:riwo.core.tools.arith-integral -->

Parses an integral or enum result with the selected base. The enum branch parses `int` before casting to the enum type; it does not validate named enumerators.

### `riwo::strtls::to_arith (float)` <a name="tools-arith-float"></a>

<!-- signature:riwo.core.tools.arith-float -->

Parses a floating result of type `T` and returns an optional value.

### `riwo::strtls::to_lower` <a name="tools-to-lower"></a>

<!-- signature:riwo.core.tools.to-lower -->

Maps ASCII uppercase letters to lowercase. The character overload behavior returns one code unit; a string input produces an owning string.

### `riwo::strtls::to_upper` <a name="tools-to-upper"></a>

<!-- signature:riwo.core.tools.to-upper -->

Maps ASCII lowercase letters to uppercase. Other code units pass through.

### `riwo::strtls::ascii_equal` <a name="tools-ascii-equal"></a>

<!-- signature:riwo.core.tools.ascii-equal -->

Compares equally long text of the same character type. `cs = false` folds ASCII case.

### `riwo::strtls::ascii_inequal` <a name="tools-ascii-inequal"></a>

<!-- signature:riwo.core.tools.ascii-inequal -->

Returns the negation of `ascii_equal()` using the same case setting.

### `riwo::strtls::replace` <a name="tools-replace"></a>

<!-- signature:riwo.core.tools.replace -->

Returns the string after replacing occurrences of `find`. With `step = true`, the next search starts after the inserted segment.

### `riwo::strtls::replace (count)` <a name="tools-replace-count"></a>

<!-- signature:riwo.core.tools.replace-count -->

Performs the same replacement and writes the number of successful replacements to `count`.

### `riwo::strtls::trimmed` <a name="tools-trimmed"></a>

<!-- signature:riwo.core.tools.trimmed -->

Returns an owning string with boundary code units in the range 1 through 32 removed.

### `riwo::strtls::remove` <a name="tools-remove"></a>

<!-- signature:riwo.core.tools.remove -->

Returns a copy with occurrences of `find` replaced by empty text. The implementation reads `data()` and `size()` from its input, so use a string object or view.

### `riwo::strtls::file_name` <a name="tools-file-name"></a>

<!-- signature:riwo.core.tools.file-name -->

Returns the text after the last slash, or after the last backslash when no slash appears. Without a separator it returns the input text.

### `riwo::strtls::file_path` <a name="tools-file-path"></a>

<!-- signature:riwo.core.tools.file-path -->

Returns the path prefix including its separator, or `./` when no separator appears. Slash takes precedence over backslash in the lexical split.

## Related documentation <a name="related"></a>

- [Core Module](../modules/core-index.md)
- [Text values and parameter containers](values-and-parameters-api.md)
