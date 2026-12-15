使用 `riwo::http::protocol_policy` 指定客户端可以使用的协议版本。操作成功后查看协商出的版本和 HTTP 响应状态。操作失败时查看返回的 `riwo::error_code`。

## 头文件和 CMake <a name="header-and-cmake"></a>

协议版本声明在 `<riwo/http/version.h>` 中，选择策略声明在 `<riwo/http/protocol/policy.h>` 中，错误码和诊断类型声明在 `<riwo/http/error.h>` 中。查询已安装库编入的功能时，包含 `<riwo/http/cxx/configs.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 声明 <a name="declarations"></a>

### `riwo::http::protocol` <a name="protocol"></a>

`<riwo/http/version.h>`

```cpp
enum class protocol
{
	v1_0, v1_1, v1 = v1_1,
#if RIWO_HTTP_HTTP2_SUPPORT
	v2_0, v2 = v2_0
#endif //RIWO_HTTP_HTTP2_SUPPORT
};
```

使用此枚举表示通信所用的协议版本。例如，`reply.selected_protocol()` 返回连接选用的协议版本。

### `protocol::v1_0` <a name="protocol-v1-0"></a>

配置 HTTP/1 引擎或解释返回的协议版本时，表示 HTTP/1.0。

### `protocol::v1_1` <a name="protocol-v1-1"></a>

表示 HTTP/1.1，也是 HTTP/1 连接引擎的默认版本。

### `protocol::v1` <a name="protocol-v1"></a>

`protocol::v1_1` 的别名。二者值相同，在 `switch` 中选择其中一个作为分支即可。

### `protocol::v2_0` <a name="protocol-v2-0"></a>

表示 HTTP/2。仅在启用 `RIWO_HTTP_HTTP2_SUPPORT` 时声明。

### `protocol::v2` <a name="protocol-v2"></a>

`protocol::v2_0` 的别名，声明受同一个 HTTP/2 构建条件控制。

### `riwo::http::protocol_requirement` <a name="protocol-requirement"></a>

`<riwo/http/protocol/policy.h>`

```cpp
enum class protocol_requirement
{
	automatic, v1,
#if RIWO_HTTP_HTTP2_SUPPORT
	v2
#endif //RIWO_HTTP_HTTP2_SUPPORT
};
```

`automatic` 允许传输层选择符合条件的版本，`v1` 要求 HTTP/1。启用 HTTP/2 时，`v2` 要求 HTTP/2。这些值用于建立连接前的版本选择。

### `riwo::http::protocol_policy` <a name="protocol-policy"></a>

`<riwo/http/protocol/policy.h>`

```cpp
struct protocol_policy
{
	std::vector<protocol> preference {
#if RIWO_HTTP_HTTP2_SUPPORT
		protocol::v2,
#endif //RIWO_HTTP_HTTP2_SUPPORT
		protocol::v1_1
	};
	protocol_requirement requirement = protocol_requirement::automatic;
};
```

设置 `requirement` 限定协议，设置 `preference` 提供按优先级排序的候选版本。`requirement` 默认为 `automatic`。启用 HTTP/2 时，候选列表依次为 `protocol::v2` 和 `protocol::v1_1`；否则只含 `protocol::v1_1`。最终选择也受传输条件限制，例如采用默认设置的明文 HTTP 客户端在自动选择时使用 HTTP/1.1。

### `riwo::http::http2_available_v` <a name="http2-available"></a>

`<riwo/http/cxx/configs.h>`

<!-- signature:riwo.http.http2-available -->

该编译期布尔值表示库是否编入 HTTP/2。使用 `protocol::v2_0` 或 HTTP/2 专用类型的代码应放在对应的预处理条件内。构建 Riwo 时，`RIWO_HTTP2_SUPPORT=AUTO` 根据可用的 nghttp2 依赖确定结果。

### `gzip_available_v` <a name="gzip-available"></a>

`<riwo/http/cxx/configs.h>`

<!-- signature:riwo.http.gzip-available -->

该编译期布尔值表示 Riwo 是否编入 HTTP zlib 支持。构建时通过 `RIWO_HTTP_ZLIB_SUPPORT` CMake 选项启用。某次响应实际采用的内容编码由该响应决定。

### `riwo::http::errc` <a name="errc"></a>

`<riwo/http/error.h>`

<!-- signature:riwo.http.errc -->

表示 Riwo HTTP 实现报告的错误。将操作产生的错误与 `make_error_code(errc::...)` 比较即可识别具体失败原因。下方错误指南列出了全部 20 个命名错误码。

### `riwo::http::error_category()` <a name="error-category"></a>

`<riwo/http/error.h>`

<!-- signature:riwo.http.error-category -->

返回共享的 HTTP 错误类别引用，`name()` 为 `riwo::http`。HTTP 操作也可能返回来自底层传输或系统的错误。

### `riwo::http::make_error_code()` <a name="make-error-code"></a>

`<riwo/http/error.h>`

<!-- signature:riwo.http.make-error-code -->

返回由枚举对应的整数值和 `error_category()` 组成的错误码。调用该错误码的 `message()` 可取得说明。

### `riwo::http::error_info` <a name="error-info"></a>

`<riwo/http/error.h>`

```cpp
struct error_info
{
	error_code code {};
	error_scope scope = error_scope::application;

	optional<protocol> selected_protocol {};
	optional<int32_t> stream_id {};
	optional<uint32_t> wire_error_code {};

	request_delivery delivery = request_delivery::not_started;
	bool retryable = false;
};
```

流重置事件携带此诊断记录。HTTP/2 流重置时，引擎可以提供所选协议、流 ID 和对端的线路错误码。读取可选字段前应检查是否有值。

### `riwo::http::error_scope` <a name="error-scope"></a>

`<riwo/http/error.h>`

```cpp
enum class error_scope
{
	transport,
	negotiation,
	connection_protocol,
	stream_protocol,
	timeout,
	cancelled,
	application
};
```

标识故障发生的层次或原因。例如 `stream_protocol` 表示与流有关的协议错误，`connection_protocol` 表示与连接有关的协议错误。

### `riwo::http::request_delivery` <a name="request-delivery"></a>

`<riwo/http/error.h>`

```cpp
enum class request_delivery
{
	not_started,
	definitely_not_processed,
	possibly_processed
};
```

表示已知的请求投递状态。`possibly_processed` 表示对端可能已执行操作。客户端重试逻辑在此状态下排除重放，并另外检查重试策略以及请求体是否可以重新发送。

## 选择版本并检查结果 <a name="behavior"></a>

下例使用已构造的客户端，要求使用 HTTP/1 并等待响应头。`404` 等状态码也是有效的 HTTP 响应：先检查操作错误，再从响应中读取状态。后续读取响应体时，应单独检查读取结果。

```cpp
#include <riwo/http/client.h>
#include <iostream>

void inspect(riwo::http::client &client)
{
	namespace http = riwo::http;
	auto config = client.config();
	config.protocols.requirement = http::protocol_requirement::v1;
	client.set_config(std::move(config));

	riwo::error_code error;
	auto reply = client.get("http://127.0.0.1:8080/hello/Riwo", error);
	if( error == http::make_error_code(http::errc::negotiation_failed) )
	{
		std::cerr << "Protocol negotiation failed\n";
		return ;
	}
	if( error )
	{
		std::cerr << error.message() << '\n';
		return ;
	}
	if( reply.selected_protocol() == http::protocol::v1_1 )
		std::cout << "HTTP/1.1 ";
	std::cout << reply.status().code() << '\n';
}
```

## HTTP 错误码 <a name="errors"></a>

以下各项均为 `riwo::http::errc` 的成员。括号内是该成员在 Riwo HTTP 错误类别中的数值。比较完整错误码即可区分其他错误类别中的同值错误。

### 请求与响应的格式 <a name="message-errors"></a>

- `invalid_method` (1) 方法无效。检查调用方提供的方法标记。
- `invalid_status` (2) 状态码不适用于当前操作。例如 `inform()` 接受信息性状态码，并排除 `101 Switching Protocols`。
- `invalid_target` (3) 检查 URL 的协议、主机和请求目标。例如 HTTP 客户端会拒绝含片段标识的 URL。
- `invalid_field_name` (4) 检查首部字段名，以及协议或客户端是否保留了该字段。
- `invalid_field_value` (5) 结合上下文检查字段值。例如 HTTP/2 扩展 CONNECT 的协议值不能为空。
- `invalid_trailer` (6) 检查尾部字段是否符合消息分帧要求，且与声明的尾部字段一致。
- `invalid_cookie` (18) Cookie 解析失败。检查 Cookie 或 Set-Cookie 字段中的名称和值。

### 消息体分帧与大小限制 <a name="body-errors"></a>

- `header_limit_exceeded` (7) 首部块超出配置的限制。检查首部大小和适用的限制。
- `body_length_mismatch` (8) 消息体长度与声明不符。核对 Content-Length，以及结束写入前实际提交的字节数。
- `body_not_allowed` (9) 响应状态禁止带消息体，却指定了非空的消息体模式。选择消息体模式前先检查状态码。
- `request_body_closed` (10) 请求体已关闭。遇到这个错误码时，检查请求体何时结束或关闭。
- `buffer_limit_exceeded` (13) 缓冲操作超出限制。若是在缓冲响应时发生，检查 `max_buffered_body`，或分段读取响应。
- `unexpected_eof` (19) 输入结束时，协议引擎仍在等待数据。检查对端关闭时机和消息分帧。

### 协商与协议状态 <a name="state-errors"></a>

- `operation_in_progress` (11) 存在尚未完成的冲突操作。例如，第一次提交响应期间不能并行开始第二次响应。
- `operation_not_permitted` (12) 当前状态不允许该操作。例如同一个服务端交换已开始响应后，再次开始响应会得到此错误。
- `negotiation_failed` (14) 策略无法选出协议，或所需的握手失败。例如，客户端会拒绝空的协议优先级列表。
- `connection_protocol_error` (15) 协议错误涉及整个连接。检查连接级输入和诊断。
- `stream_protocol_error` (16) 协议错误涉及某条流。HTTP/2 流重置事件可以提供流 ID 和线路错误码。
- `operation_not_supported` (17) 所请求的能力不可用。例如，HTTP/1.0 序列化器不支持流式响应体。
- `invalid_protocol_action` (20) 协议引擎因角色或状态不符而拒绝动作。例如，在 HTTP/2 引擎上打开请求需要客户端角色，以及尚未使用的非零流标记。

## 参见 <a name="related"></a>

请求方法见 [`riwo::http::method`](method.md#method)，响应状态见 [`riwo::http::status`](status.md#status)，读取和更新头字段见 [fields 类](fields.md)。

[HTTP 客户端示例](client-example.md)选择协议策略并打印实际版本。[协议引擎示例](protocol-example.md)在客户端引擎与服务端引擎之间传递字节。[同步客户端示例](client-sync-example.md)分别检查发送请求与读取响应体产生的错误。HTTP/2 和 zlib 的构建开关见 [CMake 选项](../cmake/options-reference.md)。

## 协议选项与诊断 <a name="additional-protocol-declarations"></a>

### `riwo::http::core_concepts` <a name="core-concepts"></a>

<!-- signature:riwo.http.protocol.protocol-api.core-concepts -->

HTTP 签名中 [Core](../modules/core-index.md) C++ 约束的命名空间别名，例如 text_p 和 string_p。

### `RIWO_HTTP_SUPPORT` <a name="riwo-http-support"></a>

<!-- signature:riwo.http.protocol.protocol-api.riwo-http-support -->

标识已安装的 HTTP 组件，生成的头文件将其定义为 1。

### `RIWO_HTTP_HTTP2_SUPPORT` <a name="riwo-http-http2-support"></a>

<!-- signature:riwo.http.protocol.protocol-api.riwo-http-http2-support -->

声明条件为 `!defined(RIWO_HTTP_HTTP2_SUPPORT)`.

HTTP/2 接口的编译期开关。引用仅支持 HTTP/2 的类型时，用 `#if RIWO_HTTP_HTTP2_SUPPORT` 保护相关声明。

### `RIWO_HTTP_ZLIB_SUPPORT` <a name="riwo-http-zlib-support"></a>

<!-- signature:riwo.http.protocol.protocol-api.riwo-http-zlib-support -->

声明条件为 `!defined(RIWO_HTTP_ZLIB_SUPPORT)`.

gzip 支持的编译期开关，其取值来自构建时选定的 HTTP zlib 配置。

### `riwo::http::error_scope::transport` <a name="error-scope-transport"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-transport -->

建立连接、读取、写入或以其他方式使用传输层时失败。

### `riwo::http::error_scope::negotiation` <a name="error-scope-negotiation"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-negotiation -->

连接无法选择或建立所需 HTTP 协议。

### `riwo::http::error_scope::connection_protocol` <a name="error-scope-connection-protocol"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-connection-protocol -->

线路层故障作用于整个连接。

### `riwo::http::error_scope::stream_protocol` <a name="error-scope-stream-protocol"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-stream-protocol -->

线路层故障作用于单条流。

### `riwo::http::error_scope::timeout` <a name="error-scope-timeout"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-timeout -->

操作超过配置的时限。

### `riwo::http::error_scope::cancelled` <a name="error-scope-cancelled"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-cancelled -->

操作已取消。

### `riwo::http::error_scope::application` <a name="error-scope-application"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-application -->

表示应用处理失败或无更具体作用范围的诊断。

### `riwo::http::request_delivery::not_started` <a name="request-delivery-not-started"></a>

<!-- signature:riwo.http.protocol.protocol-api.request-delivery-not-started -->

尚未开始发送请求。

### `riwo::http::request_delivery::definitely_not_processed` <a name="request-delivery-definitely-not-processed"></a>

<!-- signature:riwo.http.protocol.protocol-api.request-delivery-definitely-not-processed -->

传输层或协议已判定请求一定没有被处理。

### `riwo::http::request_delivery::possibly_processed` <a name="request-delivery-possibly-processed"></a>

<!-- signature:riwo.http.protocol.protocol-api.request-delivery-possibly-processed -->

对端可能已处理该请求。决定能否重试时要保留这一区分。

### `riwo::http::error_info::code` <a name="error-info-code"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-code -->

操作错误码，可能来自 HTTP 类别或底层传输与系统类别。

### `riwo::http::error_info::scope` <a name="error-info-scope"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-scope -->

标明错误发生的阶段或层，默认值为 application。

### `riwo::http::error_info::selected_protocol` <a name="error-info-selected-protocol"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-selected-protocol -->

若失败前已选定协议，记录所用线路协议。

### `riwo::http::error_info::stream_id` <a name="error-info-stream-id"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-stream-id -->

协议能提供标识时，记录可选的线路流标识。

### `riwo::http::error_info::wire_error_code` <a name="error-info-wire-error-code"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-wire-error-code -->

来自对端或协议引擎的可选原生协议错误码。

### `riwo::http::error_info::delivery` <a name="error-info-delivery"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-delivery -->

记录请求是否已开始发送，以及对端是否可能已处理。

### `riwo::http::error_info::retryable` <a name="error-info-retryable"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-retryable -->

诊断提供的可重试提示；仍需结合投递状态、方法属性、请求体可重放性和客户端策略。

### `riwo::http::protocol_requirement::automatic` <a name="protocol-requirement-automatic"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-requirement-automatic -->

允许协商结合偏好列表和传输能力选出可用版本。

### `riwo::http::protocol_requirement::v1` <a name="protocol-requirement-v1"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-requirement-v1 -->

要求使用 HTTP/1 系列，偏好列表仍区分允许的 HTTP/1 版本。

### `riwo::http::protocol_requirement::v2` <a name="protocol-requirement-v2"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-requirement-v2 -->

声明条件为 `RIWO_HTTP_HTTP2_SUPPORT`.

编译时启用该功能后，可用此枚举项要求 HTTP/2。

### `riwo::http::protocol_policy::preference` <a name="protocol-policy-preference"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-policy-preference -->

候选版本的顺序。启用 HTTP/2 时默认优先选 HTTP/2，随后是 HTTP/1.1。

### `riwo::http::protocol_policy::requirement` <a name="protocol-policy-requirement"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-policy-requirement -->

将协商约束到指定协议系列，或允许自动选择。
