## 头文件和 CMake {#header-and-cmake}

按所用的接口包含下列头文件。

- `<riwo/http/transport/connect_options.h>`
- `<riwo/http/transport/connector.h>`
- `<riwo/http/transport/negotiated_transport.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 {#behavior}

在 `connect_request` 中设置目标、协议策略、代理与 TLS 参数。连接器返回协商的 HTTP 版本，并附带字节流、元数据和协商阶段已读出的字节。将流移交给会话时，一并传递 `initial_input`。

## 公开声明 {#declarations}

### `proxy_type` {#members-proxy-type}

#### `riwo::http::proxy_type::automatic` {#runtime-transport-connect-options-proxy-type-automatic}

{{signature:riwo.http.runtime.transport-connect-options.proxy-type-automatic}}

可能时根据已配置代理 URL 选择代理协议。

#### `riwo::http::proxy_type::http` {#runtime-transport-connect-options-proxy-type-http}

{{signature:riwo.http.runtime.transport-connect-options.proxy-type-http}}

按目标选择 HTTP 转发代理或隧道。

#### `riwo::http::proxy_type::socks5` {#runtime-transport-connect-options-proxy-type-socks5}

{{signature:riwo.http.runtime.transport-connect-options.proxy-type-socks5}}

选择 SOCKS5 协商。

### `proxy_policy` {#members-proxy-policy}

#### `riwo::http::proxy_policy::forward_proxy` {#runtime-transport-connect-options-proxy-policy-forward-proxy}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-forward-proxy}}

连接时使用的可选代理 URL。

#### `riwo::http::proxy_policy::type` {#runtime-transport-connect-options-proxy-policy-type}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-type}}

选择如何解释或覆盖代理协议。

#### `riwo::http::proxy_policy::use_environment` {#runtime-transport-connect-options-proxy-policy-use-environment}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-use-environment}}

允许从进程环境发现代理设置。

#### `riwo::http::proxy_policy::no_proxy` {#runtime-transport-connect-options-proxy-policy-no-proxy}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-no-proxy}}

直接连接并绕过代理所用的主机规则。

#### `riwo::http::proxy_policy::username` {#runtime-transport-connect-options-proxy-policy-username}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-username}}

提供给所选代理认证方式的可选用户名。

#### `riwo::http::proxy_policy::password` {#runtime-transport-connect-options-proxy-policy-password}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-password}}

提供给所选代理认证方式的可选密码。

#### `riwo::http::proxy_policy::authorization` {#runtime-transport-connect-options-proxy-policy-authorization}

{{signature:riwo.http.runtime.transport-connect-options.proxy-policy-authorization}}

HTTP 代理使用的可选显式认证值。

### `tls_policy` {#members-tls-policy}

#### `riwo::http::tls_policy::certificate_authority_file` {#runtime-transport-connect-options-tls-policy-certificate-authority-file}

{{signature:riwo.http.runtime.transport-connect-options.tls-policy-certificate-authority-file}}

验证对端证书时使用的可选证书颁发机构文件。

#### `riwo::http::tls_policy::verify_peer` {#runtime-transport-connect-options-tls-policy-verify-peer}

{{signature:riwo.http.runtime.transport-connect-options.tls-policy-verify-peer}}

启用对端证书验证，默认为 true。

### `connect_request` {#members-connect-request}

#### `riwo::http::connect_request::scheme` {#runtime-transport-connector-connect-request-scheme}

{{signature:riwo.http.runtime.transport-connector.connect-request-scheme}}

决定使用明文或 TLS 的目标 scheme。

#### `riwo::http::connect_request::host` {#runtime-transport-connector-connect-request-host}

{{signature:riwo.http.runtime.transport-connector.connect-request-host}}

用于解析与连接协商的目标主机。

#### `riwo::http::connect_request::port` {#runtime-transport-connector-connect-request-port}

{{signature:riwo.http.runtime.transport-connector.connect-request-port}}

提供给连接器的目标 TCP 端口。

#### `riwo::http::connect_request::protocols` {#runtime-transport-connector-connect-request-protocols}

{{signature:riwo.http.runtime.transport-connector.connect-request-protocols}}

调用方允许或要求的 HTTP 版本。

#### `riwo::http::connect_request::proxy` {#runtime-transport-connector-connect-request-proxy}

{{signature:riwo.http.runtime.transport-connector.connect-request-proxy}}

代理选择、绕过与认证策略。

#### `riwo::http::connect_request::tls` {#runtime-transport-connector-connect-request-tls}

{{signature:riwo.http.runtime.transport-connector.connect-request-tls}}

TLS 连接的对端验证与信任策略。

#### `riwo::http::connect_request::deadline` {#runtime-transport-connector-connect-request-deadline}

{{signature:riwo.http.runtime.transport-connector.connect-request-deadline}}

建立连接与协商的时间预算。

#### `riwo::http::connect_request::local_bind` {#runtime-transport-connector-connect-request-local-bind}

{{signature:riwo.http.runtime.transport-connector.connect-request-local-bind}}

底层套接字的可选本地绑定设置。

### `basic_transport_connector` {#members-basic-transport-connector}

#### `riwo::http::basic_transport_connector::executor_type` {#runtime-transport-connector-basic-transport-connector-executor-type}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-type}}

表示此接口使用的执行器类型。

#### `riwo::http::basic_transport_connector::executor_t` {#runtime-transport-connector-basic-transport-connector-executor-t}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-executor-t}}

executor_type 的别名。

#### `riwo::http::basic_transport_connector::result_t` {#runtime-transport-connector-basic-transport-connector-result-t}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-result-t}}

表示连接结果中所携带的协商传输类型。

#### `riwo::http::basic_transport_connector::connect_handler_t` {#runtime-transport-connector-basic-transport-connector-connect-handler-t}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-handler-t}}

接收错误码和协商后的传输的完成回调。

#### `riwo::http::basic_transport_connector::basic_transport_connector` {#runtime-transport-connector-basic-transport-connector}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector}}

按默认状态初始化 basic_transport_connector 对象。

#### `riwo::http::basic_transport_connector::~basic_transport_connector` {#runtime-transport-connector-basic-transport-connector-destroy-basic-transport-connector}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-destroy-basic-transport-connector}}

按 basic_transport_connector 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_transport_connector::get_executor` {#runtime-transport-connector-basic-transport-connector-get-executor}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-get-executor}}

返回与对象关联的执行器。

#### `riwo::http::basic_transport_connector::connect_sync` {#runtime-transport-connector-basic-transport-connector-connect-sync}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-connect-sync}}

尝试同步协商，返回携带连接结果或错误的传输结果。

#### `riwo::http::basic_transport_connector::cancel` {#runtime-transport-connector-basic-transport-connector-cancel}

{{signature:riwo.http.runtime.transport-connector.basic-transport-connector-cancel}}

按连接器后端契约请求取消。

### `basic_negotiated_transport` {#members-basic-negotiated-transport}

#### `riwo::http::basic_negotiated_transport::stream` {#runtime-transport-negotiated-transport-basic-negotiated-transport-stream}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-stream}}

拥有已协商连接的字节流。移交传输时将它移入会话。

#### `riwo::http::basic_negotiated_transport::selected_protocol` {#runtime-transport-negotiated-transport-basic-negotiated-transport-selected-protocol}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-selected-protocol}}

协商选出的 HTTP 版本。

#### `riwo::http::basic_negotiated_transport::metadata` {#runtime-transport-negotiated-transport-basic-negotiated-transport-metadata}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-metadata}}

拥有该连接的端点、TLS 等元数据。

#### `riwo::http::basic_negotiated_transport::initial_input` {#runtime-transport-negotiated-transport-basic-negotiated-transport-initial-input}

{{signature:riwo.http.runtime.transport-negotiated-transport.basic-negotiated-transport-initial-input}}

拥有协商期间已读的字节，后续从传输读取前须先消费这些字节。

### 公开类型与自由函数 {#members-types-and-free-functions}

#### `riwo::http::negotiated_transport` {#runtime-transport-negotiated-transport-negotiated-transport}

{{signature:riwo.http.runtime.transport-negotiated-transport.negotiated-transport}}

使用默认执行器特化的 `basic_negotiated_transport`。

## 错误与生命周期 {#errors}

建立连接与协商 HTTP 协议都可能失败。取用字节流前先检查连接器的错误结果。不实现同步连接的后端报告 `errc::operation_not_supported`。

## 相关页面 {#related}

- {{page:api.http.transport}}
- {{page:api.http.protocol}}
- {{page:http.example.transport}}
- {{page:http.example.proxy-client}}
