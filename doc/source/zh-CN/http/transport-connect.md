## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/transport/connect_options.h>`
- `<riwo/http/transport/connector.h>`
- `<riwo/http/transport/negotiated_transport.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

在 `connect_request` 中设置目标、协议策略、代理与 TLS 参数。连接器返回协商的 HTTP 版本，并附带字节流、元数据和协商阶段已读出的字节。将流移交给会话时，一并传递 `initial_input`。

## 公开声明 <a name="declarations"></a>

### `proxy_type` <a name="members-proxy-type"></a>

#### `riwo::http::proxy_type::automatic` <a name="runtime-transport-connect-options-proxy-type-automatic"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-type-automatic -->

可能时根据已配置代理 URL 选择代理协议。

#### `riwo::http::proxy_type::http` <a name="runtime-transport-connect-options-proxy-type-http"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-type-http -->

按目标选择 HTTP 转发代理或隧道。

#### `riwo::http::proxy_type::socks5` <a name="runtime-transport-connect-options-proxy-type-socks5"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-type-socks5 -->

选择 SOCKS5 协商。

### `proxy_policy` <a name="members-proxy-policy"></a>

#### `riwo::http::proxy_policy::forward_proxy` <a name="runtime-transport-connect-options-proxy-policy-forward-proxy"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-forward-proxy -->

连接时使用的可选代理 URL。

#### `riwo::http::proxy_policy::type` <a name="runtime-transport-connect-options-proxy-policy-type"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-type -->

选择如何解释或覆盖代理协议。

#### `riwo::http::proxy_policy::use_environment` <a name="runtime-transport-connect-options-proxy-policy-use-environment"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-use-environment -->

允许从进程环境发现代理设置。

#### `riwo::http::proxy_policy::no_proxy` <a name="runtime-transport-connect-options-proxy-policy-no-proxy"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-no-proxy -->

直接连接并绕过代理所用的主机规则。

#### `riwo::http::proxy_policy::username` <a name="runtime-transport-connect-options-proxy-policy-username"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-username -->

提供给所选代理认证方式的可选用户名。

#### `riwo::http::proxy_policy::password` <a name="runtime-transport-connect-options-proxy-policy-password"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-password -->

提供给所选代理认证方式的可选密码。

#### `riwo::http::proxy_policy::authorization` <a name="runtime-transport-connect-options-proxy-policy-authorization"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.proxy-policy-authorization -->

HTTP 代理使用的可选显式认证值。

### `tls_policy` <a name="members-tls-policy"></a>

#### `riwo::http::tls_policy::certificate_authority_file` <a name="runtime-transport-connect-options-tls-policy-certificate-authority-file"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.tls-policy-certificate-authority-file -->

验证对端证书时使用的可选证书颁发机构文件。

#### `riwo::http::tls_policy::verify_peer` <a name="runtime-transport-connect-options-tls-policy-verify-peer"></a>

<!-- signature:riwo.http.runtime.transport-connect-options.tls-policy-verify-peer -->

启用对端证书验证，默认为 true。

### `connect_request` <a name="members-connect-request"></a>

#### `riwo::http::connect_request::scheme` <a name="runtime-transport-connector-connect-request-scheme"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-scheme -->

决定使用明文或 TLS 的目标 scheme。

#### `riwo::http::connect_request::host` <a name="runtime-transport-connector-connect-request-host"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-host -->

用于解析与连接协商的目标主机。

#### `riwo::http::connect_request::port` <a name="runtime-transport-connector-connect-request-port"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-port -->

提供给连接器的目标 TCP 端口。

#### `riwo::http::connect_request::protocols` <a name="runtime-transport-connector-connect-request-protocols"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-protocols -->

调用方允许或要求的 HTTP 版本。

#### `riwo::http::connect_request::proxy` <a name="runtime-transport-connector-connect-request-proxy"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-proxy -->

代理选择、绕过与认证策略。

#### `riwo::http::connect_request::tls` <a name="runtime-transport-connector-connect-request-tls"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-tls -->

TLS 连接的对端验证与信任策略。

#### `riwo::http::connect_request::deadline` <a name="runtime-transport-connector-connect-request-deadline"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-deadline -->

建立连接与协商的时间预算。

#### `riwo::http::connect_request::local_bind` <a name="runtime-transport-connector-connect-request-local-bind"></a>

<!-- signature:riwo.http.runtime.transport-connector.connect-request-local-bind -->

底层套接字的可选本地绑定设置。

### `basic_transport_connector` <a name="members-basic-transport-connector"></a>

#### `riwo::http::basic_transport_connector::executor_type` <a name="runtime-transport-connector-basic-transport-connector-executor-type"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_transport_connector::executor_t` <a name="runtime-transport-connector-basic-transport-connector-executor-t"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_transport_connector::result_t` <a name="runtime-transport-connector-basic-transport-connector-result-t"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-result-t -->

表示连接结果中所携带的协商传输类型。

#### `riwo::http::basic_transport_connector::connect_handler_t` <a name="runtime-transport-connector-basic-transport-connector-connect-handler-t"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-handler-t -->

接收错误码和协商后的传输的完成回调。

#### `riwo::http::basic_transport_connector::basic_transport_connector` <a name="runtime-transport-connector-basic-transport-connector"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector -->

按默认状态初始化 basic_transport_connector 对象。

#### `riwo::http::basic_transport_connector::~basic_transport_connector` <a name="runtime-transport-connector-basic-transport-connector-destroy-basic-transport-connector"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-destroy-basic-transport-connector -->

按 basic_transport_connector 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_transport_connector::get_executor` <a name="runtime-transport-connector-basic-transport-connector-get-executor"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-get-executor -->

返回与对象关联的执行器。

#### `riwo::http::basic_transport_connector::connect_sync` <a name="runtime-transport-connector-basic-transport-connector-connect-sync"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-sync -->

尝试同步协商，返回携带连接结果或错误的传输结果。

#### `riwo::http::basic_transport_connector::cancel` <a name="runtime-transport-connector-basic-transport-connector-cancel"></a>

<!-- signature:riwo.http.runtime.transport-connector.basic-transport-connector-cancel -->

按连接器后端契约请求取消。

### `basic_negotiated_transport` <a name="members-basic-negotiated-transport"></a>

#### `riwo::http::basic_negotiated_transport::stream` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-stream"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-stream -->

拥有已协商连接的字节流。移交传输时将它移入会话。

#### `riwo::http::basic_negotiated_transport::selected_protocol` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-selected-protocol"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-selected-protocol -->

协商选出的 HTTP 版本。

#### `riwo::http::basic_negotiated_transport::metadata` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-metadata"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-metadata -->

拥有该连接的端点、TLS 等元数据。

#### `riwo::http::basic_negotiated_transport::initial_input` <a name="runtime-transport-negotiated-transport-basic-negotiated-transport-initial-input"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-initial-input -->

拥有协商期间已读的字节，后续从传输读取前须先消费这些字节。

### 公开类型与自由函数 <a name="members-types-and-free-functions"></a>

#### `riwo::http::negotiated_transport` <a name="runtime-transport-negotiated-transport-negotiated-transport"></a>

<!-- signature:riwo.http.runtime.transport-negotiated-transport.negotiated-transport -->

使用默认执行器特化的 `basic_negotiated_transport`。

## 错误与生命周期 <a name="errors"></a>

建立连接与协商 HTTP 协议都可能失败。取用字节流前先检查连接器的错误结果。不实现同步连接的后端报告 `errc::operation_not_supported`。

## 相关页面 <a name="related"></a>

- [HTTP 传输层、会话与交换对象](transport-session-api.md)
- [HTTP 协议版本、功能开关与错误](protocol-api.md)
- [HTTP 自定义传输示例](transport-example.md)
- [HTTP 代理客户端示例](proxy-client-example.md)
