这些概念可识别五种标准字符类型、字符数组、标准字符串、string view，以及 Core 泛型 API 接受的文本值。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/cxx/string_concepts.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

`string<T, CharT>` 匹配标准所有权字符串、标准字符串视图、可变或常量字符指针，以及受支持的字符数组形式。标准字符串可使用自定义字符 traits 和分配器。`text<T, CharT>` 还接受单个 `CharT`。`any_*` 形式涵盖 `char`、`wchar_t`、`char8_t`、`char16_t` 和 `char32_t`。

输入通过转发或带引用限定传递时，使用 `_p` 概念。例如，`string_p` 会在检查前移除字符串字面量类型上的引用和数组元素的 const 限定。直接使用 `is_char_array<CharT, T>` 时会按声明检查元素类型，支持定长数组、未知边界数组及其左值引用。

### 示例 <a name="example"></a>

```cpp
#include <riwo/core/cxx/string_concepts.h>

using literal_t = const char(&)[4];
static_assert(riwo::concepts::string_p<literal_t, char>);
static_assert(riwo::concepts::any_string<std::u8string_view>);
static_assert(riwo::concepts::text<char32_t, char32_t>);
static_assert(not riwo::concepts::string<char32_t, char32_t>);
```

## 错误 <a name="errors"></a>

匹配结果只描述类型。实际读取指针或视图的 API 需要明确其对存储有效期、编码和空终止的要求。

## 声明 <a name="declarations"></a>

### `riwo::is_char` <a name="is-char"></a>

<!-- signature:riwo.core.cxx.string.is-char -->

检查类型是否恰好为 `char`。

### `riwo::is_char_v` <a name="is-char-v"></a>

<!-- signature:riwo.core.cxx.string.is-char-v -->

读取 `is_char` 的编译期成员 `value`。

### `riwo::is_wchar` <a name="is-wchar"></a>

<!-- signature:riwo.core.cxx.string.is-wchar -->

检查类型是否恰好为 `wchar_t`。

### `riwo::is_wchar_v` <a name="is-wchar-v"></a>

<!-- signature:riwo.core.cxx.string.is-wchar-v -->

读取 `is_wchar` 的编译期成员 `value`。

### `riwo::is_char8` <a name="is-char8"></a>

<!-- signature:riwo.core.cxx.string.is-char8 -->

检查类型是否恰好为 `char8_t`。

### `riwo::is_char8_v` <a name="is-char8-v"></a>

<!-- signature:riwo.core.cxx.string.is-char8-v -->

读取 `is_char8` 的编译期成员 `value`。

### `riwo::is_char16` <a name="is-char16"></a>

<!-- signature:riwo.core.cxx.string.is-char16 -->

检查类型是否恰好为 `char16_t`。

### `riwo::is_char16_v` <a name="is-char16-v"></a>

<!-- signature:riwo.core.cxx.string.is-char16-v -->

读取 `is_char16` 的编译期成员 `value`。

### `riwo::is_char32` <a name="is-char32"></a>

<!-- signature:riwo.core.cxx.string.is-char32 -->

检查类型是否恰好为 `char32_t`。

### `riwo::is_char32_v` <a name="is-char32-v"></a>

<!-- signature:riwo.core.cxx.string.is-char32-v -->

读取 `is_char32` 的编译期成员 `value`。

### `riwo::is_any_char` <a name="is-any-char"></a>

<!-- signature:riwo.core.cxx.string.is-any-char -->

类型是五种受支持的字符类型之一时返回 true。

### `riwo::is_any_char::value` <a name="is-any-char-value"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-value -->

`is_any_char` 检查的布尔结果。

### `riwo::is_any_char_v` <a name="is-any-char-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-v -->

读取 `is_any_char` 的编译期成员 `value`。

### `riwo::concepts::character` <a name="concepts-character"></a>

<!-- signature:riwo.core.cxx.string.concepts-character -->

接受 `char`、`wchar_t`、`char8_t`、`char16_t` 和 `char32_t`。

### `riwo::concepts::character_p` <a name="concepts-character-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-character-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `character`。

### `riwo::is_char_array` <a name="is-char-array"></a>

<!-- signature:riwo.core.cxx.string.is-char-array -->

当类型是元素为 `CharT` 的定长数组、未知边界数组或其左值引用时返回 true。

### `riwo::is_char_array_v` <a name="is-char-array-v"></a>

<!-- signature:riwo.core.cxx.string.is-char-array-v -->

读取 `is_char_array` 的编译期成员 `value`。

### `riwo::is_any_char_array` <a name="is-any-char-array"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-array -->

对任一种受支持的字符类型检查 `is_char_array`。

### `riwo::is_any_char_array_v` <a name="is-any-char-array-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-char-array-v -->

读取 `is_any_char_array` 的编译期成员 `value`。

### `riwo::is_std_string` <a name="is-std-string"></a>

<!-- signature:riwo.core.cxx.string.is-std-string -->

识别字符类型匹配的 `std::basic_string<CharT, Traits, Allocator>`。

### `riwo::is_std_string_v` <a name="is-std-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-std-string-v -->

读取 `is_std_string` 的编译期成员 `value`。

### `riwo::is_any_std_string` <a name="is-any-std-string"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string -->

识别使用任一种受支持字符类型的标准所有权字符串。

### `riwo::is_any_std_string_v` <a name="is-any-std-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string-v -->

读取 `is_any_std_string` 的编译期成员 `value`。

### `riwo::is_std_string_view` <a name="is-std-string-view"></a>

<!-- signature:riwo.core.cxx.string.is-std-string-view -->

识别字符类型匹配的 `std::basic_string_view<CharT, Traits>`。

### `riwo::is_std_string_view_v` <a name="is-std-string-view-v"></a>

<!-- signature:riwo.core.cxx.string.is-std-string-view-v -->

读取 `is_std_string_view` 的编译期成员 `value`。

### `riwo::is_any_std_string_view` <a name="is-any-std-string-view"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string-view -->

识别使用任一种受支持字符类型的标准字符串视图。

### `riwo::is_any_std_string_view_v` <a name="is-any-std-string-view-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-std-string-view-v -->

读取 `is_any_std_string_view` 的编译期成员 `value`。

### `riwo::is_string` <a name="is-string"></a>

<!-- signature:riwo.core.cxx.string.is-string -->

标准字符串、字符串视图、字符指针或字符数组形式匹配时返回 true。

### `riwo::is_string::value` <a name="is-string-value"></a>

<!-- signature:riwo.core.cxx.string.is-string-value -->

`is_string` 检查的布尔结果。

### `riwo::is_string_v` <a name="is-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-string-v -->

读取 `is_string` 的编译期成员 `value`。

### `riwo::is_any_string` <a name="is-any-string"></a>

<!-- signature:riwo.core.cxx.string.is-any-string -->

汇总五种字符类型的 `is_string` 结果。

### `riwo::is_any_string_v` <a name="is-any-string-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-string-v -->

读取 `is_any_string` 的编译期成员 `value`。

### `riwo::is_text` <a name="is-text"></a>

<!-- signature:riwo.core.cxx.string.is-text -->

接受单个 `CharT` 值及 `is_string<T, CharT>` 识别的所有形式。

### `riwo::is_text_v` <a name="is-text-v"></a>

<!-- signature:riwo.core.cxx.string.is-text-v -->

读取 `is_text` 的编译期成员 `value`。

### `riwo::is_any_text` <a name="is-any-text"></a>

<!-- signature:riwo.core.cxx.string.is-any-text -->

汇总五种字符类型的 `is_text` 结果。

### `riwo::is_any_text_v` <a name="is-any-text-v"></a>

<!-- signature:riwo.core.cxx.string.is-any-text-v -->

读取 `is_any_text` 的编译期成员 `value`。

### `riwo::concepts::string` <a name="concepts-string"></a>

<!-- signature:riwo.core.cxx.string.concepts-string -->

接受 `is_string<T, CharT>` 列出的形式。

### `riwo::concepts::string_p` <a name="concepts-string-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-string-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `string`。

### `riwo::concepts::any_string` <a name="concepts-any-string"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-string -->

接受使用任一种受支持字符类型的字符串形式。

### `riwo::concepts::any_string_p` <a name="concepts-any-string-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-string-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `any_string`。

### `riwo::concepts::text` <a name="concepts-text"></a>

<!-- signature:riwo.core.cxx.string.concepts-text -->

接受单个 `CharT` 字符或匹配的字符串形式。

### `riwo::concepts::text_p` <a name="concepts-text-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-text-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `text`。

### `riwo::concepts::any_text` <a name="concepts-any-text"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-text -->

接受任一种受支持字符类型的单字符值或字符串形式。

### `riwo::concepts::any_text_p` <a name="concepts-any-text-p"></a>

<!-- signature:riwo.core.cxx.string.concepts-any-text-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `any_text`。

## 相关内容 <a name="related"></a>

数组迭代器推导见[迭代器概念](cxx-container-concepts-api.md)，受字符串概念约束的 API 见[Core 值类型](values-and-parameters-api.md)。
