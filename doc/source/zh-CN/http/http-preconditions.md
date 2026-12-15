这些辅助函数解析验证器并判断 HTTP 条件请求。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/conditional.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

将请求方法、条件字段和当前表示的元数据交给 evaluate_preconditions()。proceed 继续常规处理，not_modified 返回 304，precondition_failed 返回 412。

## 公开 API <a name="declarations"></a>

### `riwo::http::entity_tag` <a name="entity-tag"></a>

<!-- signature:riwo.http.protocol.http-preconditions.entity-tag -->

可用于比较或查看的已解析实体标签。

### `riwo::http::entity_tag::weak` <a name="entity-tag-weak"></a>

<!-- signature:riwo.http.protocol.http-preconditions.entity-tag-weak -->

标明实体标签是否带有弱标签前缀 W/。

### `riwo::http::entity_tag::opaque` <a name="entity-tag-opaque"></a>

<!-- signature:riwo.http.protocol.http-preconditions.entity-tag-opaque -->

保存带引号实体标签的内容，不包含外部引号。

### `riwo::http::precondition_result` <a name="precondition-result"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result -->

检查受支持的请求验证器后返回的决定。

### `riwo::http::precondition_result::proceed` <a name="precondition-result-proceed"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result-proceed -->

请求可以继续正常处理。

### `riwo::http::precondition_result::not_modified` <a name="precondition-result-not-modified"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result-not-modified -->

对于条件 GET 或 HEAD，表示未修改。

### `riwo::http::precondition_result::precondition_failed` <a name="precondition-result-precondition-failed"></a>

<!-- signature:riwo.http.protocol.http-preconditions.precondition-result-precondition-failed -->

某项前置条件与已选表示或其存在状态不符。

### `riwo::http::parse_entity_tag` <a name="parse-entity-tag"></a>

<!-- signature:riwo.http.protocol.http-preconditions.parse-entity-tag -->

解析带可选弱前缀的带引号标签。输入无效时返回空 optional。

### `riwo::http::strong_entity_tag_equal` <a name="strong-entity-tag-equal"></a>

<!-- signature:riwo.http.protocol.http-preconditions.strong-entity-tag-equal -->

要求两个有效的强标签具有相同的不透明值。

### `riwo::http::weak_entity_tag_equal` <a name="weak-entity-tag-equal"></a>

<!-- signature:riwo.http.protocol.http-preconditions.weak-entity-tag-equal -->

比较两个有效标签的不透明值，不要求弱标志一致。

### `riwo::http::parse_http_date` <a name="parse-http-date"></a>

<!-- signature:riwo.http.protocol.http-preconditions.parse-http-date -->

将受支持的 HTTP 日期格式解析为时间点，失败时返回空 optional。

### `riwo::http::format_http_date` <a name="format-http-date"></a>

<!-- signature:riwo.http.protocol.http-preconditions.format-http-date -->

将时间点格式化为 GMT 的 HTTP 日期。

### `riwo::http::evaluate_preconditions` <a name="evaluate-preconditions"></a>

<!-- signature:riwo.http.protocol.http-preconditions.evaluate-preconditions -->

结合请求方法和表示元数据处理 If-Match、If-Unmodified-Since、If-None-Match 与 If-Modified-Since。没有表示时传入 false。

## 错误 <a name="errors"></a>

无法识别验证器文本时返回空 optional，或判为不相等。前置条件结果表达 HTTP 处理决定。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
