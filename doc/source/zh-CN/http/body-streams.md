## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/body/reader.h>`
- `<riwo/http/body/source.h>`
- `<riwo/http/body/writer.h>`
- `<riwo/http/body/pipe.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

交换对象通过读取器或写入器封装共享状态。读到结果中的 `eof` 为真，或调用 `discard()` 丢弃剩余内容，即可到达下一条消息的边界。写完最后一块后调用 `finish()`。协议适配器转移共享状态时，可调用 `detach()` 解除封装与该状态的关联。

## 公开声明 <a name="declarations"></a>

### `body_read_result` <a name="members-body-read-result"></a>

#### `riwo::http::body_read_result::bytes` <a name="runtime-body-reader-body-read-result-bytes"></a>

<!-- signature:riwo.http.runtime.body-reader.body-read-result-bytes -->

本次读取产生的字节数。字节数为零不一定表示 EOF。

#### `riwo::http::body_read_result::eof` <a name="runtime-body-reader-body-read-result-eof"></a>

<!-- signature:riwo.http.runtime.body-reader.body-read-result-eof -->

传入的消息体已经读取完毕时为 true。

### `basic_body_reader` <a name="members-basic-body-reader"></a>

#### `riwo::http::basic_body_reader::executor_type` <a name="runtime-body-reader-basic-body-reader-executor-type"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_body_reader::executor_t` <a name="runtime-body-reader-basic-body-reader-executor-t"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_body_reader::reader_state_ptr` <a name="runtime-body-reader-basic-body-reader-reader-state-ptr"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-reader-state-ptr -->

`std::shared_ptr<detail::body_reader_state>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader -->

兼容时使用默认 Riwo 执行器初始化对象。

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader-2"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-2 -->

用给定的兼容执行器初始化对象。

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader-3"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-3 -->

关联给定的共享协议状态以供读取。

#### `riwo::http::basic_body_reader::basic_body_reader` <a name="runtime-body-reader-basic-body-reader-4"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-4 -->

关联给定的共享协议状态以供读取。

#### `riwo::http::basic_body_reader::~basic_body_reader` <a name="runtime-body-reader-basic-body-reader-destroy-basic-body-reader"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-destroy-basic-body-reader -->

若关联的读取状态尚未结束，则请求取消。将状态转移到其他适配器前应先 detach。

#### `riwo::http::basic_body_reader::cancel` <a name="runtime-body-reader-basic-body-reader-cancel"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-cancel -->

请求取消当前关联的消息体状态。

#### `riwo::http::basic_body_reader::detach` <a name="runtime-body-reader-basic-body-reader-detach"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-detach -->

解除封装与共享状态的关联。脱离后应停止通过该封装执行 I/O，状态本身不会被取消。

#### `riwo::http::basic_body_reader::get_executor` <a name="runtime-body-reader-basic-body-reader-get-executor"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-get-executor -->

返回与对象关联的执行器。

#### `riwo::http::basic_body_reader::is_finished` <a name="runtime-body-reader-basic-body-reader-is-finished"></a>

<!-- signature:riwo.http.runtime.body-reader.basic-body-reader-is-finished -->

报告已关联的状态是否到达消息体末尾。调用前须有关联状态。

### 概念约束 <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::body_source_model_p` <a name="runtime-body-source-concepts-body-source-model-p"></a>

<!-- signature:riwo.http.runtime.body-source.concepts-body-source-model-p -->

移除 cv 与引用限定后检查 body_source_model。

#### `riwo::http::concepts::finalizable_body_source_model` <a name="runtime-body-source-concepts-finalizable-body-source-model"></a>

<!-- signature:riwo.http.runtime.body-source.concepts-finalizable-body-source-model -->

要求提供同步及回调形式的 finish，使数据源可以报告延迟错误。

#### `riwo::http::concepts::finalizable_body_source_model_p` <a name="runtime-body-source-concepts-finalizable-body-source-model-p"></a>

<!-- signature:riwo.http.runtime.body-source.concepts-finalizable-body-source-model-p -->

移除 cv 与引用限定后检查 finalizable_body_source_model。

### `basic_body_writer` <a name="members-basic-body-writer"></a>

#### `riwo::http::basic_body_writer::executor_type` <a name="runtime-body-writer-basic-body-writer-executor-type"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-executor-type -->

表示此接口使用的执行器类型。

#### `riwo::http::basic_body_writer::executor_t` <a name="runtime-body-writer-basic-body-writer-executor-t"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-executor-t -->

executor_type 的别名。

#### `riwo::http::basic_body_writer::writer_state_ptr` <a name="runtime-body-writer-basic-body-writer-writer-state-ptr"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-writer-state-ptr -->

`std::shared_ptr<detail::body_writer_state>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer -->

兼容时使用默认 Riwo 执行器初始化对象。

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer-2"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-2 -->

用给定的兼容执行器初始化对象。

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer-3"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-3 -->

关联给定的共享协议状态以供写入。

#### `riwo::http::basic_body_writer::basic_body_writer` <a name="runtime-body-writer-basic-body-writer-4"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-4 -->

关联给定的共享协议状态以供写入。

#### `riwo::http::basic_body_writer::~basic_body_writer` <a name="runtime-body-writer-basic-body-writer-destroy-basic-body-writer"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-destroy-basic-body-writer -->

关联的写入器尚未结束时请求取消。需要完成消息分帧时，应在析构前显式调用 finish()。

#### `riwo::http::basic_body_writer::cancel` <a name="runtime-body-writer-basic-body-writer-cancel"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-cancel -->

请求取消当前关联的消息体状态。

#### `riwo::http::basic_body_writer::detach` <a name="runtime-body-writer-basic-body-writer-detach"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-detach -->

解除封装与共享状态的关联。脱离后应停止通过该封装执行 I/O，状态本身不会被取消。

#### `riwo::http::basic_body_writer::get_executor` <a name="runtime-body-writer-basic-body-writer-get-executor"></a>

<!-- signature:riwo.http.runtime.body-writer.basic-body-writer-get-executor -->

返回与对象关联的执行器。

## 错误与生命周期 <a name="errors"></a>

读取结果分别报告 `bytes` 和 `eof`。即使已经传输了字节，也要检查完成错误。`cancel()` 请求中断活动状态，`detach()` 只解除封装与状态的关联。

## 相关页面 <a name="related"></a>

- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 请求处理与响应](server-api.md)
- [HTTP 请求与响应](client-api.md)
- [HTTP 服务端示例](server-example.md)
