multipart_form 从命名片段构造 multipart/form-data 消息。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/multipart.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

添加字段和文件后，应从同一表单取得 content_type() 和 body()，使声明的边界与序列化内容匹配。parse_multipart_form() 接收完整消息体和 Content-Type。解析所得片段拥有自身的数据。

## 公开 API <a name="declarations"></a>

### `riwo::http::multipart_part` <a name="multipart-part"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-part -->

拥有元数据和字节的单个表单字段或上传文件。

### `riwo::http::multipart_part::headers` <a name="multipart-part-headers"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-part-headers -->

片段字段，包括 Content-Disposition 与可选的 Content-Type。

### `riwo::http::multipart_part::name` <a name="multipart-part-name"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-part-name -->

表单字段名称。

### `riwo::http::multipart_part::filename` <a name="multipart-part-filename"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-part-filename -->

上传文件片段的文件名，其他片段为空。

### `riwo::http::multipart_part::data` <a name="multipart-part-data"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-part-data -->

该片段保存的原始字节。

### `riwo::http::multipart_form` <a name="multipart-form"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form -->

拥有边界标志和有序片段列表的 multipart/form-data 构建器。

### `riwo::http::multipart_form::multipart_form` <a name="multipart-form-multipart-form"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-multipart-form -->

用传入的合法边界创建表单，空字符串时生成一个边界。

### `riwo::http::multipart_form::multipart_form` <a name="multipart-form-multipart-form-2"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-multipart-form-2 -->

创建具有自动生成边界的表单。

### `riwo::http::multipart_form::add_field` <a name="multipart-form-add-field"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-add-field -->

追加命名文本字段并返回表单以支持链式调用。

### `riwo::http::multipart_form::add_file` <a name="multipart-form-add-file"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-add-file -->

追加命名文件片段，以 application/octet-stream 为媒体类型。

### `riwo::http::multipart_form::add_file` <a name="multipart-form-add-file-2"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-add-file-2 -->

追加使用指定媒体类型的命名文件片段。

### `riwo::http::multipart_form::add_part` <a name="multipart-form-add-part"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-add-part -->

按值追加片段，根据名称与可选文件名填充其 Content-Disposition。

### `riwo::http::multipart_form::boundary` <a name="multipart-form-boundary"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-boundary -->

借用表单拥有的边界字符串。

### `riwo::http::multipart_form::content_type` <a name="multipart-form-content-type"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-content-type -->

返回包含当前表单边界的 multipart Content-Type。

### `riwo::http::multipart_form::body` <a name="multipart-form-body"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-body -->

序列化所有片段和结束边界。片段数据中出现分隔符时报告错误。

### `riwo::http::multipart_form::parts` <a name="multipart-form-parts"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-form-parts -->

借用表单中的有序片段列表。

### `riwo::http::multipart_boundary` <a name="multipart-boundary"></a>

<!-- signature:riwo.http.protocol.multipart-form.multipart-boundary -->

从 Content-Type 提取合法的 form-data 边界，失败时返回空 optional。

### `riwo::http::parse_multipart_form` <a name="parse-multipart-form"></a>

<!-- signature:riwo.http.protocol.multipart-form.parse-multipart-form -->

使用 Content-Type 识别边界，将完整的 form-data 消息体解析为拥有自身数据的片段。

## 错误 <a name="errors"></a>

边界无效、处置参数无效或片段数据与边界冲突时，构造器可能抛出异常。媒体类型或分帧有误时，解析函数通过 expected 报告错误。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
