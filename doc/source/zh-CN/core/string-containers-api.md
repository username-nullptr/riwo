`basic_string_container` 派生自指定的字符串元素容器，并增加拼接操作。支持尾部追加的容器还可拆分文本。别名用于选择标准容器和字符类型。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含所需的头文件 `<riwo/core/string_container.h>`, `<riwo/core/string_vector.h>`, `<riwo/core/string_deque.h>`, `<riwo/core/string_list.h>`, `<riwo/core/string_set.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

分隔符默认为一个 ASCII 空格。整容器和迭代器区间形式的 `join()` 遵循基容器的迭代顺序。迭代器形式要求使用基容器的迭代器类型。下标形式还要求基容器提供 `operator[]`，例如 vector 和 deque 别名。

`from_string()` 将分隔符当作普通子串，并要求基容器提供 `emplace_back`。分隔符为空时返回空容器。默认的 `ignore_empty = true` 会省略修剪后为空的字段，保留的字段会保留原始文本和两端空白。set 别名请直接使用其插入接口；拆分成员依赖可追加存储。

### 示例 <a name="example"></a>

拆分逗号分隔的字符串，省略空字段，再用连字符拼接其余字段。

```cpp
#include <riwo/core/string_vector.h>
void check() {
	auto words = riwo::string_vector::from_string("alpha,,beta", ',');
	auto joined = words.join('-');
}
```

## 错误与边界情况 <a name="errors"></a>

下标与长度相加须在 `size_t` 的表示范围内。区间终点会裁剪到容器大小。拼接结果过大时会报告长度错误。拼接和拆分都可能分配内存。

## 声明 <a name="declarations"></a>

### `riwo::concepts::str_container_iter` <a name="strings-str-container-iter"></a>

<!-- signature:riwo.core.strings.str-container-iter -->

识别所选基容器的可变、常量、反向或常量反向迭代器类型。

### `riwo::basic_string_container` <a name="strings-basic-string-container"></a>

<!-- signature:riwo.core.strings.basic-string-container -->

提供继承的基容器构造函数和操作，并在基容器支持相应操作时提供字符串拼接和拆分。

### `riwo::basic_string_container::char_t` <a name="strings-char-t"></a>

<!-- signature:riwo.core.strings.char-t -->

表示模板字符类型。

### `riwo::basic_string_container::string_t` <a name="strings-string-t"></a>

<!-- signature:riwo.core.strings.string-t -->

表示基容器存储的拥有字符数据的字符串类型。

### `riwo::basic_string_container::string_view_t` <a name="strings-string-view-t"></a>

<!-- signature:riwo.core.strings.string-view-t -->

表示对应的非拥有字符串视图类型。

### `riwo::basic_string_container::base_t` <a name="strings-base-t"></a>

<!-- signature:riwo.core.strings.base-t -->

表示使用该字符串元素类型实例化的标准容器或自定义容器。

### `riwo::basic_string_container::space` <a name="strings-space"></a>

<!-- signature:riwo.core.strings.space -->

默认分隔代码单元，即 ASCII `0x20`。

### `join (all)` <a name="strings-join-all"></a>

<!-- signature:riwo.core.strings.join-all -->

按迭代顺序拼接所有字符串，只在相邻元素之间插入分隔符。

### `join (window)` <a name="strings-join-window"></a>

<!-- signature:riwo.core.strings.join-window -->

从 `index` 开始拼接最多 `length` 项，要求基容器可按下标访问。

### `join (suffix)` <a name="strings-join-suffix"></a>

<!-- signature:riwo.core.strings.join-suffix -->

从 `index` 拼接至末尾，要求支持下标访问。

### `riwo::basic_string_container::is_container_iter_v` <a name="strings-is-container-iter-v"></a>

<!-- signature:riwo.core.strings.is-container-iter-v -->

返回 `T` 是否满足基容器迭代器概念。

### `join (range)` <a name="strings-join-range"></a>

<!-- signature:riwo.core.strings.join-range -->

按迭代器顺序拼接 `[begin, end)` 内的字符串，使用传入的分隔符。

### `riwo::basic_string_container::from_string` <a name="strings-from-string"></a>

<!-- signature:riwo.core.strings.from-string -->

按普通分隔串拆分字符串，并按顺序追加保留的字段。基容器须支持 `emplace_back`。

### `riwo::basic_string_deque` <a name="strings-basic-string-deque"></a>

<!-- signature:riwo.core.strings.basic-string-deque -->

选择 std::deque 基容器，并转发其余模板实参。

### `riwo::string_deque` <a name="strings-string-deque"></a>

<!-- signature:riwo.core.strings.string-deque -->

选择 deque 基容器并存储 char 字符串。

### `riwo::wstring_deque` <a name="strings-wstring-deque"></a>

<!-- signature:riwo.core.strings.wstring-deque -->

选择 deque 基容器并存储 wchar_t 字符串。

### `riwo::u8string_deque` <a name="strings-u8string-deque"></a>

<!-- signature:riwo.core.strings.u8string-deque -->

选择 deque 基容器并存储 char8_t 字符串。

### `riwo::u16string_deque` <a name="strings-u16string-deque"></a>

<!-- signature:riwo.core.strings.u16string-deque -->

选择 deque 基容器并存储 char16_t 字符串。

### `riwo::u32string_deque` <a name="strings-u32string-deque"></a>

<!-- signature:riwo.core.strings.u32string-deque -->

选择 deque 基容器并存储 char32_t 字符串。

### `riwo::basic_string_list` <a name="strings-basic-string-list"></a>

<!-- signature:riwo.core.strings.basic-string-list -->

选择 std::list 基容器，并转发其余模板实参。

### `riwo::string_list` <a name="strings-string-list"></a>

<!-- signature:riwo.core.strings.string-list -->

选择 list 基容器并存储 char 字符串。

### `riwo::wstring_list` <a name="strings-wstring-list"></a>

<!-- signature:riwo.core.strings.wstring-list -->

选择 list 基容器并存储 wchar_t 字符串。

### `riwo::u8string_list` <a name="strings-u8string-list"></a>

<!-- signature:riwo.core.strings.u8string-list -->

选择 list 基容器并存储 char8_t 字符串。

### `riwo::u16string_list` <a name="strings-u16string-list"></a>

<!-- signature:riwo.core.strings.u16string-list -->

选择 list 基容器并存储 char16_t 字符串。

### `riwo::u32string_list` <a name="strings-u32string-list"></a>

<!-- signature:riwo.core.strings.u32string-list -->

选择 list 基容器并存储 char32_t 字符串。

### `riwo::basic_string_set` <a name="strings-basic-string-set"></a>

<!-- signature:riwo.core.strings.basic-string-set -->

选择 std::set 基容器，并转发其余模板实参。

### `riwo::string_set` <a name="strings-string-set"></a>

<!-- signature:riwo.core.strings.string-set -->

选择 set 基容器并存储 char 字符串。

### `riwo::wstring_set` <a name="strings-wstring-set"></a>

<!-- signature:riwo.core.strings.wstring-set -->

选择 set 基容器并存储 wchar_t 字符串。

### `riwo::u8string_set` <a name="strings-u8string-set"></a>

<!-- signature:riwo.core.strings.u8string-set -->

选择 set 基容器并存储 char8_t 字符串。

### `riwo::u16string_set` <a name="strings-u16string-set"></a>

<!-- signature:riwo.core.strings.u16string-set -->

选择 set 基容器并存储 char16_t 字符串。

### `riwo::u32string_set` <a name="strings-u32string-set"></a>

<!-- signature:riwo.core.strings.u32string-set -->

选择 set 基容器并存储 char32_t 字符串。

### `riwo::basic_string_vector` <a name="strings-basic-string-vector"></a>

<!-- signature:riwo.core.strings.basic-string-vector -->

选择 std::vector 基容器，并转发其余模板实参。

### `riwo::string_vector` <a name="strings-string-vector"></a>

<!-- signature:riwo.core.strings.string-vector -->

选择 vector 基容器并存储 char 字符串。

### `riwo::wstring_vector` <a name="strings-wstring-vector"></a>

<!-- signature:riwo.core.strings.wstring-vector -->

选择 vector 基容器并存储 wchar_t 字符串。

### `riwo::u8string_vector` <a name="strings-u8string-vector"></a>

<!-- signature:riwo.core.strings.u8string-vector -->

选择 vector 基容器并存储 char8_t 字符串。

### `riwo::u16string_vector` <a name="strings-u16string-vector"></a>

<!-- signature:riwo.core.strings.u16string-vector -->

选择 vector 基容器并存储 char16_t 字符串。

### `riwo::u32string_vector` <a name="strings-u32string-vector"></a>

<!-- signature:riwo.core.strings.u32string-vector -->

选择 vector 基容器并存储 char32_t 字符串。

## 相关文档 <a name="related"></a>

- [Core 模块](../modules/core-index.md)
- [文本值与参数容器](values-and-parameters-api.md)
