## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/server/tls.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

这些声明要求构建时启用 `RIWO_OPENSSL_SUPPORT`。使用证书链和私钥构造 TLS 上下文，然后传入服务端，或调用 `make_tls_acceptor()` 封装已有的接受器。TLS 接受器先完成握手，再提供协商后的传输。

## 公开声明 <a name="declarations"></a>

### `server_tls_config` <a name="members-server-tls-config"></a>

#### `riwo::http::server_tls_config` <a name="runtime-server-tls-server-tls-config"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config -->

TLS 监听器的证书、对端验证、协议与超时参数。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_config::certificate_chain_file` <a name="runtime-server-tls-server-tls-config-certificate-chain-file"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-certificate-chain-file -->

服务端证书链文件路径。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_config::private_key_file` <a name="runtime-server-tls-server-tls-config-private-key-file"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-private-key-file -->

服务端证书对应的私钥文件路径。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_config::certificate_authority_file` <a name="runtime-server-tls-server-tls-config-certificate-authority-file"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-certificate-authority-file -->

用于验证客户端证书的可选信任文件。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_config::protocols` <a name="runtime-server-tls-server-tls-config-protocols"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-protocols -->

配置 TLS ALPN 过程中的 HTTP 协议选择。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_config::handshake_timeout` <a name="runtime-server-tls-server-tls-config-handshake-timeout"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-handshake-timeout -->

服务端 TLS 握手的时间预算，默认 30 秒。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_config::verify_peer` <a name="runtime-server-tls-server-tls-config-verify-peer"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-config-verify-peer -->

启用时请求验证对端证书。需要构建时启用 OpenSSL 支持。

### `server_tls_context` <a name="members-server-tls-context"></a>

#### `riwo::http::server_tls_context` <a name="runtime-server-tls-server-tls-context"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context -->

拥有服务端 TLS 握手所用的已配置 Asio 上下文，由 OpenSSL 提供支持。

#### `riwo::http::server_tls_context::server_tls_context` <a name="runtime-server-tls-server-tls-context-2"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-2 -->

构造原生 TLS 上下文，加载证书链、私钥及验证设置。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_context::~server_tls_context` <a name="runtime-server-tls-server-tls-context-destroy-server-tls-context"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-destroy-server-tls-context -->

按 server_tls_context 的所有权契约释放对象持有的资源。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_context::native_context` <a name="runtime-server-tls-server-tls-context-native-context"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-native-context -->

返回借用的底层 Asio SSL 上下文可变引用。需要构建时启用 OpenSSL 支持。

#### `riwo::http::server_tls_context::config` <a name="runtime-server-tls-server-tls-context-config"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-config -->

返回借用的只读引用，指向初始化时使用的配置。需要构建时启用 OpenSSL 支持。

### 公开类型与自由函数 <a name="members-types-and-free-functions"></a>

#### `riwo::http::server_tls_context_ptr` <a name="runtime-server-tls-server-tls-context-ptr"></a>

<!-- signature:riwo.http.runtime.server-tls.server-tls-context-ptr -->

`std::shared_ptr<server_tls_context>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。需要构建时启用 OpenSSL 支持。

#### `riwo::http::make_tls_acceptor` <a name="runtime-server-tls-make-tls-acceptor"></a>

<!-- signature:riwo.http.runtime.server-tls.make-tls-acceptor -->

将接受器移入 TLS 封装，并共享被接受连接使用的 TLS 上下文。需要构建时启用 OpenSSL 支持。

## 错误与生命周期 <a name="errors"></a>

证书或私钥配置失败时，构造上下文可能抛出异常。握手失败由接受操作报告。应在开始并发接受连接之前修改通过 `native_context()` 借用的原生上下文。

## 相关页面 <a name="related"></a>

- [HTTP 请求处理与响应](server-api.md)
- [HTTP 传输层、会话与交换对象](transport-session-api.md)
- [HTTP TLS 服务端示例](https-server-example.md)
