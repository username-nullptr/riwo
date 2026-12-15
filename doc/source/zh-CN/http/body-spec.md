body_spec 告诉协议引擎如何分帧消息体。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/body_spec.h>`、`<riwo/http/protocol/capabilities.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

长度已知时用 known()，发送时决定分帧时用 streaming()，使用 head() 表示无消息体的 HEAD 响应所对应的表示长度。尾字段声明与实际发送的尾字段分开。

## 公开 API <a name="declarations"></a>

### `riwo::http::body_spec::trailer_spec` <a name="body-spec-trailer-spec"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-trailer-spec -->

可以在消息体后发送的字段名称。

### `riwo::http::body_spec::trailer_spec::names` <a name="body-spec-trailer-spec-names"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-trailer-spec-names -->

消息分帧时需要声明的尾字段名称序列。

### `riwo::http::operator==` <a name="operator-equals"></a>

<!-- signature:riwo.http.protocol.body-spec.operator-equals -->

比较已存储的尾字段名称列表。

### `riwo::http::body_spec::mode` <a name="body-spec-mode"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode -->

标识消息体描述适用的长度规则和尾字段规则。

### `riwo::http::body_spec::mode::empty` <a name="body-spec-mode-empty"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-empty -->

表示没有消息体字节的消息。

### `riwo::http::body_spec::mode::known_length` <a name="body-spec-mode-known-length"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-known-length -->

表示长度已知的消息体。

### `riwo::http::body_spec::mode::streaming` <a name="body-spec-mode-streaming"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-streaming -->

表示没有预先声明总长度、分次提供内容的消息体。

### `riwo::http::body_spec::mode::head` <a name="body-spec-mode-head"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-mode-head -->

表示包含表示长度、但无消息体字节的 HEAD 响应。

### `riwo::http::body_spec::body_spec` <a name="body-spec-body-spec"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-body-spec -->

复制模式、已存储的长度与尾字段名称。

### `riwo::http::body_spec::operator =` <a name="body-spec-assign"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-assign -->

用副本替换当前描述。

### `riwo::http::body_spec::body_spec` <a name="body-spec-body-spec-2"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-body-spec-2 -->

移动已存储的消息体描述和尾字段名称。

### `riwo::http::body_spec::operator =` <a name="body-spec-assign-2"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-assign-2 -->

移动传入的值以替换当前描述。

### `riwo::http::body_spec::empty` <a name="body-spec-empty"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-empty -->

构造没有消息体载荷的描述。

### `riwo::http::body_spec::known` <a name="body-spec-known"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-known -->

设置消息体总字节数和声明的尾字段名称。

### `riwo::http::body_spec::streaming` <a name="body-spec-streaming"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-streaming -->

描述流式载荷，尾字段名称可选。

### `riwo::http::body_spec::head` <a name="body-spec-head"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-head -->

为空 HEAD 响应提供对应的表示长度。

### `riwo::http::body_spec::type` <a name="body-spec-type"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-type -->

返回已配置的消息体模式。

### `riwo::http::body_spec::length` <a name="body-spec-length"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-length -->

返回已知长度模式或 HEAD 模式的配置长度。流式或空模式不设置此值。

### `riwo::http::body_spec::trailers` <a name="body-spec-trailers"></a>

<!-- signature:riwo.http.protocol.body-spec.body-spec-trailers -->

借用对象中的尾字段名称配置。

### `riwo::http::stream_capabilities` <a name="stream-capabilities"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities -->

描述当前流模式的可用能力。未提供能力时各标志默认均为 false。

### `riwo::http::stream_capabilities::trailers` <a name="stream-capabilities-trailers"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-trailers -->

表示支持尾字段。

### `riwo::http::stream_capabilities::full_duplex` <a name="stream-capabilities-full-duplex"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-full-duplex -->

表示在流级别支持同时读取与写入。

### `riwo::http::stream_capabilities::tunnel` <a name="stream-capabilities-tunnel"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-tunnel -->

表示该流支持隧道。

### `riwo::http::stream_capabilities::extended_connect` <a name="stream-capabilities-extended-connect"></a>

<!-- signature:riwo.http.protocol.body-spec.stream-capabilities-extended-connect -->

表示该流可使用扩展 CONNECT。

## 错误 <a name="errors"></a>

接收尾字段的工厂函数会校验字段名称。名称无效、忽略大小写后重复，或使用 `Content-Length`、`Transfer-Encoding`、`Host`、`Trailer` 等禁止的字段名时，会抛出 `riwo::invalid_argument`。动作与消息体模式冲突、实际字节数与已声明长度不符，或所选协议缺少所需能力时，协议动作也可能失败。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
