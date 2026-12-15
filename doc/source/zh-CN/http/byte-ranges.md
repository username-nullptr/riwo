字节范围辅助函数解析请求的范围并格式化响应元数据。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/range.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

先解析 Range 值，确定表示的实际长度后再解析为具体切片。没有可满足的切片时，可返回未满足格式的 Content-Range。每个已解析切片用起始偏移和字节数表示。

## 公开 API <a name="declarations"></a>

### `riwo::http::byte_range_spec` <a name="byte-range-spec"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec -->

知道表示长度之前的一项已解析字节范围请求。

### `riwo::http::byte_range_spec::form` <a name="byte-range-spec-form"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form -->

区分闭区间、尾端开放区间与后缀字节数。

### `riwo::http::byte_range_spec::form::closed` <a name="byte-range-spec-form-closed"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-closed -->

包含起止偏移的闭区间。

### `riwo::http::byte_range_spec::form::open_ended` <a name="byte-range-spec-form-open-ended"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-open-ended -->

从起始偏移到表示末尾的范围。

### `riwo::http::byte_range_spec::form::suffix` <a name="byte-range-spec-form-suffix"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-form-suffix -->

包含末尾指定字节数的后缀范围。

### `riwo::http::byte_range_spec::type` <a name="byte-range-spec-type"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-type -->

已解析范围的类别。

### `riwo::http::byte_range_spec::first` <a name="byte-range-spec-first"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-first -->

起始偏移；后缀形式中则为请求的后缀长度。

### `riwo::http::byte_range_spec::last` <a name="byte-range-spec-last"></a>

<!-- signature:riwo.http.protocol.byte-ranges.byte-range-spec-last -->

闭区间的包含式终止偏移。

### `riwo::http::range_specifier` <a name="range-specifier"></a>

<!-- signature:riwo.http.protocol.byte-ranges.range-specifier -->

带单位和多个请求区间的范围请求。

### `riwo::http::range_specifier::unit` <a name="range-specifier-unit"></a>

<!-- signature:riwo.http.protocol.byte-ranges.range-specifier-unit -->

从字段值解出的、已转为小写的范围单位。

### `riwo::http::range_specifier::ranges` <a name="range-specifier-ranges"></a>

<!-- signature:riwo.http.protocol.byte-ranges.range-specifier-ranges -->

按字段顺序保存的解析结果。

### `riwo::http::resolved_byte_range` <a name="resolved-byte-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolved-byte-range -->

具体表示中可满足的字节切片。

### `riwo::http::resolved_byte_range::offset` <a name="resolved-byte-range-offset"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolved-byte-range-offset -->

切片从零开始的偏移。

### `riwo::http::resolved_byte_range::length` <a name="resolved-byte-range-length"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolved-byte-range-length -->

切片的字节数。

### `riwo::http::operator==` <a name="operator-equals"></a>

<!-- signature:riwo.http.protocol.byte-ranges.operator-equals -->

比较起始偏移和长度。

### `riwo::http::content_range` <a name="content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range -->

已解析的 Content-Range 元数据，可表示满足或未满足的范围。

### `riwo::http::content_range::unit` <a name="content-range-unit"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-unit -->

从字段值解析并转为小写的单位。

### `riwo::http::content_range::satisfied` <a name="content-range-satisfied"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-satisfied -->

字段值报告明确的区间时为 true。

### `riwo::http::content_range::first` <a name="content-range-first"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-first -->

已满足区间的包含式起始偏移。

### `riwo::http::content_range::last` <a name="content-range-last"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-last -->

已满足区间的包含式终止偏移。

### `riwo::http::content_range::complete_length` <a name="content-range-complete-length"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-complete-length -->

字段给出时记录完整表示的长度。

### `riwo::http::content_range::length` <a name="content-range-length"></a>

<!-- signature:riwo.http.protocol.byte-ranges.content-range-length -->

计算包含式区间长度；未满足时为零。

### `riwo::http::parse_range_header` <a name="parse-range-header"></a>

<!-- signature:riwo.http.protocol.byte-ranges.parse-range-header -->

解析范围单位和逗号分隔的区间。数值解析错误通过 sys_expected 报告。

### `riwo::http::resolve_byte_ranges` <a name="resolve-byte-ranges"></a>

<!-- signature:riwo.http.protocol.byte-ranges.resolve-byte-ranges -->

按已知的完整长度计算字节范围，跳过无法满足的区间，并将结束位置限制在表示范围内。

### `riwo::http::parse_content_range` <a name="parse-content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.parse-content-range -->

解析满足或未满足的范围语法，以及允许时的可选完整长度。

### `riwo::http::format_content_range` <a name="format-content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.format-content-range -->

使用完整长度，将已解析切片格式化为已满足的字节 Content-Range。

### `riwo::http::format_unsatisfied_content_range` <a name="format-unsatisfied-content-range"></a>

<!-- signature:riwo.http.protocol.byte-ranges.format-unsatisfied-content-range -->

将无法满足的范围格式化为 bytes */length。

### `riwo::http::parse_multipart_byte_ranges_boundary` <a name="parse-multipart-byte-ranges-boundary"></a>

<!-- signature:riwo.http.protocol.byte-ranges.parse-multipart-byte-ranges-boundary -->

从 multipart/byteranges Content-Type 中提取边界，失败时返回解析错误。

## 错误 <a name="errors"></a>

语法或数值字段越界时，解析器返回 expected 错误。没有受支持且可满足的范围时，解析函数返回空集合。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
