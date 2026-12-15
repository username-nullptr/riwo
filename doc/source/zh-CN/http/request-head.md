request_head 保存协议引擎请求的起始行数据和字段。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/http/protocol/request_head.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 {#behavior}

提交 open_request_action 前，应设置方法和实际目标。引擎会结合版本和目标形式序列化请求，消息体大小与帧格式由 body_spec 单独描述。查找字段时忽略 ASCII 大小写。

## 公开 API {#declarations}

### `riwo::http::request_head` {#request-head}

{{signature:riwo.http.protocol.request-head.request-head}}

保存请求路由元数据与字段行的值对象。

### `riwo::http::request_head::method` {#request-head-method}

{{signature:riwo.http.protocol.request-head.request-head-method}}

请求方法，默认为 GET。

### `riwo::http::request_head::url` {#request-head-url}

{{signature:riwo.http.protocol.request-head.request-head-url}}

已解析或提供的 URL；没有显式字段时，主机和方案访问器还会查询此 URL。

### `riwo::http::request_head::scheme` {#request-head-scheme}

{{signature:riwo.http.protocol.request-head.request-head-scheme}}

显式方案，已设置时优先于 URL 方案。

### `riwo::http::request_head::authority` {#request-head-authority}

{{signature:riwo.http.protocol.request-head.request-head-authority}}

host() 优先返回的 authority。

### `riwo::http::request_head::target` {#request-head-target}

{{signature:riwo.http.protocol.request-head.request-head-target}}

请求目标文本，默认为一个斜杠。

### `riwo::http::request_head::headers` {#request-head-headers}

{{signature:riwo.http.protocol.request-head.request-head-headers}}

请求自有的可修改字段集合。

### `riwo::http::request_head::connect_protocol` {#request-head-connect-protocol}

{{signature:riwo.http.protocol.request-head.request-head-connect-protocol}}

扩展 CONNECT 的可选协议名称。

### `riwo::http::request_head::upgrade_protocol` {#request-head-upgrade-protocol}

{{signature:riwo.http.protocol.request-head.request-head-upgrade-protocol}}

请求升级的可选协议名称。

### `riwo::http::request_head::header` {#request-head-header}

{{signature:riwo.http.protocol.request-head.request-head-header}}

借用第一个匹配字段的值，不存在时返回空 optional。

### `riwo::http::request_head::has_header` {#request-head-has-header}

{{signature:riwo.http.protocol.request-head.request-head-has-header}}

检查是否存在指定名称的字段。

### `riwo::http::request_head::contains_header` {#request-head-contains-header}

{{signature:riwo.http.protocol.request-head.request-head-contains-header}}

等价的字段存在性检查，忽略字段名大小写。

### `riwo::http::request_head::set_header` {#request-head-set-header}

{{signature:riwo.http.protocol.request-head.request-head-set-header}}

用一个值替换所有同名字段，保留第一个匹配项的位置。

### `riwo::http::request_head::add_header` {#request-head-add-header}

{{signature:riwo.http.protocol.request-head.request-head-add-header}}

追加一条字段行，保留此前的同名字段值。

### `riwo::http::request_head::erase_header` {#request-head-erase-header}

{{signature:riwo.http.protocol.request-head.request-head-erase-header}}

删除所有匹配字段，返回当前头对象以支持链式调用。

### `riwo::http::request_head::unset_header` {#request-head-unset-header}

{{signature:riwo.http.protocol.request-head.request-head-unset-header}}

对所给名称执行与 erase_header() 等价的操作。

### `riwo::http::request_head::add_cookie` {#request-head-add-cookie}

{{signature:riwo.http.protocol.request-head.request-head-add-cookie}}

向请求 Cookie 字段追加一个名称和值，返回请求头。

### `riwo::http::request_head::set_cookies` {#request-head-set-cookies}

{{signature:riwo.http.protocol.request-head.request-head-set-cookies}}

把提供的 Cookie 对序列化到 Cookie 字段。空 span 会删除该字段。

### `riwo::http::request_head::add_cookie` {#request-head-add-cookie-2}

{{signature:riwo.http.protocol.request-head.request-head-add-cookie-2}}

解析当前 Cookie 字段，追加传入的 Cookie 对，再序列化更新后的列表。

### `riwo::http::request_head::content_type` {#request-head-content-type}

{{signature:riwo.http.protocol.request-head.request-head-content-type}}

借用第一个 Content-Type 字段值。

### `riwo::http::request_head::content_length` {#request-head-content-length}

{{signature:riwo.http.protocol.request-head.request-head-content-length}}

将第一个 Content-Length 值解析为无符号十进制数。缺失或无效时返回空 optional。

### `riwo::http::request_head::host` {#request-head-host}

{{signature:riwo.http.protocol.request-head.request-head-host}}

按 authority、Host 字段、URL 主机的优先顺序借用主机文本。

### `riwo::http::request_head::path` {#request-head-path}

{{signature:riwo.http.protocol.request-head.request-head-path}}

优先借用显式请求目标，其次 URL 路径，最后回退为斜杠。

### `riwo::http::request_head::is_http` {#request-head-is-http}

{{signature:riwo.http.protocol.request-head.request-head-is-http}}

检查方案是否为 http，先检查显式方案，再检查 URL。

### `riwo::http::request_head::is_https` {#request-head-is-https}

{{signature:riwo.http.protocol.request-head.request-head-is-https}}

按与 is_http() 相同的优先顺序检查方案是否为 https。

### `riwo::http::request_head::is_upgrade` {#request-head-is-upgrade}

{{signature:riwo.http.protocol.request-head.request-head-is-upgrade}}

检查是否设置了升级协议字段。

## 错误 {#errors}

修改字段时，fields 校验字段名称与值。Content-Length 的十进制值无效时返回空 optional；序列化过程还会校验请求。

## 参见 {#related}

{{page:api.http.protocol}}
