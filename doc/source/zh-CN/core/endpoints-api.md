`tcp_endpoint_wrapper` 和 `udp_endpoint_wrapper` 可以通过地址、端口或地址选择值构造 Asio Endpoint。包装类型按值保存 Endpoint，并通过转换、解引用和箭头运算符访问它。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/asio/endpoint.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 <a name="declarations"></a>

```cpp
riwo::tcp_endpoint_wrapper endpoint(riwo::ip_type::v4, 8080);
service.bind({riwo::ip_type::v4, 8080});
```

仅传地址的构造函数会将端口设为零。当前 `ip_type::loopback` 始终选择 IPv4 回环地址，包括用于通用协议包装类型时。

Endpoint 绑定的完整用法见 [HTTP 服务器示例](../http/server-example.md) 和 [WebSocket 服务器示例](../websocket/server-example.md)。

### 选择 IP 地址 <a name="ip-address-selection"></a>

#### `ip_type` <a name="ip-type"></a>

<!-- signature:riwo.core.asio.ip-type -->

选择地址构造函数使用的地址。`v4` 选择 IPv4 任意地址，`v6` 选择 IPv6 任意地址，`loopback` 选择 IPv4 回环地址。

#### `v4` <a name="ip-type-v4"></a>

<!-- signature:riwo.core.asio.ip-type-v4 -->

选择 IPv4 任意地址。

#### `v6` <a name="ip-type-v6"></a>

<!-- signature:riwo.core.asio.ip-type-v6 -->

选择 IPv6 任意地址。

#### `loopback` <a name="ip-type-loopback"></a>

<!-- signature:riwo.core.asio.ip-type-loopback -->

选择 IPv4 回环地址。

### Endpoint 类型 <a name="endpoint-types"></a>

#### `basic_endpoint_wrapper<Protocol>` <a name="basic-endpoint-wrapper"></a>

<!-- signature:riwo.core.asio.basic-endpoint-wrapper -->

包装 `asio::ip::basic_endpoint<Protocol>`。公开成员 `value` 保存 Endpoint。构造函数接受地址和可选端口、`ip_type` 和可选端口，或底层 Endpoint 可接受的参数。

#### `protocol_t` <a name="basic-endpoint-protocol-type"></a>

<!-- signature:riwo.core.asio.basic-endpoint-protocol-type -->

表示模板参数中的协议类型。

#### `endpoint_t` <a name="basic-endpoint-type"></a>

<!-- signature:riwo.core.asio.basic-endpoint-type -->

表示包装类型中保存的 Asio Endpoint 类型。

#### `tcp_endpoint_wrapper` <a name="tcp-endpoint-wrapper"></a>

<!-- signature:riwo.core.asio.tcp-endpoint-wrapper -->

`basic_endpoint_wrapper` 的 TCP 特化。

#### `udp_endpoint_wrapper` <a name="udp-endpoint-wrapper"></a>

<!-- signature:riwo.core.asio.udp-endpoint-wrapper -->

`basic_endpoint_wrapper` 的 UDP 特化。

### 构造 Endpoint <a name="endpoint-constructors"></a>

#### `默认构造函数` <a name="basic-endpoint-default-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-default-constructor -->

默认构造底层 Endpoint。

#### `通过地址和端口构造` <a name="basic-endpoint-address-port-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-address-port-constructor -->

解析地址并使用指定端口构造 Endpoint。地址必须能被 Asio 地址解析器识别。

#### `通过地址构造` <a name="basic-endpoint-address-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-address-constructor -->

解析地址并将端口设为零。需要指定监听端口或目标端口时使用双参数重载。

#### `通过 ip_type 和端口构造` <a name="basic-endpoint-ip-type-port-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-ip-type-port-constructor -->

`v4` 使用 IPv4 任意地址，`v6` 使用 IPv6 任意地址，`loopback` 使用 IPv4 回环地址，然后设置指定端口。

#### `通过 ip_type 构造` <a name="basic-endpoint-ip-type-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-ip-type-constructor -->

根据 `type` 选择地址，并将端口设为零。

#### `转发 Endpoint 构造参数` <a name="basic-endpoint-forwarding-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-forwarding-constructor -->

使用 `endpoint_t` 接受的参数构造底层 Endpoint。传入两个参数时，第二个参数会先转换为 `uint16_t`。

#### `转换为 endpoint_t &` <a name="basic-endpoint-mutable-conversion"></a>

<!-- signature:riwo.core.asio.basic-endpoint-mutable-conversion -->

通过引用转换提供对已存 Endpoint 的可变访问。

#### `转换为 const endpoint_t &` <a name="basic-endpoint-const-conversion"></a>

<!-- signature:riwo.core.asio.basic-endpoint-const-conversion -->

通过引用转换提供对已存 Endpoint 的只读访问。

#### `operator*` <a name="basic-endpoint-dereference"></a>

<!-- signature:riwo.core.asio.basic-endpoint-dereference -->

返回已存 Endpoint 的可变引用。

#### `operator->` <a name="basic-endpoint-arrow"></a>

<!-- signature:riwo.core.asio.basic-endpoint-arrow -->

返回已存 Endpoint 的指针，可使用 `->` 访问 Endpoint 成员。

## 行为 <a name="behavior"></a>

包装类型拥有自己的 `endpoint_t` 值。复制包装类型会复制 Endpoint。通过 `operator*()`、`operator->()` 或可变引用转换修改 Endpoint 时，会直接修改该包装对象保存的值。向只读接口传递 Endpoint 时，可使用 const 引用转换。

地址构造函数使用 `asio::ip::make_address` 解析文本。`ip_type` 构造函数会为 `v4` 或 `v6` 选择任意地址，为 `loopback` 选择 IPv4 回环地址。省略端口时使用零端口。转发构造函数委托给 `endpoint_t`，传入两个参数时，Riwo 会先将第二个参数转换为 `uint16_t`。

## 错误与约束 <a name="errors"></a>

地址字符串无效时，遵循 `asio::ip::make_address` 的错误行为并报告 `std::system_error`。转发构造函数接受的参数组合及失败行为与底层 Asio Endpoint 相同。双参数转发构造会将第二个参数收窄为 `uint16_t`，如果截断会导致错误，应在构造前验证数值。

## 相关文档 <a name="related"></a>

- [HTTP 服务端示例](../http/server-example.md)
- [WebSocket echo 服务端示例](../websocket/server-example.md)
- [执行调度函数](execution-scheduling-api.md)
