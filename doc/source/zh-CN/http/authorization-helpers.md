这些辅助函数构造或解析 HTTP 授权字段值。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/http/protocol/authentication.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 {#behavior}

可用设置函数替换 fields 对象中的授权字段。解析成功只会得到凭据数据，应用仍应根据自身认证策略验证凭据。Basic 使用 Base64 表示，凭据应由传输层保护。

## 公开 API {#declarations}

### `riwo::http::basic_credentials` {#basic-credentials}

{{signature:riwo.http.protocol.authorization-helpers.basic-credentials}}

从 Basic 字段值解析得到的自有凭据对。

### `riwo::http::basic_credentials::username` {#basic-credentials-username}

{{signature:riwo.http.protocol.authorization-helpers.basic-credentials-username}}

解码后首个冒号之前的文本。

### `riwo::http::basic_credentials::password` {#basic-credentials-password}

{{signature:riwo.http.protocol.authorization-helpers.basic-credentials-password}}

解码后首个冒号之后的文本，其中还可以含有冒号。

### `riwo::http::make_basic_authorization` {#make-basic-authorization}

{{signature:riwo.http.protocol.authorization-helpers.make-basic-authorization}}

将用户名、冒号和密码编码为 Basic 字段值。用户名内不允许出现冒号。

### `riwo::http::make_bearer_authorization` {#make-bearer-authorization}

{{signature:riwo.http.protocol.authorization-helpers.make-bearer-authorization}}

返回 Bearer 方案和令牌。令牌为空或包含换行字符时拒绝。

### `riwo::http::parse_basic_authorization` {#parse-basic-authorization}

{{signature:riwo.http.protocol.authorization-helpers.parse-basic-authorization}}

按大小写不敏感方式检查 Basic 方案，再解码以首个冒号分隔的凭据对。

### `riwo::http::parse_bearer_authorization` {#parse-bearer-authorization}

{{signature:riwo.http.protocol.authorization-helpers.parse-bearer-authorization}}

按大小写不敏感方式检查 Bearer 方案，并返回拥有数据的令牌副本。

### `riwo::http::set_basic_authorization` {#set-basic-authorization}

{{signature:riwo.http.protocol.authorization-helpers.set-basic-authorization}}

替换 Authorization 字段；proxy 为 true 时替换 Proxy-Authorization，并写入 Basic 值。

### `riwo::http::set_bearer_authorization` {#set-bearer-authorization}

{{signature:riwo.http.protocol.authorization-helpers.set-bearer-authorization}}

替换 Authorization 字段；proxy 为 true 时替换 Proxy-Authorization，并写入 Bearer 值。

## 错误 {#errors}

凭据令牌无效时构造函数可能抛出 riwo::invalid_argument。方案不符或输入无效时，解析函数返回空 optional。

## 参见 {#related}

{{page:api.http.protocol}}
