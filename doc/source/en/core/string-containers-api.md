`basic_string_container` derives from the specified container of strings and adds joining and, for appendable containers, splitting. Aliases select a standard container and character type.

## Header and CMake <a name="header-and-cmake"></a>

Include the relevant header `<riwo/core/string_container.h>`, `<riwo/core/string_vector.h>`, `<riwo/core/string_deque.h>`, `<riwo/core/string_list.h>`, `<riwo/core/string_set.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

The separator defaults to one ASCII space. The whole-container and iterator-range forms of `join()` preserve the base container's iteration order. The iterator form requires one of the base container's iterator types. The index forms additionally require the base container to provide `operator[]`. They are suitable for vector and deque aliases.

`from_string()` uses the separator as a literal substring and requires a base with `emplace_back`. An empty separator returns an empty container. The default `ignore_empty = true` omits fields that would be empty after trimming. Fields that are kept retain their original text and surrounding whitespace. For a set alias, use its insertion API directly; the split member relies on appendable storage.

### Example <a name="example"></a>

Split a comma-delimited string, omit the empty field and rejoin the remaining fields with a hyphen.

```cpp
#include <riwo/core/string_vector.h>
void check() {
	auto words = riwo::string_vector::from_string("alpha,,beta", ',');
	auto joined = words.join('-');
}
```

## Errors and boundary cases <a name="errors"></a>

Index and length must be within representable `size_t` arithmetic. The range limit is clipped to the container size. An oversized join can report a length error. Joining and splitting can allocate.

## Declarations <a name="declarations"></a>

### `riwo::concepts::str_container_iter` <a name="strings-str-container-iter"></a>

<!-- signature:riwo.core.strings.str-container-iter -->

Recognizes the mutable, const, reverse or const reverse iterator type of the chosen base container.

### `riwo::basic_string_container` <a name="strings-basic-string-container"></a>

<!-- signature:riwo.core.strings.basic-string-container -->

Provides the inherited base constructors and container operations, plus string joining and splitting where the base supports the required operations.

### `riwo::basic_string_container::char_t` <a name="strings-char-t"></a>

<!-- signature:riwo.core.strings.char-t -->

Names the template character type.

### `riwo::basic_string_container::string_t` <a name="strings-string-t"></a>

<!-- signature:riwo.core.strings.string-t -->

Names the owning string type stored in the base container.

### `riwo::basic_string_container::string_view_t` <a name="strings-string-view-t"></a>

<!-- signature:riwo.core.strings.string-view-t -->

Names the corresponding non-owning view type.

### `riwo::basic_string_container::base_t` <a name="strings-base-t"></a>

<!-- signature:riwo.core.strings.base-t -->

Names the standard or custom container instantiated with the string element type.

### `riwo::basic_string_container::space` <a name="strings-space"></a>

<!-- signature:riwo.core.strings.space -->

The default separator code unit, ASCII `0x20`.

### `join (all)` <a name="strings-join-all"></a>

<!-- signature:riwo.core.strings.join-all -->

Joins all strings in iteration order and inserts the separator between adjacent strings.

### `join (window)` <a name="strings-join-window"></a>

<!-- signature:riwo.core.strings.join-window -->

Joins up to `length` strings beginning at `index`, subject to the indexed base container requirement.

### `join (suffix)` <a name="strings-join-suffix"></a>

<!-- signature:riwo.core.strings.join-suffix -->

Joins from `index` to the end and requires indexed access.

### `riwo::basic_string_container::is_container_iter_v` <a name="strings-is-container-iter-v"></a>

<!-- signature:riwo.core.strings.is-container-iter-v -->

Reports the result of the base iterator concept for `T`.

### `join (range)` <a name="strings-join-range"></a>

<!-- signature:riwo.core.strings.join-range -->

Joins the strings in `[begin, end)` with the supplied separator, in iterator order.

### `riwo::basic_string_container::from_string` <a name="strings-from-string"></a>

<!-- signature:riwo.core.strings.from-string -->

Splits a string on a literal separator and adds the retained fields in order. The base must support `emplace_back`.

### `riwo::basic_string_deque` <a name="strings-basic-string-deque"></a>

<!-- signature:riwo.core.strings.basic-string-deque -->

Selects the std::deque base and forwards its remaining template arguments.

### `riwo::string_deque` <a name="strings-string-deque"></a>

<!-- signature:riwo.core.strings.string-deque -->

Selects the deque base with char strings.

### `riwo::wstring_deque` <a name="strings-wstring-deque"></a>

<!-- signature:riwo.core.strings.wstring-deque -->

Selects the deque base with wchar_t strings.

### `riwo::u8string_deque` <a name="strings-u8string-deque"></a>

<!-- signature:riwo.core.strings.u8string-deque -->

Selects the deque base with char8_t strings.

### `riwo::u16string_deque` <a name="strings-u16string-deque"></a>

<!-- signature:riwo.core.strings.u16string-deque -->

Selects the deque base with char16_t strings.

### `riwo::u32string_deque` <a name="strings-u32string-deque"></a>

<!-- signature:riwo.core.strings.u32string-deque -->

Selects the deque base with char32_t strings.

### `riwo::basic_string_list` <a name="strings-basic-string-list"></a>

<!-- signature:riwo.core.strings.basic-string-list -->

Selects the std::list base and forwards its remaining template arguments.

### `riwo::string_list` <a name="strings-string-list"></a>

<!-- signature:riwo.core.strings.string-list -->

Selects the list base with char strings.

### `riwo::wstring_list` <a name="strings-wstring-list"></a>

<!-- signature:riwo.core.strings.wstring-list -->

Selects the list base with wchar_t strings.

### `riwo::u8string_list` <a name="strings-u8string-list"></a>

<!-- signature:riwo.core.strings.u8string-list -->

Selects the list base with char8_t strings.

### `riwo::u16string_list` <a name="strings-u16string-list"></a>

<!-- signature:riwo.core.strings.u16string-list -->

Selects the list base with char16_t strings.

### `riwo::u32string_list` <a name="strings-u32string-list"></a>

<!-- signature:riwo.core.strings.u32string-list -->

Selects the list base with char32_t strings.

### `riwo::basic_string_set` <a name="strings-basic-string-set"></a>

<!-- signature:riwo.core.strings.basic-string-set -->

Selects the std::set base and forwards its remaining template arguments.

### `riwo::string_set` <a name="strings-string-set"></a>

<!-- signature:riwo.core.strings.string-set -->

Selects the set base with char strings.

### `riwo::wstring_set` <a name="strings-wstring-set"></a>

<!-- signature:riwo.core.strings.wstring-set -->

Selects the set base with wchar_t strings.

### `riwo::u8string_set` <a name="strings-u8string-set"></a>

<!-- signature:riwo.core.strings.u8string-set -->

Selects the set base with char8_t strings.

### `riwo::u16string_set` <a name="strings-u16string-set"></a>

<!-- signature:riwo.core.strings.u16string-set -->

Selects the set base with char16_t strings.

### `riwo::u32string_set` <a name="strings-u32string-set"></a>

<!-- signature:riwo.core.strings.u32string-set -->

Selects the set base with char32_t strings.

### `riwo::basic_string_vector` <a name="strings-basic-string-vector"></a>

<!-- signature:riwo.core.strings.basic-string-vector -->

Selects the std::vector base and forwards its remaining template arguments.

### `riwo::string_vector` <a name="strings-string-vector"></a>

<!-- signature:riwo.core.strings.string-vector -->

Selects the vector base with char strings.

### `riwo::wstring_vector` <a name="strings-wstring-vector"></a>

<!-- signature:riwo.core.strings.wstring-vector -->

Selects the vector base with wchar_t strings.

### `riwo::u8string_vector` <a name="strings-u8string-vector"></a>

<!-- signature:riwo.core.strings.u8string-vector -->

Selects the vector base with char8_t strings.

### `riwo::u16string_vector` <a name="strings-u16string-vector"></a>

<!-- signature:riwo.core.strings.u16string-vector -->

Selects the vector base with char16_t strings.

### `riwo::u32string_vector` <a name="strings-u32string-vector"></a>

<!-- signature:riwo.core.strings.u32string-vector -->

Selects the vector base with char32_t strings.

## Related documentation <a name="related"></a>

- [Core Module](../modules/core-index.md)
- [Text values and parameter containers](values-and-parameters-api.md)
