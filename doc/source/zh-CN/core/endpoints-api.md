`tcp_endpoint_wrapper` 和 `udp_endpoint_wrapper` 可以通过地址、端口或地址选择值构造 Asio Endpoint。包装类型按值保存 Endpoint，并通过转换、解引用和箭头运算符访问它。

## 头文件与 CMake {#header-and-cmake}

包含 `<riwo/core/asio/endpoint.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 {#declarations}

```cpp
riwo::tcp_endpoint_wrapper endpoint(riwo::ip_type::v4, 8080);
service.bind({riwo::ip_type::v4, 8080});
```

仅传地址的构造函数会将端口设为零。当前 `ip_type::loopback` 始终选择 IPv4 回环地址，包括用于通用协议包装类型时。

Endpoint 绑定的完整用法见 [HTTP 服务器示例]({{page:http.example.server}}) 和 [WebSocket 服务器示例]({{page:websocket.example.server}})。

### 选择 IP 地址 {#ip-address-selection}

#### `ip_type` {#ip-type}

{{signature:riwo.core.asio.ip-type}}

选择地址构造函数使用的地址。`v4` 选择 IPv4 任意地址，`v6` 选择 IPv6 任意地址，`loopback` 选择 IPv4 回环地址。

#### `v4` {#ip-type-v4}

{{signature:riwo.core.asio.ip-type-v4}}

选择 IPv4 任意地址。

#### `v6` {#ip-type-v6}

{{signature:riwo.core.asio.ip-type-v6}}

选择 IPv6 任意地址。

#### `loopback` {#ip-type-loopback}

{{signature:riwo.core.asio.ip-type-loopback}}

选择 IPv4 回环地址。

### Endpoint 类型 {#endpoint-types}

#### `basic_endpoint_wrapper<Protocol>` {#basic-endpoint-wrapper}

{{signature:riwo.core.asio.basic-endpoint-wrapper}}

包装 `asio::ip::basic_endpoint<Protocol>`。公开成员 `value` 保存 Endpoint。构造函数接受地址和可选端口、`ip_type` 和可选端口，或底层 Endpoint 可接受的参数。

#### `protocol_t` {#basic-endpoint-protocol-type}

{{signature:riwo.core.asio.basic-endpoint-protocol-type}}

表示模板参数中的协议类型。

#### `endpoint_t` {#basic-endpoint-type}

{{signature:riwo.core.asio.basic-endpoint-type}}

表示包装类型中保存的 Asio Endpoint 类型。

#### `tcp_endpoint_wrapper` {#tcp-endpoint-wrapper}

{{signature:riwo.core.asio.tcp-endpoint-wrapper}}

`basic_endpoint_wrapper` 的 TCP 特化。

#### `udp_endpoint_wrapper` {#udp-endpoint-wrapper}

{{signature:riwo.core.asio.udp-endpoint-wrapper}}

`basic_endpoint_wrapper` 的 UDP 特化。

### 构造 Endpoint {#endpoint-constructors}

#### `默认构造函数` {#basic-endpoint-default-constructor}

{{signature:riwo.core.asio.basic-endpoint-default-constructor}}

默认构造底层 Endpoint。

#### `通过地址和端口构造` {#basic-endpoint-address-port-constructor}

{{signature:riwo.core.asio.basic-endpoint-address-port-constructor}}

解析地址并使用指定端口构造 Endpoint。地址必须能被 Asio 地址解析器识别。

#### `通过地址构造` {#basic-endpoint-address-constructor}

{{signature:riwo.core.asio.basic-endpoint-address-constructor}}

解析地址并将端口设为零。需要指定监听端口或目标端口时使用双参数重载。

#### `通过 ip_type 和端口构造` {#basic-endpoint-ip-type-port-constructor}

{{signature:riwo.core.asio.basic-endpoint-ip-type-port-constructor}}

`v4` 使用 IPv4 任意地址，`v6` 使用 IPv6 任意地址，`loopback` 使用 IPv4 回环地址，然后设置指定端口。

#### `通过 ip_type 构造` {#basic-endpoint-ip-type-constructor}

{{signature:riwo.core.asio.basic-endpoint-ip-type-constructor}}

根据 `type` 选择地址，并将端口设为零。

#### `转发 Endpoint 构造参数` {#basic-endpoint-forwarding-constructor}

{{signature:riwo.core.asio.basic-endpoint-forwarding-constructor}}

使用 `endpoint_t` 接受的参数构造底层 Endpoint。传入两个参数时，第二个参数会先转换为 `uint16_t`。

#### `转换为 endpoint_t &` {#basic-endpoint-mutable-conversion}

{{signature:riwo.core.asio.basic-endpoint-mutable-conversion}}

通过引用转换提供对已存 Endpoint 的可变访问。

#### `转换为 const endpoint_t &` {#basic-endpoint-const-conversion}

{{signature:riwo.core.asio.basic-endpoint-const-conversion}}

通过引用转换提供对已存 Endpoint 的只读访问。

#### `operator*` {#basic-endpoint-dereference}

{{signature:riwo.core.asio.basic-endpoint-dereference}}

返回已存 Endpoint 的可变引用。

#### `operator->` {#basic-endpoint-arrow}

{{signature:riwo.core.asio.basic-endpoint-arrow}}

返回已存 Endpoint 的指针，可使用 `->` 访问 Endpoint 成员。

## 行为 {#behavior}

包装类型拥有自己的 `endpoint_t` 值。复制包装类型会复制 Endpoint。通过 `operator*()`、`operator->()` 或可变引用转换修改 Endpoint 时，会直接修改该包装对象保存的值。向只读接口传递 Endpoint 时，可使用 const 引用转换。

地址构造函数使用 `asio::ip::make_address` 解析文本。`ip_type` 构造函数会为 `v4` 或 `v6` 选择任意地址，为 `loopback` 选择 IPv4 回环地址。省略端口时使用零端口。转发构造函数委托给 `endpoint_t`，传入两个参数时，Riwo 会先将第二个参数转换为 `uint16_t`。

## 错误与约束 {#errors}

地址字符串无效时，遵循 `asio::ip::make_address` 的错误行为并报告 `std::system_error`。转发构造函数接受的参数组合及失败行为与底层 Asio Endpoint 相同。双参数转发构造会将第二个参数收窄为 `uint16_t`，如果截断会导致错误，应在构造前验证数值。

## 相关文档 {#related}

- {{page:http.example.server}}
- {{page:websocket.example.server}}
- {{page:api.core.execution-scheduling}}
