查询解析器构造拥有数据的有序参数集合。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/parameters.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

用 `find_first()` 取得单个值，用 `find_all()` 读取重复键。两者都按解码后的键精确匹配，并返回拥有内容的副本。解析器会移除可选的前导问号，对名称和值执行百分号解码，再将加号转换为空格。

## 公开 API <a name="declarations"></a>

### `riwo::http::parameter` <a name="parameter"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter -->

拥有名称和值的单个查询参数。

### `riwo::http::parameter::name` <a name="parameter-name"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-name -->

解码后的键文本。

### `riwo::http::parameter::value` <a name="parameter-value"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-value -->

存储为 Riwo value 的已解码值。

### `riwo::http::operator==` <a name="operator-equals"></a>

<!-- signature:riwo.http.protocol.query-parameters.operator-equals -->

比较两个存储成员。

### `riwo::http::parameter_view` <a name="parameter-view"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view -->

按顺序存储重复键并提供只读查找与遍历的集合。

### `riwo::http::parameter_view::container_t` <a name="parameter-view-container-t"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-container-t -->

集合的底层存储类型。

### `riwo::http::parameter_view::const_iterator` <a name="parameter-view-const-iterator"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-const-iterator -->

遍历集合项的只读迭代器。

### `riwo::http::parameter_view::parameter_view` <a name="parameter-view-parameter-view"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-parameter-view -->

构造一个空集合。

### `riwo::http::parameter_view::parameter_view` <a name="parameter-view-parameter-view-2"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-parameter-view-2 -->

获得传入参数向量的所有权。

### `riwo::http::parameter_view::find_first` <a name="parameter-view-find-first"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-find-first -->

复制第一个匹配值，不存在时返回空 optional。

### `riwo::http::parameter_view::find_all` <a name="parameter-view-find-all"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-find-all -->

按存储顺序返回该键所有值的副本。

### `riwo::http::parameter_view::contains` <a name="parameter-view-contains"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-contains -->

检查是否存在匹配键。

### `riwo::http::parameter_view::empty` <a name="parameter-view-empty"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-empty -->

检查是否没有存储参数。

### `riwo::http::parameter_view::size` <a name="parameter-view-size"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-size -->

返回条目数，包括重复键。

### `riwo::http::parameter_view::begin` <a name="parameter-view-begin"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-begin -->

借用指向首项的迭代器，空集合时等于 end。

### `riwo::http::parameter_view::end` <a name="parameter-view-end"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-end -->

借用尾后迭代器。

### `riwo::http::parameter_view::values` <a name="parameter-view-values"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-values -->

返回内部自有向量的常量引用。

### `riwo::http::decode_uri_component` <a name="decode-uri-component"></a>

<!-- signature:riwo.http.protocol.query-parameters.decode-uri-component -->

解码百分号转义，可选地把加号转换为空格。输入无效时返回空 optional。

### `riwo::http::parse_query_parameters` <a name="parse-query-parameters"></a>

<!-- signature:riwo.http.protocol.query-parameters.parse-query-parameters -->

按 & 拆分各项，再用每项的第一个等号拆分键和值。解码后保留参数顺序。

## 错误 <a name="errors"></a>

百分号转义无效时，解码或整个查询解析返回空 optional。查找不存在的键时返回空 optional 或空向量。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
