These concepts recognize the five standard character types, character arrays, standard strings, string views, and text values accepted by generic Core APIs.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/cxx/string_concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

`string<T, CharT>` matches standard owning strings, standard string views, mutable or const character pointers and supported character array forms. Standard strings can use custom traits and allocators. `text<T, CharT>` also accepts a single `CharT`. `any_*` forms cover `char`, `wchar_t`, `char8_t`, `char16_t`, and `char32_t`.

Use an `_p` concept for forwarded or reference-qualified input. For example, `string_p` removes the reference and array element const qualification from a string literal type before checking. `is_char_array<CharT, T>` on its own checks the declared element type and supports bounded and unbounded arrays and their lvalue references.

### Example <a name="example"></a>

```cpp
#include <riwo/core/cxx/string_concepts.h>

using literal_t = const char(&)[4];
static_assert(riwo::concepts::string_p<literal_t, char>);
static_assert(riwo::concepts::any_string<std::u8string_view>);
static_assert(riwo::concepts::text<char32_t, char32_t>);
static_assert(not riwo::concepts::string<char32_t, char32_t>);
```

## Errors <a name="errors"></a>

Matching describes the type. The API that reads a pointer or view is responsible for its own requirements on storage lifetime, encoding, and null termination.

## Declarations <a name="declarations"></a>

### `riwo::is_char` <a name="is-char"></a>

<!-- signature:riwo.core.cxx.string.is-char -->

Tests for exactly `char`.

### `riwo::is_char_v` <a name="is-char-v"></a>

<!-- signature:riwo.core.cxx.string.is-char-v -->

Reads the compile-time `value` of `is_char`.

### `riwo::is_wchar` <a name="is-wchar"></a>

<!-- signature:riwo.core.cxx.string.is-wchar -->

Tests for exactly `wchar_t`.

### `riwo::is_wchar_v` <a name="is-wchar-v"></a>

<!-- signature:riwo.core.cxx.string.is-wchar-v -->

Reads the compile-time `value` of `is_wchar`.

### `riwo::is_char8` <a name="is-char8"></a>

<!-- signature:riwo.core.cxx.string.is-char8 -->

Tests for exactly `char8_t`.

### `riwo::is_char8_v` <a name="is-char8-v"></a>

<!-- signature:riwo.core.cxx.string.is-char8-v -->

Reads the compile-time `value` of `is_char8`.

### `riwo::is_char16` <a name="is-char16"></a>

<!-- signature:riwo.core.cxx.string.is-char16 -->

Tests for exactly `char16_t`.

### `riwo::is_char16_v` <a name="is-char16-v"></a>

<!-- signature:riwo.core.cxx.string.is-char16-v -->

Reads the compile-time `value` of `is_char16`.

### `riwo::is_char32` <a name="is-char32"></a>

<!-- signature:riwo.core.cxx.string.is-char32 -->

Tests for exactly `char32_t`.

### `riwo::is_char32_v` <a name="is-char32-v"></a>

<!-- signature:riwo.core.cxx.string.is-char32-v -->

Reads the compile-time `value` of `is_char32`.

### `riwo::is_any_char` <a name="is-any-char"></a>

<!-- signature:riwo.core.cxx.string.is-any-char -->

True for one of the five supported character types.

### `riwo::is_any_char::value` <a name="is-any-char-value"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-value -->

Boolean result of the `is_any_char` check.

### `riwo::is_any_char_v` <a name="is-any-char-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-v -->

Reads the compile-time `value` of `is_any_char`.

### `riwo::concepts::character` <a name="concepts-character"></a>

<!-- signature:riwo.core.cxx.string.concepts-character -->

Accepts `char`, `wchar_t`, `char8_t`, `char16_t` and `char32_t`.

### `riwo::concepts::character_p` <a name="concepts-character-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-character-p -->

Checks `character` after removing cv and reference qualifiers from the checked type.

### `riwo::is_char_array` <a name="is-char-array"></a>

<!-- signature:riwo.core.cxx.string.is-char-array -->

True for bounded or unbounded arrays of `CharT` and lvalue references to those arrays.

### `riwo::is_char_array_v` <a name="is-char-array-v"></a>

<!-- signature:riwo.core.cxx.string.is-char-array-v -->

Reads the compile-time `value` of `is_char_array`.

### `riwo::is_any_char_array` <a name="is-any-char-array"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-array -->

Checks `is_char_array` for any supported character type.

### `riwo::is_any_char_array_v` <a name="is-any-char-array-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-array-v -->

Reads the compile-time `value` of `is_any_char_array`.

### `riwo::is_std_string` <a name="is-std-string"></a>

<!-- signature:riwo.core.cxx.string.is-std-string -->

Recognizes `std::basic_string<CharT, Traits, Allocator>` with matching `CharT`.

### `riwo::is_std_string_v` <a name="is-std-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-std-string-v -->

Reads the compile-time `value` of `is_std_string`.

### `riwo::is_any_std_string` <a name="is-any-std-string"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string -->

Recognizes a standard owning string for any supported character type.

### `riwo::is_any_std_string_v` <a name="is-any-std-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string-v -->

Reads the compile-time `value` of `is_any_std_string`.

### `riwo::is_std_string_view` <a name="is-std-string-view"></a>

<!-- signature:riwo.core.cxx.string.is-std-string-view -->

Recognizes `std::basic_string_view<CharT, Traits>` with matching `CharT`.

### `riwo::is_std_string_view_v` <a name="is-std-string-view-v"></a>

<!-- signature:riwo.core.cxx.string.is-std-string-view-v -->

Reads the compile-time `value` of `is_std_string_view`.

### `riwo::is_any_std_string_view` <a name="is-any-std-string-view"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string-view -->

Recognizes a standard string view for any supported character type.

### `riwo::is_any_std_string_view_v` <a name="is-any-std-string-view-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string-view-v -->

Reads the compile-time `value` of `is_any_std_string_view`.

### `riwo::is_string` <a name="is-string"></a>

<!-- signature:riwo.core.cxx.string.is-string -->

True for a matching standard string, string view, character pointer or character array form.

### `riwo::is_string::value` <a name="is-string-value"></a>

<!-- signature:riwo.core.cxx.string.is-string-value -->

Boolean result of the `is_string` check.

### `riwo::is_string_v` <a name="is-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-string-v -->

Reads the compile-time `value` of `is_string`.

### `riwo::is_any_string` <a name="is-any-string"></a>

<!-- signature:riwo.core.cxx.string.is-any-string -->

Combines `is_string` for all five character types.

### `riwo::is_any_string_v` <a name="is-any-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-string-v -->

Reads the compile-time `value` of `is_any_string`.

### `riwo::is_text` <a name="is-text"></a>

<!-- signature:riwo.core.cxx.string.is-text -->

Accepts the scalar `CharT` and all forms recognized by `is_string<T, CharT>`.

### `riwo::is_text_v` <a name="is-text-v"></a>

<!-- signature:riwo.core.cxx.string.is-text-v -->

Reads the compile-time `value` of `is_text`.

### `riwo::is_any_text` <a name="is-any-text"></a>

<!-- signature:riwo.core.cxx.string.is-any-text -->

Combines `is_text` for all five character types.

### `riwo::is_any_text_v` <a name="is-any-text-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-text-v -->

Reads the compile-time `value` of `is_any_text`.

### `riwo::concepts::string` <a name="concepts-string"></a>

<!-- signature:riwo.core.cxx.string.concepts-string -->

Accepts the forms listed under `is_string<T, CharT>`.

### `riwo::concepts::string_p` <a name="concepts-string-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-string-p -->

Checks `string` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::any_string` <a name="concepts-any-string"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-string -->

Accepts a string form using any supported character type.

### `riwo::concepts::any_string_p` <a name="concepts-any-string-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-string-p -->

Checks `any_string` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::text` <a name="concepts-text"></a>

<!-- signature:riwo.core.cxx.string.concepts-text -->

Accepts a single `CharT` or a matching string form.

### `riwo::concepts::text_p` <a name="concepts-text-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-text-p -->

Checks `text` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::any_text` <a name="concepts-any-text"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-text -->

Accepts a scalar character or a string form using any supported character type.

### `riwo::concepts::any_text_p` <a name="concepts-any-text-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-text-p -->

Checks `any_text` after removing cv and reference qualifiers from the checked type.

## Related <a name="related"></a>

See [iterator concepts](cxx-container-concepts-api.md) for array iterator deduction, and [Core values](values-and-parameters-api.md) for APIs constrained by the string concepts.
