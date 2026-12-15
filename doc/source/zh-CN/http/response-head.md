response_head 保存协议引擎响应的状态码和字段。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/response_head.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

提交 send_response_action 前应设置响应状态和元数据。需要保留多个同名字段行时使用 add_header()。状态类别只描述已收到的响应，还要单独处理传输或编解码错误。

## 公开 API <a name="declarations"></a>

### `riwo::http::response_head::status` <a name="response-head-status"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-status -->

响应状态，初始值为 200 OK。

### `riwo::http::response_head::headers` <a name="response-head-headers"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-headers -->

响应自有的可修改字段集合。

### `riwo::http::response_head::upgrade_protocol` <a name="response-head-upgrade-protocol"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-upgrade-protocol -->

升级响应的可选目标协议。

### `riwo::http::response_head::header` <a name="response-head-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-header -->

借用第一个匹配字段的值，不存在时返回空 optional。

### `riwo::http::response_head::has_header` <a name="response-head-has-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-has-header -->

检查是否存在指定名称的字段。

### `riwo::http::response_head::contains_header` <a name="response-head-contains-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-contains-header -->

等价的字段存在性检查，忽略字段名大小写。

### `riwo::http::response_head::set_header` <a name="response-head-set-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-set-header -->

用一个值替换所有同名字段，保留第一个匹配项的位置。

### `riwo::http::response_head::add_header` <a name="response-head-add-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-add-header -->

追加一条字段行，保留此前的同名字段值。

### `riwo::http::response_head::erase_header` <a name="response-head-erase-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-erase-header -->

删除所有匹配字段，返回当前头对象以支持链式调用。

### `riwo::http::response_head::unset_header` <a name="response-head-unset-header"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-unset-header -->

对所给名称执行与 erase_header() 等价的操作。

### `riwo::http::response_head::set_cookie` <a name="response-head-set-cookie"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-set-cookie -->

根据名称与值添加响应 Cookie，仍可保留其他 Set-Cookie 字段行。

### `riwo::http::response_head::set_cookie` <a name="response-head-set-cookie-2"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-set-cookie-2 -->

将带属性的 response_cookie 序列化到响应字段。

### `riwo::http::response_head::content_type` <a name="response-head-content-type"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-content-type -->

借用第一个 Content-Type 字段值。

### `riwo::http::response_head::content_length` <a name="response-head-content-length"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-content-length -->

将第一个 Content-Length 值解析为无符号十进制数，缺失或无效时返回空 optional。

### `riwo::http::response_head::location` <a name="response-head-location"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-location -->

字段存在时借用第一个 Location 值。

### `riwo::http::response_head::is_informational` <a name="response-head-is-informational"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-informational -->

检查数字状态码是否小于 200。

### `riwo::http::response_head::is_success` <a name="response-head-is-success"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-success -->

检查数字状态码是否在 200 至 299。

### `riwo::http::response_head::is_redirection` <a name="response-head-is-redirection"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-redirection -->

检查数字状态码是否在 300 至 399。

### `riwo::http::response_head::is_client_error` <a name="response-head-is-client-error"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-client-error -->

检查数字状态码是否在 400 至 499。

### `riwo::http::response_head::is_server_error` <a name="response-head-is-server-error"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-server-error -->

检查数字状态码是否至少为 500。

### `riwo::http::response_head::allows_body` <a name="response-head-allows-body"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-allows-body -->

用状态码判断是否允许消息体。对 HEAD 等交换还要考虑请求方法。

### `riwo::http::response_head::is_error` <a name="response-head-is-error"></a>

<!-- signature:riwo.http.protocol.response-head.response-head-is-error -->

检查数字状态码是否至少为 400。

## 错误 <a name="errors"></a>

写入字段时由 fields 校验。Content-Length 缺失或无效时返回空 optional。

## 参见 <a name="related"></a>

另见 [`riwo::http::response_head`](server-api.md#response-head)、[`riwo::http::status`](status.md#status) 和 [协议事件与动作](protocol-events.md)。
