`riwo::http::fields` 按插入顺序存储 HTTP 字段，保留重名字段，查找时忽略 ASCII 大小写。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/fields.h>`，也可使用汇总头文件 `<riwo/http/protocol.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

`add()` 追加一条字段，可用于 `Set-Cookie` 等可以重复出现的字段。`set()` 用一个值替换所有同名项，`erase()` 删除它们。`find_first()` 借用第一项的值，`find_all()` 遍历同名项，也可遍历整个容器按顺序查看所有字段。

容器拥有字段值。修改、移动或销毁容器前，应完成遍历和借用视图的使用。

## 示例 <a name="example"></a>

```cpp
riwo::http::fields headers;
headers.add("Set-Cookie", "a=1");
headers.add("set-cookie", "b=2");
for(const auto &item : headers.find_all("SET-COOKIE"))
{
	auto value = item.value.to_string();  // copy the text if it must survive a mutation
}
```

## 公开 API <a name="declarations"></a>

### `riwo::http::fields` <a name="fields"></a>

<!-- signature:riwo.http.fields -->

拥有字段项的顺序容器，比较字段名时忽略大小写。

### `fields::container_t` <a name="container-type"></a>

<!-- signature:riwo.http.fields.container-type -->

底层序列类型 `std::vector<field>`。

### `fields::const_iterator` <a name="iterator-type"></a>

<!-- signature:riwo.http.fields.iterator-type -->

遍历底层序列中所有条目的常量迭代器。

### `fields()` <a name="default"></a>

<!-- signature:riwo.http.fields.default -->

创建空字段列表。

### `~fields()` <a name="destructor"></a>

<!-- signature:riwo.http.fields.destructor -->

销毁容器，此前引用其内容的引用、迭代器和视图均失效。

### `fields(const fields&)` <a name="copy"></a>

<!-- signature:riwo.http.fields.copy -->

复制字段，保留顺序和重复项。

### `operator=(const fields&)` <a name="copy-assign"></a>

<!-- signature:riwo.http.fields.copy-assign -->

用源容器字段的副本替换当前字段。

### `fields(fields&&)` <a name="move"></a>

<!-- signature:riwo.http.fields.move -->

转移字段并清空 `other`。

### `operator=(fields&&)` <a name="move-assign"></a>

<!-- signature:riwo.http.fields.move-assign -->

移动 `other` 的字段来替换当前字段。源对象与目标不同时，源对象会被清空。

### `add(name, value)` <a name="add"></a>

<!-- signature:riwo.http.fields.add -->

校验新字段并追加到末尾，保留已有同名项。返回当前容器以便链式调用。

### `set(name, value)` <a name="set"></a>

<!-- signature:riwo.http.fields.set -->

校验字段后，在原位置替换第一个同名项并删除其余同名项；没有匹配时追加。返回当前容器。

### `erase(name)` <a name="erase"></a>

<!-- signature:riwo.http.fields.erase -->

忽略大小写，删除全部同名项，保留其他字段的顺序。返回当前容器。

### `find_all(name)` <a name="find-all"></a>

<!-- signature:riwo.http.fields.find-all -->

返回一个拥有查找名称副本、借用当前容器字段的范围。按现有顺序返回同名项。

### `find_first(name)` <a name="find-first"></a>

<!-- signature:riwo.http.fields.find-first -->

返回第一个同名字段值的字符串视图。没有匹配时返回空 optional。

### `begin()` <a name="begin"></a>

<!-- signature:riwo.http.fields.begin -->

返回指向首个字段的迭代器；容器为空时等于 `end()`。

### `end()` <a name="end"></a>

<!-- signature:riwo.http.fields.end -->

返回字段序列的尾后迭代器。

### `empty()` <a name="empty"></a>

<!-- signature:riwo.http.fields.empty -->

返回容器是否没有字段。

### `size()` <a name="size"></a>

<!-- signature:riwo.http.fields.size -->

返回已存字段总数，包括重名项。

## 错误 <a name="errors"></a>

`add()` 和 `set()` 在名称为空、名称包含无效令牌字符或值包含 CR、LF、NUL 时抛出 `riwo::invalid_argument`。查找无结果时返回空 optional 或空范围。

## 参见 <a name="related"></a>

另见 [`riwo::http::field`](field.md#field)、[`riwo::http::field_range`](field-range.md#field-range) 和[请求字段](request.md)。
