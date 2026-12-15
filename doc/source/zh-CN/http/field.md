`riwo::http::field` 是一条 HTTP 字段的名称和值。可以在遍历字段容器时读取，也可复制以独立保存。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/fields.h>`，也可使用汇总头文件 `<riwo/http/protocol.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

字段对象存储名称和值文本，保留名称原始拼写以供查看。要校验新字段并写入容器，请用 [`riwo::http::fields::add`](fields.md#add) 或 [`riwo::http::fields::set`](fields.md#set)。

## 示例 <a name="example"></a>

```cpp
riwo::http::fields headers;
headers.add("Content-Type", "text/plain");
const riwo::http::field entry = *headers.begin();
```

## 公开 API <a name="declarations"></a>

### `riwo::http::field` <a name="field"></a>

<!-- signature:riwo.http.field -->

保存一个名称及对应值的聚合类型。

### `field::name` <a name="name"></a>

<!-- signature:riwo.http.field.name -->

字段名称，保留存储时的大小写。

### `field::value` <a name="value"></a>

<!-- signature:riwo.http.field.value -->

拥有字段文本的值对象，可用 `value.to_string()` 查看。

### `operator==(field, field)` <a name="equals"></a>

<!-- signature:riwo.http.field.equals -->

比较两个存储成员。名称比较区分大小写，与容器查找采用的规则无关。

## 错误 <a name="errors"></a>

此聚合类型不校验名称或值。通过字段容器的校验接口添加字段时，才会报告无效参数。

## 参见 <a name="related"></a>

另见 [`riwo::http::fields`](fields.md#fields) 和 [`riwo::http::field_range`](field-range.md#field-range)。
