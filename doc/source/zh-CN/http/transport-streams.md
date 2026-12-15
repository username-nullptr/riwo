## 头文件和 CMake {#header-and-cmake}

按所用的接口包含下列头文件。

- `<riwo/http/transport/byte_stream.h>`
- `<riwo/http/transport/connection.h>`
- `<riwo/http/transport/metadata.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 {#behavior}

`basic_byte_stream` 隐藏具体传输实现，并保留执行器类型。`capabilities()` 与 `metadata()` 可用于判断是否支持同步 I/O 和取消。抽象 `connection` 接口适合实现传输后端。自定义实现通过声明的回调报告传输计数和错误。

## 公开声明 {#declarations}

### 概念约束 {#members-concept-constraints}

#### `riwo::http::concepts::byte_stream_model` {#runtime-transport-byte-stream-concepts-byte-stream-model}

{{signature:riwo.http.runtime.transport-byte-stream.concepts-byte-stream-model}}

要求执行器以及异步读取、写入与关闭操作，还要求 noexcept 取消与打开状态查询。

### `basic_byte_stream` {#members-basic-byte-stream}

#### `riwo::http::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream}}

保留执行器类型和可选传输能力的仅移动类型擦除字节流。

#### `riwo::http::basic_byte_stream::executor_type` {#runtime-transport-byte-stream-basic-byte-stream-executor-type}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-executor-type}}

表示此接口使用的执行器类型。

#### `riwo::http::basic_byte_stream::executor_t` {#runtime-transport-byte-stream-basic-byte-stream-executor-t}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-executor-t}}

executor_type 的别名。

#### `riwo::http::basic_byte_stream::io_handler_t` {#runtime-transport-byte-stream-basic-byte-stream-io-handler-t}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-io-handler-t}}

接收错误码和已传输字节数的完成回调。

#### `riwo::http::basic_byte_stream::close_handler_t` {#runtime-transport-byte-stream-basic-byte-stream-close-handler-t}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-close-handler-t}}

接收错误码的完成回调。

#### `riwo::http::basic_byte_stream::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-2}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-2}}

将提供的兼容模型移入类型擦除封装。

#### `riwo::http::basic_byte_stream::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-3}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-3}}

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_byte_stream::operator =` {#runtime-transport-byte-stream-basic-byte-stream-operator-assign}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-operator-assign}}

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::basic_byte_stream::basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-4}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-4}}

创建未关联传输的空封装。

#### `riwo::http::basic_byte_stream::~basic_byte_stream` {#runtime-transport-byte-stream-basic-byte-stream-destroy-basic-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-destroy-basic-byte-stream}}

按 basic_byte_stream 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_byte_stream::read_some` {#runtime-transport-byte-stream-basic-byte-stream-read-some}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-read-some}}

开始异步读取到调用方缓冲区。可少于请求字节数，应保持缓冲区有效直至完成。

#### `riwo::http::basic_byte_stream::write` {#runtime-transport-byte-stream-basic-byte-stream-write}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-write}}

开始写入给定字节，并同时交付传输计数与错误码。

#### `riwo::http::basic_byte_stream::read_some_sync` {#runtime-transport-byte-stream-basic-byte-stream-read-some-sync}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-read-some-sync}}

在后端支持时同步读取可用字节，并通过 error_code 报告错误。

#### `riwo::http::basic_byte_stream::write_sync` {#runtime-transport-byte-stream-basic-byte-stream-write-sync}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-write-sync}}

后端支持时同步写入字节。使用字节数前应检查错误。

#### `riwo::http::basic_byte_stream::close` {#runtime-transport-byte-stream-basic-byte-stream-close}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-close}}

开始关闭传输，并通过回调报告结果。

#### `riwo::http::basic_byte_stream::cancel` {#runtime-transport-byte-stream-basic-byte-stream-cancel}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-cancel}}

向传输后端请求取消。

#### `riwo::http::basic_byte_stream::capabilities` {#runtime-transport-byte-stream-basic-byte-stream-capabilities}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-capabilities}}

返回封装后端报告的属性，包括同步操作支持。

#### `riwo::http::basic_byte_stream::metadata` {#runtime-transport-byte-stream-basic-byte-stream-metadata}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-metadata}}

返回封装后端提供的传输元数据快照。

#### `riwo::http::basic_byte_stream::is_open` {#runtime-transport-byte-stream-basic-byte-stream-is-open}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-is-open}}

返回传输实现报告的打开状态。

#### `riwo::http::basic_byte_stream::get_executor` {#runtime-transport-byte-stream-basic-byte-stream-get-executor}

{{signature:riwo.http.runtime.transport-byte-stream.basic-byte-stream-get-executor}}

返回与对象关联的执行器。

### 公开类型与自由函数 {#members-types-and-free-functions}

#### `riwo::http::byte_stream` {#runtime-transport-byte-stream-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.byte-stream}}

使用默认执行器特化的 `basic_byte_stream`。

#### `riwo::http::make_byte_stream` {#runtime-transport-byte-stream-make-byte-stream}

{{signature:riwo.http.runtime.transport-byte-stream.make-byte-stream}}

将模型移入字节流封装，并保留其执行器类型。

#### `riwo::http::connection_ptr` {#runtime-transport-connection-connection-ptr}

{{signature:riwo.http.runtime.transport-connection.connection-ptr}}

`std::shared_ptr<connection>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

### `connection` {#members-connection}

#### `riwo::http::connection` {#runtime-transport-connection-connection}

{{signature:riwo.http.runtime.transport-connection.connection}}

虚拟传输后端接口，用于连接、传递字节、关闭及报告端点。

#### `riwo::http::connection::executor_type` {#runtime-transport-connection-connection-executor-type}

{{signature:riwo.http.runtime.transport-connection.connection-executor-type}}

表示此接口使用的执行器类型。

#### `riwo::http::connection::executor_t` {#runtime-transport-connection-connection-executor-t}

{{signature:riwo.http.runtime.transport-connection.connection-executor-t}}

executor_type 的别名。

#### `riwo::http::connection::io_handler_t` {#runtime-transport-connection-connection-io-handler-t}

{{signature:riwo.http.runtime.transport-connection.connection-io-handler-t}}

接收错误码和已传输字节数的完成回调。

#### `riwo::http::connection::close_handler_t` {#runtime-transport-connection-connection-close-handler-t}

{{signature:riwo.http.runtime.transport-connection.connection-close-handler-t}}

接收错误码的完成回调。

#### `riwo::http::connection::endpoint_t` {#runtime-transport-connection-connection-endpoint-t}

{{signature:riwo.http.runtime.transport-connection.connection-endpoint-t}}

表示传输地址使用的 TCP 套接字端点类型。

#### `riwo::http::connection::timeout_t` {#runtime-transport-connection-connection-timeout-t}

{{signature:riwo.http.runtime.transport-connection.connection-timeout-t}}

表示传输超时使用的时长类型。

#### `riwo::http::connection::connection` {#runtime-transport-connection-connection-2}

{{signature:riwo.http.runtime.transport-connection.connection-2}}

按默认状态初始化 connection 对象。

#### `riwo::http::connection::~connection` {#runtime-transport-connection-connection-destroy-connection}

{{signature:riwo.http.runtime.transport-connection.connection-destroy-connection}}

按 connection 的所有权契约释放对象持有的资源。

#### `riwo::http::connection::connect_sync` {#runtime-transport-connection-connection-connect-sync}

{{signature:riwo.http.runtime.transport-connection.connection-connect-sync}}

尝试连接到指定主机和端口，通过 error_code 报告结果。默认实现报告 `errc::operation_not_supported`。

#### `riwo::http::connection::connect_async` {#runtime-transport-connection-connection-connect-async}

{{signature:riwo.http.runtime.transport-connection.connection-connect-async}}

尝试连接到指定主机和端口，通过回调报告结果。默认实现报告 operation_not_supported。

#### `riwo::http::connection::read_some` {#runtime-transport-connection-connection-read-some}

{{signature:riwo.http.runtime.transport-connection.connection-read-some}}

开始异步读取到调用方缓冲区。可少于请求字节数，应保持缓冲区有效直至完成。

#### `riwo::http::connection::write` {#runtime-transport-connection-connection-write}

{{signature:riwo.http.runtime.transport-connection.connection-write}}

开始写入给定字节，并同时交付传输计数与错误码。

#### `riwo::http::connection::write` {#runtime-transport-connection-connection-write-2}

{{signature:riwo.http.runtime.transport-connection.connection-write-2}}

通过后端的分散写入钩子写入缓冲区序列。

#### `riwo::http::connection::read_some_sync` {#runtime-transport-connection-connection-read-some-sync}

{{signature:riwo.http.runtime.transport-connection.connection-read-some-sync}}

在后端支持时同步读取可用字节，并通过 error_code 报告错误。

#### `riwo::http::connection::write_sync` {#runtime-transport-connection-connection-write-sync}

{{signature:riwo.http.runtime.transport-connection.connection-write-sync}}

后端支持时同步写入字节。使用字节数前应检查错误。

#### `riwo::http::connection::close` {#runtime-transport-connection-connection-close}

{{signature:riwo.http.runtime.transport-connection.connection-close}}

开始关闭传输，并通过回调报告结果。

#### `riwo::http::connection::cancel` {#runtime-transport-connection-connection-cancel}

{{signature:riwo.http.runtime.transport-connection.connection-cancel}}

向传输后端请求取消。

#### `riwo::http::connection::set_read_timeout` {#runtime-transport-connection-connection-set-read-timeout}

{{signature:riwo.http.runtime.transport-connection.connection-set-read-timeout}}

后端实现时设置或清除读取超时。基类实现会忽略该设置。

#### `riwo::http::connection::set_write_timeout` {#runtime-transport-connection-connection-set-write-timeout}

{{signature:riwo.http.runtime.transport-connection.connection-set-write-timeout}}

后端实现时设置或清除写入超时。基类实现会忽略该设置。

#### `riwo::http::connection::get_executor` {#runtime-transport-connection-connection-get-executor}

{{signature:riwo.http.runtime.transport-connection.connection-get-executor}}

返回与对象关联的执行器。

#### `riwo::http::connection::is_open` {#runtime-transport-connection-connection-is-open}

{{signature:riwo.http.runtime.transport-connection.connection-is-open}}

返回传输实现报告的打开状态。

#### `riwo::http::connection::remote_endpoint` {#runtime-transport-connection-connection-remote-endpoint}

{{signature:riwo.http.runtime.transport-connection.connection-remote-endpoint}}

后端提供时返回远端端点。默认实现报告 operation_not_supported。

#### `riwo::http::connection::local_endpoint` {#runtime-transport-connection-connection-local-endpoint}

{{signature:riwo.http.runtime.transport-connection.connection-local-endpoint}}

后端提供时返回本地端点。默认实现报告 operation_not_supported。

#### `riwo::http::connection::write_span` {#runtime-transport-connection-connection-write-span}

{{signature:riwo.http.runtime.transport-connection.connection-write-span}}

缓冲区序列的后端钩子。基类实现先将内容复制到一个自有缓冲区再写入。

### `transport_capabilities` {#members-transport-capabilities}

#### `riwo::http::transport_capabilities` {#runtime-transport-metadata-transport-capabilities}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities}}

独立于 HTTP 消息分帧的传输 I/O 支持标志。

#### `riwo::http::transport_capabilities::synchronous` {#runtime-transport-metadata-transport-capabilities-synchronous}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities-synchronous}}

表示传输是否支持同步 I/O。

#### `riwo::http::transport_capabilities::cancellable` {#runtime-transport-metadata-transport-capabilities-cancellable}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities-cancellable}}

表示传输能否取消操作。

#### `riwo::http::transport_capabilities::secure` {#runtime-transport-metadata-transport-capabilities-secure}

{{signature:riwo.http.runtime.transport-metadata.transport-capabilities-secure}}

表示传输已受到安全保护。

### `transport_metadata` {#members-transport-metadata}

#### `riwo::http::transport_metadata` {#runtime-transport-metadata-transport-metadata}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata}}

拥有端点信息与协商传输属性的快照。

#### `riwo::http::transport_metadata::local_endpoint` {#runtime-transport-metadata-transport-metadata-local-endpoint}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-local-endpoint}}

本地端点的可选文本表示。

#### `riwo::http::transport_metadata::remote_endpoint` {#runtime-transport-metadata-transport-metadata-remote-endpoint}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-remote-endpoint}}

对端端点的可选文本表示。

#### `riwo::http::transport_metadata::tls` {#runtime-transport-metadata-transport-metadata-tls}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-tls}}

此传输上已启用 TLS 时为 true。

#### `riwo::http::transport_metadata::alpn` {#runtime-transport-metadata-transport-metadata-alpn}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-alpn}}

通过 ALPN 协商的可选协议标识符。

#### `riwo::http::transport_metadata::attributes` {#runtime-transport-metadata-transport-metadata-attributes}

{{signature:riwo.http.runtime.transport-metadata.transport-metadata-attributes}}

拥有后端提供的额外元数据值。

## 错误与生命周期 {#errors}

同步操作可能报告 operation_not_supported。异步读写期间应保持调用方缓冲区有效，除非具体重载说明已复制数据。空字节流封装不代表已打开的连接。

## 相关页面 {#related}

- {{page:api.http.transport}}
- {{page:api.http.protocol}}
- {{page:http.example.transport}}
