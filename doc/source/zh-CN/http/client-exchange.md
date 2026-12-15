## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/client/exchange.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

客户端交换通过 `request_body()` 与 `reply_body()` 提供单次请求的写入器与响应读取器。需要流式上传时，写完请求体并结束写入器，再调用 `wait_reply()` 等待响应头并读取响应体。调用 `release_duplex()` 成功后，流由返回的通道接管。

## 公开声明 <a name="declarations"></a>

### `basic_client_exchange` <a name="members-basic-client-exchange"></a>

#### `riwo::http::basic_client_exchange::executor_type` <a name="runtime-client-exchange-basic-client-exchange-executor-type"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_client_exchange::executor_t` <a name="runtime-client-exchange-basic-client-exchange-executor-t"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_client_exchange::body_reader_t` <a name="runtime-client-exchange-basic-client-exchange-body-reader-t"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-body-reader-t -->

表示用于消费传入消息体的封装类型。

#### `riwo::http::basic_client_exchange::body_writer_t` <a name="runtime-client-exchange-basic-client-exchange-body-writer-t"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-body-writer-t -->

表示用于写入传出消息体的封装类型。

#### `riwo::http::basic_client_exchange::session_stream_ptr` <a name="runtime-client-exchange-basic-client-exchange-session-stream-ptr"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-session-stream-ptr -->

`std::shared_ptr<session_stream>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange -->

用给定的兼容执行器初始化对象。

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-2"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-2 -->

关联给定的共享会话流，并据此初始化交换状态。

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-3"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-3 -->

关联给定的共享会话流，并据此初始化交换状态。

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-4"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-4 -->

兼容时使用默认 Riwo 执行器初始化对象。

#### `riwo::http::basic_client_exchange::~basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-destroy-basic-client-exchange"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-destroy-basic-client-exchange -->

按 basic_client_exchange 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_client_exchange::basic_client_exchange` <a name="runtime-client-exchange-basic-client-exchange-5"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-5 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_client_exchange::operator =` <a name="runtime-client-exchange-basic-client-exchange-operator-assign"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_client_exchange::wait_reply` <a name="runtime-client-exchange-basic-client-exchange-wait-reply"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-wait-reply -->

等待最终响应头，访问响应数据前应检查返回错误。

#### `riwo::http::basic_client_exchange::release_duplex` <a name="runtime-client-exchange-basic-client-exchange-release-duplex"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-release-duplex -->

尝试在兼容握手之后从会话流取得双工通道。成功后通过该通道继续 I/O。

#### `riwo::http::basic_client_exchange::cancel` <a name="runtime-client-exchange-basic-client-exchange-cancel"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-cancel -->

请求取消交换对象关联的会话流。

#### `riwo::http::basic_client_exchange::request_body` <a name="runtime-client-exchange-basic-client-exchange-request-body"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-request-body -->

借用传出请求的写入器。发送完最后一块后应结束消息体。

#### `riwo::http::basic_client_exchange::reply_body` <a name="runtime-client-exchange-basic-client-exchange-reply-body"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-reply-body -->

借用传入响应的消息体读取器。

#### `riwo::http::basic_client_exchange::selected_protocol` <a name="runtime-client-exchange-basic-client-exchange-selected-protocol"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-selected-protocol -->

返回底层会话协商的 HTTP 版本。

#### `riwo::http::basic_client_exchange::capabilities` <a name="runtime-client-exchange-basic-client-exchange-capabilities"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-capabilities -->

返回关联会话流的能力。

#### `riwo::http::basic_client_exchange::get_executor` <a name="runtime-client-exchange-basic-client-exchange-get-executor"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-get-executor -->

返回与对象关联的执行器。

#### `riwo::http::basic_client_exchange::extension` <a name="runtime-client-exchange-basic-client-exchange-extension"></a>

<!-- signature:riwo.http.runtime.client-exchange.basic-client-exchange-extension -->

返回借用的协议扩展指针。流没有所请求的类型时返回空指针。

### 公开类型与自由函数 <a name="members-types-and-free-functions"></a>

#### `riwo::http::client_exchange` <a name="runtime-client-exchange-client-exchange"></a>

<!-- signature:riwo.http.runtime.client-exchange.client-exchange -->

使用默认执行器特化的 `basic_client_exchange`。

## 错误与生命周期 <a name="errors"></a>

完成令牌报告传输和协议错误。默认同步令牌 `use_sync_t` 在失败时抛出异常。借用的读写器引用只在交换对象仍有效且保持关联时有效。协议扩展指针为借用指针，可能为空。

## 相关页面 <a name="related"></a>

- [HTTP 传输层、会话与交换对象](transport-session-api.md)
- [HTTP 请求与响应](client-api.md)
- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 缓冲与流式客户端示例](client-example.md)
