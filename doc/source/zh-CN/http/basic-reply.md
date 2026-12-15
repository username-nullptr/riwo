`riwo::http::basic_reply` 保存 HTTP 客户端返回的状态和响应头，并提供正文访问接口。先检查响应头，再选择适合的方式读取正文。

- [检查状态、响应头和协议](#response-metadata)
- [读取、保存或跳过正文](#body-transfer)
- [了解生命周期和所有权](#lifetime)

## 头文件与 CMake <a name="header-and-cmake"></a>

响应类型的头文件是 `<riwo/http/client/reply.h>`，客户端聚合头 `<riwo/http/client.h>` 也提供此类型。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 声明 <a name="declarations"></a>

### `riwo::http::basic_reply` <a name="reply"></a>

<!-- signature:riwo.http.reply -->

`basic_reply<Exec>` 可以移动。`basic_client<Exec>` 返回使用同一执行器类型的响应。默认构造函数在 `Exec` 支持时可用，它和只接收执行器的构造函数都创建空响应。客户端代码通常通过 `send()`、`get()` 或 `fetch()` 取得可读取的响应。

### `riwo::http::reply` <a name="reply-alias"></a>

<!-- signature:riwo.http.reply.alias -->

`reply` 是默认特化，使用 `asio::any_io_executor`。

### 成员类型 <a name="member-types"></a>

#### `riwo::http::reply_head` <a name="reply-head-alias"></a>

<!-- signature:riwo.http.reply.head-alias -->

[`riwo::http::response_head`](server-api.md#response-head) 的别名，用于保存状态和响应字段。

#### `executor_type` <a name="reply-executor-type"></a>

<!-- signature:riwo.http.reply.executor-type -->

传给 `basic_reply<Exec>` 的执行器类型 `Exec`。

#### `executor_t` <a name="reply-executor-t"></a>

<!-- signature:riwo.http.reply.executor-t -->

`executor_type` 的简写。

#### `status_t` <a name="reply-status-t"></a>

<!-- signature:riwo.http.reply.status-t -->

`http::status` 的别名。`status()` 返回此类型。

#### `body_reader_t` <a name="reply-body-reader-t"></a>

<!-- signature:riwo.http.reply.body-reader-t -->

使用响应执行器的 [`riwo::http::basic_body_reader`](body-api.md#body-reader) 特化。`body()` 返回该读取器的引用。

### 构造和生命周期 <a name="construction-and-lifetime"></a>

#### `basic_reply(executor)` <a name="reply-executor-constructor"></a>

<!-- signature:riwo.http.reply.executor-constructor -->

构造与传入执行器或兼容调度器关联的空响应。状态取响应头的默认值，与是否接收到响应无关。

#### `basic_reply()` <a name="reply-default-constructor"></a>

<!-- signature:riwo.http.reply.default-constructor -->

当 Riwo 默认执行器可用于 `executor_t` 时，构造与该默认执行器绑定的空响应。

#### `~basic_reply()` <a name="reply-destructor"></a>

<!-- signature:riwo.http.reply.destructor -->

释放该响应对其响应状态的所有权。使用 `body()`、`headers()` 或 `buffered_body()` 返回的借用结果时，须保持相应状态有效，直至操作完成。

#### `basic_reply(basic_reply&&)` <a name="reply-move-constructor"></a>

<!-- signature:riwo.http.reply.move-constructor -->

转移响应头、正文读取器、已缓冲字节及所有权状态。源对象重置为绑定原执行器的空响应，响应头恢复默认值，两个协议值均为 HTTP/1.1。

#### `operator=(basic_reply&&)` <a name="reply-move-assignment"></a>

<!-- signature:riwo.http.reply.move-assignment -->

替换当前响应，按移动构造的规则清空源对象，并返回 `*this`。自移动赋值没有效果。

### 响应元数据 <a name="response-metadata"></a>

#### `status()` <a name="status"></a>

<!-- signature:riwo.http.reply.status -->

按值返回 HTTP 状态。用 `status().code()` 获取数字状态码并决定是否处理响应正文。例如，客户端成功收到的响应也可能是 `404`。

#### `headers()` <a name="headers"></a>

<!-- signature:riwo.http.reply.headers -->

返回响应头的只读引用。可用 `headers().find_first("Content-Type")` 查询内容类型，再决定如何解析正文。尾部字段由正文读取器的 `trailers()` 取得。

#### `selected_protocol()` <a name="selected-protocol"></a>

<!-- signature:riwo.http.reply.selected-protocol -->

返回客户端为此次交换选用的协议，例如 `protocol::v1_1`，或启用 HTTP/2 支持时的 `protocol::v2`。

#### `http_version()` <a name="http-version"></a>

<!-- signature:riwo.http.reply.http-version -->

返回收到的响应所使用的 HTTP 版本。记录或检查线上响应的版本时使用此成员。

#### `get_executor()` <a name="get-executor"></a>

<!-- signature:riwo.http.reply.get-executor -->

按值返回关联的执行器。`executor_t` 和 `executor_type` 都表示模板参数 `Exec`。

### 正文访问与传输 <a name="body-transfer"></a>

#### `body()` <a name="body"></a>

<!-- signature:riwo.http.reply.body -->

返回对响应的 `body_reader_t` 的引用，该类型是 `basic_body_reader<executor_t>` 的别名。用 `read_some()` 读入自己的缓冲区，用 `discard()` 读完并丢弃剩余字节，到达 EOF 后用 `trailers()` 取得尾部字段。所有消费正文的操作共用同一个读取位置。

#### `buffered_body()` <a name="buffered-body"></a>

<!-- signature:riwo.http.reply.buffered-body -->

返回 `std::span<const std::byte>`，其字节由响应对象持有。在 `fetch()` 成功完成后使用。如果响应没有正文字节，返回的视图可以为空。`read_all()` 返回一个独立持有字节的向量，视图的内容保持原样。

#### `read_all()` <a name="read-all"></a>

<!-- signature:riwo.http.reply.read-all -->

从当前读取位置读到 EOF，并把持有字节的 `std::vector<std::byte>` 交给调用者。如果之前已调用 `body().read_some()`，向量只包含剩余的字节。每次调用都受配置中的缓冲上限约束。

#### `save_file(path)` <a name="save-file"></a>

<!-- signature:riwo.http.reply.save-file -->

把剩余正文流式写入指定路径，以 `uint64_t` 报告保存的字节数。此重载会以二进制模式创建文件或截断已有文件。如果目标文件只应保存成功响应的正文，请先检查 HTTP 状态。

#### `save_file(file)` <a name="save-file-stream"></a>

<!-- signature:riwo.http.reply.save-file-stream -->

把剩余正文流式写入 `file_sink` 接受的对象，例如移入的 `std::ofstream` 或借用的文件句柄。借用的文件必须保持有效，直到操作完成。结果为保存的字节数。

#### `cancel()` <a name="cancel"></a>

<!-- signature:riwo.http.reply.cancel -->

请求取消此响应的正文读取器。需要停止读取时调用。如果要继续接收完正文并忽略内容，可调用 `body().discard()` 并检查操作结果。

## 详细说明 <a name="behavior"></a>

要在收到响应头后立即处理，可调用 `send()` 或 `get()`。先检查状态和响应头。小正文可用 `read_all()`，下载文件可用 `save_file()`，逐块解析可用 `body().read_some()`。

如果需要等整段正文到齐再完成请求，调用 `fetch()`。调用成功后，响应对象持有收集到的字节，读取器停在 EOF。用 `buffered_body()` 访问这些字节。如果响应对象离开作用域后仍需使用正文，将字节复制到自己的存储中。

### 接收并检查响应 <a name="read-a-reply"></a>

此同步示例调用 `get()`，分别处理请求和正文读取可能出现的 I/O 错误。如果应用只接受特定的成功状态，可在 `get()` 后检查 `reply.status().code()`，决定将正文作为结果还是错误消息读取。[运行同步示例](client-sync-example.md)

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

在协程内等待请求和读取时，两个 I/O 步骤都可传入 `riwo::use_awaitable`。[协程客户端示例](client-awaitable-example.md)

### 分块处理大正文 <a name="read-in-chunks"></a>

在读取循环中复用一个非空缓冲区。把缓冲区传给 `body().read_some()` 并检查操作错误。先消费缓冲区开头的 `result.bytes` 个字节，再检查 `result.eof`，因为最后一次成功读取可能同时返回字节和 EOF。异步读取时，缓冲区要保持有效，直到该次读取完成。

以下同步循环统计本地示例服务端 `/stream` 路由返回的字节数。需要解析或转换流时，可以用对每块数据的处理替换计数。

```cpp
riwo::http::client client;
auto reply = client.get("http://127.0.0.1:8080/stream");
std::array<std::byte,4096> buffer {};
uint64_t received = 0;

for(;;)
{
	const auto result = reply.body().read_some(riwo::buffer(buffer));
	received += result.bytes;
	if( result.eof )
		break;
}
auto trailers = reply.body().trailers();
```

无需正文时，可以用 `body().discard()` 读完并丢弃数据。如果丢弃的字节数超过 `reply_limits.max_discard_body`，此操作报告 `http::errc::buffer_limit_exceeded`。下载到文件时，`save_file()` 流式写入文件，无需把整段正文放入缓冲区。[文件传输示例](client-file-example.md)

### 所有权与生命周期 <a name="lifetime"></a>

使用 `headers()` 和 `body()` 返回的引用，或 `buffered_body()` 返回的视图时，需保持响应对象有效。移动响应对象后，应从目标对象重新取得引用或视图。`read_all()` 成功返回的向量独立持有字节。

请保持响应对象有效，直到作用于它的异步操作完成。在同一读取器上，每次读取、丢弃、保存或获取尾部字段完成后，再启动下一次操作。异步操作使用关联的执行器。

## 错误处理 <a name="errors"></a>

通过完成令牌处理 I/O 失败。同步调用省略令牌时，失败会抛出异常。传入 `error_code` 左值可显式取得错误。成功接收响应后，再检查 HTTP 状态。`save_file()` 写入失败时，目标路径可能留下部分写入的文件。

如果收集正文会超过 `client_config::reply_limits.max_buffered_body`，`read_all()` 和 `fetch()` 会报告 `http::errc::buffer_limit_exceeded`。默认上限为 8 MiB。使用 `error_code` 令牌时，`read_all()` 可能返回出错前已收集的字节。只有错误码表明操作成功时，才将这些字节作为完整正文使用。收集正文时读取位置会向前移动，因此遇到可能很大的正文，应在开始读取前选择流式处理。

读取器已有挂起的操作时，启动第二个操作会报告 `http::errc::operation_in_progress`。到达 EOF 前调用 `trailers()` 会报告 `http::errc::operation_not_permitted`。[HTTP 错误码](protocol-api.md#errc)

## 相关文档 <a name="related"></a>

- [`riwo::http::basic_client::send`](basic-client.md#client-send)
- [`riwo::http::basic_client::fetch`](basic-client.md#client-fetch)
- [`riwo::http::request`](request.md#request)
- [HTTP 缓冲与流式客户端示例](client-example.md)
- [HTTP 客户端文件传输示例](client-file-example.md)
