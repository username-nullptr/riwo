`riwo::http::field_range` 提供按单个字段名筛选的只读范围。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/fields.h>`，也可使用汇总头文件 `<riwo/http/protocol.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

通过 [`riwo::http::fields::find_all`](fields.md#find-all) 创建范围。范围拥有查找名称并借用字段容器。遍历时，名称按 ASCII 大小写不敏感的规则匹配。前向迭代器还借用范围的查找字符串，所以遍历时需保持容器和范围有效且不变。范围副本有自己的查找字符串。

## 示例 <a name="example"></a>

```cpp
riwo::http::fields headers;
headers.add("Set-Cookie", "a=1");
const auto cookies = headers.find_all("set-cookie");
for(const auto &entry : cookies)
{
	auto text = entry.value.to_string();
}
```

## 公开 API <a name="declarations"></a>

### `riwo::http::field_range` <a name="field-range"></a>

<!-- signature:riwo.http.field-range -->

只读筛选范围，字段仍由容器拥有。

### `field_range(const field_range&)` <a name="copy"></a>

<!-- signature:riwo.http.field-range.copy -->

复制查找名称，并引用同一个来源容器。

### `operator=(const field_range&)` <a name="copy-assign"></a>

<!-- signature:riwo.http.field-range.copy-assign -->

用传入范围的查询名称和来源容器替换当前范围。

### `field_range(field_range&&)` <a name="move"></a>

<!-- signature:riwo.http.field-range.move -->

转移来源和查询名称。被移走值的范围遍历时没有条目。

### `operator=(field_range&&)` <a name="move-assign"></a>

<!-- signature:riwo.http.field-range.move-assign -->

通过移动替换范围。源对象与目标不同时，源对象变为空范围。

### `begin()` <a name="begin"></a>

<!-- signature:riwo.http.field-range.begin -->

返回第一个匹配项的迭代器，无匹配时返回 `end()`。

### `end()` <a name="end"></a>

<!-- signature:riwo.http.field-range.end -->

返回当前范围的尾后迭代器。

### `field_range::const_iterator` <a name="iterator"></a>

<!-- signature:riwo.http.field-range.iterator -->

借用查询名称和来源容器的前向迭代器，按插入顺序访问匹配项。

### `const_iterator::iterator_category` <a name="iterator-category"></a>

<!-- signature:riwo.http.field-range.iterator-category -->

表示标准前向迭代器类别。

### `const_iterator::value_type` <a name="iterator-value"></a>

<!-- signature:riwo.http.field-range.iterator-value -->

被遍历的值类型为 `field`。

### `const_iterator::difference_type` <a name="iterator-difference"></a>

<!-- signature:riwo.http.field-range.iterator-difference -->

使用 `std::ptrdiff_t` 作为迭代器差值类型。

### `const_iterator::pointer` <a name="iterator-pointer"></a>

<!-- signature:riwo.http.field-range.iterator-pointer -->

指向只读字段的指针。

### `const_iterator::reference` <a name="iterator-reference"></a>

<!-- signature:riwo.http.field-range.iterator-reference -->

字段的只读引用。

### `const_iterator()` <a name="iterator-default"></a>

<!-- signature:riwo.http.field-range.iterator-default -->

创建未绑定的迭代器。可复制或与另一默认迭代器比较，不可解引用。

### `~const_iterator()` <a name="iterator-destructor"></a>

<!-- signature:riwo.http.field-range.iterator-destructor -->

销毁迭代器，不修改字段容器。

### `const_iterator(const const_iterator&)` <a name="iterator-copy"></a>

<!-- signature:riwo.http.field-range.iterator-copy -->

复制当前位置和借用状态。

### `const_iterator::operator=(const const_iterator&)` <a name="iterator-copy-assign"></a>

<!-- signature:riwo.http.field-range.iterator-copy-assign -->

从 `other` 复制位置和借用状态。

### `const_iterator(const_iterator&&)` <a name="iterator-move"></a>

<!-- signature:riwo.http.field-range.iterator-move -->

从源迭代器移动构造，目标指向源原先的位置。

### `const_iterator::operator=(const_iterator&&)` <a name="iterator-move-assign"></a>

<!-- signature:riwo.http.field-range.iterator-move-assign -->

通过移动赋值接收迭代器状态。

### `const_iterator::operator*()` <a name="iterator-dereference"></a>

<!-- signature:riwo.http.field-range.iterator-dereference -->

返回当前匹配字段的只读引用。

### `const_iterator::operator->()` <a name="iterator-arrow"></a>

<!-- signature:riwo.http.field-range.iterator-arrow -->

返回指向当前匹配字段的指针。

### `const_iterator::operator++()` <a name="iterator-next"></a>

<!-- signature:riwo.http.field-range.iterator-next -->

移至下一个匹配项或尾后位置，返回当前迭代器。

### `const_iterator::operator++(int)` <a name="iterator-post-next"></a>

<!-- signature:riwo.http.field-range.iterator-post-next -->

移至下一个匹配项或尾后位置，返回原先位置的副本。

### `operator==(const_iterator, const_iterator)` <a name="iterator-equals"></a>

<!-- signature:riwo.http.field-range.iterator-equals -->

比较同一范围的两个迭代器是否指向相同位置。两个默认迭代器也相等。

## 错误 <a name="errors"></a>

没有匹配项或值已被移走的范围，其首迭代器等于尾迭代器。仅对有效的非尾迭代器解引用或递增，并在同一范围内比较迭代器。

## 参见 <a name="related"></a>

另见 [`riwo::http::fields`](fields.md#fields) 和 [`riwo::http::field`](field.md#field)。
