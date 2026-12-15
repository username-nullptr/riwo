## 概述 <a name="overview"></a>

HTTP 请求体和响应体通过 reader、writer、source、sink 对象流式传输。应用可以转发或保存大型消息体，而不必把整个内容收集到内存中。

## 头文件和 CMake <a name="header-and-cmake"></a>

按需包含 `<riwo/http/body/reader.h>`、`<riwo/http/body/writer.h>` 或 `<riwo/http/body/source.h>`。文件适配器声明在 `<riwo/http/body/file.h>` 中。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 行为 <a name="behavior"></a>

## 声明 <a name="declarations"></a>

以下条目逐项说明公开的读取器、写入器、来源和接收器声明。

## 消息体读取器 <a name="readers"></a>

### `riwo::http::basic_body_reader` <a name="body-reader"></a>

<!-- signature:riwo.http.body-reader -->

读取器消费传入的消息体。它不可复制、不可移动，外层对象引用共享的读取状态。使用 `read_some()` 将数据写入调用方提供的可变缓冲区。结果包含本次读取的字节数以及是否到达 EOF。读取成功时可能返回零字节且 `eof == false`，因此应继续读取直到 EOF。容量为零的缓冲区无法推进读取。

### `basic_body_reader::read_some()` <a name="reader-read-some"></a>

<!-- signature:riwo.http.body-reader.read-some -->

异步完成前，缓冲区必须保持可写。完成结果为 `body_read_result`；使用结果前先检查 `error_code`。

### `body_read_result` <a name="body-read-result"></a>

<!-- signature:riwo.http.body-read-result -->

`bytes` 是写入缓冲区的字节数。完整消息体消费完毕时 `eof` 为真。

### `basic_body_reader::discard()` <a name="reader-discard"></a>

<!-- signature:riwo.http.body-reader.discard -->

消费未读的消息体和尾部字段，但不保留消息体数据。拒绝或忽略请求体、同时又希望连接到达可复用消息边界时，可以调用该操作。取消或传输错误会通过完成结果报告。

### `basic_body_reader::trailers()` <a name="reader-trailers"></a>

<!-- signature:riwo.http.body-reader.trailers -->

等待消息体被读取或丢弃后返回尾部字段。应在消费完消息体后调用。即使 `body_spec::streaming()` 声明了某个尾部字段，实际接收的消息也可能不包含该字段。

### `body_reader` <a name="body-reader-alias"></a>

<!-- signature:riwo.http.body-reader.alias -->

`basic_body_reader` 的默认执行器特化。

## 消息体写入器 <a name="writers"></a>

### `riwo::http::basic_body_writer` <a name="body-writer"></a>

<!-- signature:riwo.http.body-writer -->

写入器发送流式请求体或响应体。它是共享写入状态的不可复制、不可移动外观对象。可以调用零次或多次 `write()`，最后调用一次 `finish()` 结束消息体并可选发送尾部字段。每次写入都会借用缓冲区，直至完成处理器运行。分离式完成令牌没有可依赖的完成生命周期屏障，因此会复制输入数据。

### `basic_body_writer::write()` <a name="writer-write"></a>

<!-- signature:riwo.http.body-writer.write -->

完成后返回已接受的字节数。传输失败、取消或写入器已结束时会报告错误。异步操作完成前不要复用或释放缓冲区。

### `basic_body_writer::finish()` <a name="writer-finish"></a>

<!-- signature:riwo.http.body-writer.finish -->

结束消息体，并可附加尾部字段。尾部字段必须符合 `body_spec` 的声明。重复调用 finish 或结束后继续写入会报告操作错误。

### `body_writer` <a name="body-writer-alias"></a>

<!-- signature:riwo.http.body-writer.alias -->

`basic_body_writer` 的默认执行器特化。

## Source 与 Sink <a name="sources"></a>

### 消息体 Source 概念 <a name="source-model"></a>

<!-- signature:riwo.http.body-source-model -->

消息体 source 提供 `size()`、`replayable()`、`read_some()`、`rewind()` 和 `cancel()`。长度未知时，`size()` 返回空 optional。重试或重定向需要重新发送消息体时，source 必须可重放且能够成功 rewind。文件 source 还可以提供 `finish()`，在最后一次读取后报告延迟发生的 I/O 错误。

### `memory_body_source` <a name="memory-source"></a>

<!-- signature:riwo.http.memory-body-source -->

从 vector 或 buffer 构造时会自行持有字节。它可重放并报告确切长度。`rewind()` 会重置读取位置。source 会复制输入缓冲区的数据，因此构造完成后调用方即可释放原缓冲区。

### `file_body_source` <a name="file-source"></a>

<!-- signature:riwo.http.file-body-source -->

从路径、C++ 文件流或 C `FILE*` 读取。路径和 owned file 形式会持有文件资源。`borrowed_file()` 形式引用调用方提供的流或 `FILE*`，它们必须比 source 活得更久。读取或 finish 阶段都可能发现文件错误，因此应检查最终操作结果。

### `file_span` <a name="file-span"></a>

<!-- signature:riwo.http.file-span -->

指定 file source 的起始字节偏移和最大长度。它通过 `optional<file_span>` 按值传入，本身不持有文件。

### `file_sink` <a name="file-sink"></a>

<!-- signature:riwo.http.file-sink -->

将消息体字节写入路径、流或 C 文件。路径形式在 prepare 时打开目标。借用的流必须比 sink 活得更久。只有 `random_access()` 返回真时才能使用 `write_at()`。调用 `finish()` 检查延迟发生的写入错误，调用 `cancel()` 停止操作。

### `pipe()` <a name="pipe"></a>

<!-- signature:riwo.http.body-pipe -->

将 reader 的字节复制到 sink，并在 reader 到达 EOF 时结束 sink。结果是传输的字节总数。任一端发生错误都会使操作以错误完成，取消会转发到当前读取或写入操作。

## 错误与生命周期 <a name="errors"></a>

读取和写入操作通过完成令牌报告传输、文件和取消错误。关联操作完成前，应保持借用的缓冲区和文件对象有效。`cancel()` 停止 I/O；`detach()` 释放外观对象但不取消共享状态，供协议适配器转移所有权时使用。

## 相关页面 <a name="related"></a>

- [HTTP 请求与响应](client-api.md)
- [HTTP 请求处理与响应](server-api.md)
- [HTTP 客户端文件传输示例](client-file-example.md)
- [HTTP 服务端文件示例](server-file-example.md)
