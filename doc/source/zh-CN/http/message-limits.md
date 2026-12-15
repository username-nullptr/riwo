用消息限制设定字节和数量预算，用 timeout_policy 控制客户端的等待时长。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/limits.h>`、`<riwo/http/timeout.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

HTTP 引擎会校验消息格式的大小；客户端和服务端操作也可限制缓存或丢弃的消息体。解压后的消息体还可有独立上限。

## 公开 API <a name="declarations"></a>

### `riwo::http::message_limits` <a name="message-limits"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits -->

协议解析和客户端、服务端消息体处理共用的一组值配置。

### `riwo::http::message_limits::max_start_line_size` <a name="message-limits-max-start-line-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-start-line-size -->

起始行字节上限，默认 8 KiB。

### `riwo::http::message_limits::max_field_name_size` <a name="message-limits-max-field-name-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-field-name-size -->

单个字段名的字节上限，默认 8 KiB。

### `riwo::http::message_limits::max_field_value_size` <a name="message-limits-max-field-value-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-field-value-size -->

单个字段值的字节上限，默认 16 KiB。

### `riwo::http::message_limits::max_header_list_size` <a name="message-limits-max-header-list-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-header-list-size -->

头字段列表总大小上限，默认 64 KiB。

### `riwo::http::message_limits::max_field_count` <a name="message-limits-max-field-count"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-field-count -->

字段数量上限，默认 100。

### `riwo::http::message_limits::max_body_size` <a name="message-limits-max-body-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-body-size -->

可选的消息体大小上限，空值表示没有设置这一项限制。

### `riwo::http::message_limits::max_buffered_body` <a name="message-limits-max-buffered-body"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-buffered-body -->

读取并缓存消息体时的字节上限，默认 8 MiB。

### `riwo::http::message_limits::max_discard_body` <a name="message-limits-max-discard-body"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-discard-body -->

消费并丢弃不需要的消息体时的字节上限，默认 1 MiB。

### `riwo::http::timeout_policy` <a name="timeout-policy"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy -->

客户端等待时长，单位为毫秒，并可设置总时限。

### `riwo::http::timeout_policy::connect` <a name="timeout-policy-connect"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-connect -->

连接阶段超时，默认 30 秒。

### `riwo::http::timeout_policy::header` <a name="timeout-policy-header"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-header -->

等待响应头的时限，默认 30 秒。

### `riwo::http::timeout_policy::body_idle` <a name="timeout-policy-body-idle"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-body-idle -->

消息体 I/O 两次进展之间的空闲等待上限，默认 30 秒。

### `riwo::http::timeout_policy::overall` <a name="timeout-policy-overall"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-overall -->

整个操作的可选总时限，默认未设置。

### `riwo::http::timeout_policy::pool_wait` <a name="timeout-policy-pool-wait"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-pool-wait -->

等待连接池容量的时限，默认 30 秒。

## 错误 <a name="errors"></a>

输入超过解析上限时，可返回 header_limit_exceeded。超过缓存或应用预算时可返回 buffer_limit_exceeded。超时通过操作的常规错误结果报告。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
