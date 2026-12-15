## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/body/file_handle.h>`
- `<riwo/http/body/file_source.h>`
- `<riwo/http/body/file_sink.h>`
- `<riwo/http/body/memory.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

需要重放上传时，使用可重放的自有数据源。路径或移动传入的流由适配器管理。借用的 C++ 文件流或 `FILE*`仍由调用方管理，传输期间应保持文件打开并避免改动位置。路径接收端在 `prepare()` 时打开文件。指定偏移写入前，先查询 `random_access()`。

## 公开声明 <a name="declarations"></a>

### 概念约束 <a name="members-concept-constraints"></a>

#### `riwo::http::concepts::input_file_stream` <a name="runtime-body-file-handle-concepts-input-file-stream"></a>

<!-- signature:riwo.http.runtime.body-file-handle.concepts-input-file-stream -->

移除 cv 和引用限定后，接受 ifstream 与 fstream。

#### `riwo::http::concepts::output_file_stream` <a name="runtime-body-file-handle-concepts-output-file-stream"></a>

<!-- signature:riwo.http.runtime.body-file-handle.concepts-output-file-stream -->

移除 cv 和引用限定后，接受 ofstream 与 fstream。

#### `riwo::http::concepts::body_sink_model` <a name="runtime-body-file-sink-concepts-body-sink-model"></a>

<!-- signature:riwo.http.runtime.body-file-sink.concepts-body-sink-model -->

要求同步及回调形式的 write 和 finish，以及 noexcept 的 cancel。

#### `riwo::http::concepts::body_sink_model_p` <a name="runtime-body-file-sink-concepts-body-sink-model-p"></a>

<!-- signature:riwo.http.runtime.body-file-sink.concepts-body-sink-model-p -->

移除 cv 与引用限定后检查 body_sink_model。

### `borrowed_file_ref` <a name="members-borrowed-file-ref"></a>

#### `riwo::http::borrowed_file_ref` <a name="runtime-body-file-handle-borrowed-file-ref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref -->

指向打开的 C++ 文件流的仅移动引用，析构时不会关闭文件流。

#### `riwo::http::borrowed_file_ref::borrowed_file_ref` <a name="runtime-body-file-handle-borrowed-file-ref-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-2 -->

保存给定的非拥有型文件流或指针。原拥有者须维持资源有效。

#### `riwo::http::borrowed_file_ref::borrowed_file_ref` <a name="runtime-body-file-handle-borrowed-file-ref-3"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-3 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::borrowed_file_ref::operator =` <a name="runtime-body-file-handle-borrowed-file-ref-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::borrowed_file_ref::get` <a name="runtime-body-file-handle-borrowed-file-ref-get"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-get -->

返回所持指针，可能为空。该访问不会转移所有权。

#### `riwo::http::borrowed_file_ref::operator*` <a name="runtime-body-file-handle-borrowed-file-ref-operator-deref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-ref-operator-deref -->

返回存储的指针，语义与 get() 相同。

### 公开类型与自由函数 <a name="members-types-and-free-functions"></a>

#### `riwo::http::borrowed_file` <a name="runtime-body-file-handle-borrowed-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file -->

封装传入的流或 FILE 指针并借用其资源。使用封装期间文件必须保持打开。

#### `riwo::http::owned_file` <a name="runtime-body-file-handle-owned-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-file -->

取得 FILE 的所有权。除非通过 release() 交回指针，否则封装会关闭文件。

#### `riwo::http::borrowed_file` <a name="runtime-body-file-handle-borrowed-file-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-file-2 -->

封装传入的流或 FILE 指针并借用其资源。使用封装期间文件必须保持打开。

### `owned_c_file` <a name="members-owned-c-file"></a>

#### `riwo::http::owned_c_file` <a name="runtime-body-file-handle-owned-c-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file -->

C 文件句柄的仅移动拥有者。析构时关闭仍持有的非空 FILE 指针。

#### `riwo::http::owned_c_file::owned_c_file` <a name="runtime-body-file-handle-owned-c-file-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-2 -->

取得给定 FILE 指针的所有权。默认空指针表示没有关联文件。

#### `riwo::http::owned_c_file::~owned_c_file` <a name="runtime-body-file-handle-owned-c-file-destroy-owned-c-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-destroy-owned-c-file -->

按 owned_c_file 的所有权契约释放对象持有的资源。

#### `riwo::http::owned_c_file::owned_c_file` <a name="runtime-body-file-handle-owned-c-file-3"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-3 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::owned_c_file::operator =` <a name="runtime-body-file-handle-owned-c-file-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::owned_c_file::get` <a name="runtime-body-file-handle-owned-c-file-get"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-get -->

返回所持指针，可能为空。该访问不会转移所有权。

#### `riwo::http::owned_c_file::release` <a name="runtime-body-file-handle-owned-c-file-release"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-release -->

返回自有 FILE 指针并清空封装。句柄的所有权交给调用方。

#### `riwo::http::owned_c_file::operator*` <a name="runtime-body-file-handle-owned-c-file-operator-deref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.owned-c-file-operator-deref -->

返回存储的指针，语义与 get() 相同。

### `borrowed_c_file` <a name="members-borrowed-c-file"></a>

#### `riwo::http::borrowed_c_file` <a name="runtime-body-file-handle-borrowed-c-file"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file -->

C 文件句柄的仅移动引用。调用方仍负责 fclose()。

#### `riwo::http::borrowed_c_file::borrowed_c_file` <a name="runtime-body-file-handle-borrowed-c-file-2"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-2 -->

保存给定的非拥有型文件流或指针。原拥有者须维持资源有效。

#### `riwo::http::borrowed_c_file::borrowed_c_file` <a name="runtime-body-file-handle-borrowed-c-file-3"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-3 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::borrowed_c_file::operator =` <a name="runtime-body-file-handle-borrowed-c-file-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::borrowed_c_file::get` <a name="runtime-body-file-handle-borrowed-c-file-get"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-get -->

返回所持指针，可能为空。该访问不会转移所有权。

#### `riwo::http::borrowed_c_file::operator*` <a name="runtime-body-file-handle-borrowed-c-file-operator-deref"></a>

<!-- signature:riwo.http.runtime.body-file-handle.borrowed-c-file-operator-deref -->

返回存储的指针，语义与 get() 相同。

### `file_sink` <a name="members-file-sink"></a>

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink -->

将打开的 C++ 文件流移入适配器，文件资源随适配器管理。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-2 -->

将打开的 C++ 文件流移入适配器，文件资源随适配器管理。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-3"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-3 -->

借用给定的 C++ 文件流。适配器传输期间应保持流打开，并避免另行操作该流。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-4"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-4 -->

借用给定的 C++ 文件流。适配器传输期间应保持流打开，并避免另行操作该流。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-5"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-5 -->

将封装移入适配器，转移 C 文件句柄的所有权。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-6"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-6 -->

借用 C 文件句柄。句柄的有效期和位置由调用方负责。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-7"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-7 -->

构造指定路径的接收端。后端在准备或首次 I/O 时打开文件。

#### `riwo::http::file_sink::~file_sink` <a name="runtime-body-file-sink-file-sink-destroy-file-sink"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-destroy-file-sink -->

释放接收端自有资源。应在析构前调用 `finish()` 来观察刷新或关闭错误。

#### `riwo::http::file_sink::file_sink` <a name="runtime-body-file-sink-file-sink-8"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-8 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::file_sink::operator =` <a name="runtime-body-file-sink-file-sink-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::file_sink::prepare` <a name="runtime-body-file-sink-file-sink-prepare"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-prepare -->

准备目标文件。需要时打开基于路径的接收端。取消或状态无效通过 error_code 报告。

#### `riwo::http::file_sink::random_access` <a name="runtime-body-file-sink-file-sink-random-access"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-random-access -->

报告底层接收端是否支持按指定偏移写入。

#### `riwo::http::file_sink::write` <a name="runtime-body-file-sink-file-sink-write"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write -->

从当前文件位置写入给定缓冲区。失败时计数可能小于请求长度，应同时检查错误。操作由给定回调报告完成。

#### `riwo::http::file_sink::write` <a name="runtime-body-file-sink-file-sink-write-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write-2 -->

从当前文件位置写入给定缓冲区。失败时计数可能小于请求长度，应同时检查错误。

#### `riwo::http::file_sink::write_at` <a name="runtime-body-file-sink-file-sink-write-at"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write-at -->

在给定字节偏移处写入。调用前应检查 random_access()。操作由给定回调报告完成。

#### `riwo::http::file_sink::write_at` <a name="runtime-body-file-sink-file-sink-write-at-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-write-at-2 -->

在给定字节偏移处写入。调用前应检查 random_access()。

#### `riwo::http::file_sink::finish` <a name="runtime-body-file-sink-file-sink-finish"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-finish -->

结束输出并报告刷新或关闭失败。已经结束的接收端拒绝后续写入。

#### `riwo::http::file_sink::finish` <a name="runtime-body-file-sink-file-sink-finish-2"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-finish-2 -->

结束输出并报告刷新或关闭失败。已经结束的接收端拒绝后续写入。操作由给定回调报告完成。

#### `riwo::http::file_sink::cancel` <a name="runtime-body-file-sink-file-sink-cancel"></a>

<!-- signature:riwo.http.runtime.body-file-sink.file-sink-cancel -->

标记接收端已取消。后续写入和结束操作报告 operation_aborted。

### `file_span` <a name="members-file-span"></a>

#### `riwo::http::file_span::offset` <a name="runtime-body-file-source-file-span-offset"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-span-offset -->

所选区间相对于适配器记录的起始位置的字节偏移。

#### `riwo::http::file_span::length` <a name="runtime-body-file-source-file-span-length"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-span-length -->

所选区间的字节数。零表示空区间。

### `file_body_source` <a name="members-file-body-source"></a>

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source -->

将打开的 C++ 文件流移入适配器，文件资源随适配器管理。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-2"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-2 -->

将打开的 C++ 文件流移入适配器，文件资源随适配器管理。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-3"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-3 -->

借用给定的 C++ 文件流。适配器传输期间应保持流打开，并避免另行操作该流。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-4"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-4 -->

借用给定的 C++ 文件流。适配器传输期间应保持流打开，并避免另行操作该流。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-5"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-5 -->

将封装移入适配器，转移 C 文件句柄的所有权。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-6"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-6 -->

借用 C 文件句柄。句柄的有效期和位置由调用方负责。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-7"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-7 -->

构造指定路径的读取源，并按可选的文件区间限制读出内容。

#### `riwo::http::file_body_source::~file_body_source` <a name="runtime-body-file-source-file-body-source-destroy-file-body-source"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-destroy-file-body-source -->

释放自有文件资源。应在析构前调用 finish() 观察可能延迟出现的文件错误。

#### `riwo::http::file_body_source::file_body_source` <a name="runtime-body-file-source-file-body-source-8"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-8 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::file_body_source::operator =` <a name="runtime-body-file-source-file-body-source-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::file_body_source::read_some` <a name="runtime-body-file-source-file-body-source-read-some"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-read-some -->

在活动文件区间内读取到给定缓冲区。使用字节数前检查 EOF 和文件错误。操作由给定回调报告完成。

#### `riwo::http::file_body_source::read_some` <a name="runtime-body-file-source-file-body-source-read-some-2"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-read-some-2 -->

在活动文件区间内读取到给定缓冲区。使用字节数前检查 EOF 和文件错误。

#### `riwo::http::file_body_source::rewind` <a name="runtime-body-file-source-file-body-source-rewind"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-rewind -->

尝试重置读取位置以便重放。回调接收定位或状态错误。

#### `riwo::http::file_body_source::finish` <a name="runtime-body-file-source-file-body-source-finish"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-finish -->

结束文件后端并报告可能延迟出现的错误。

#### `riwo::http::file_body_source::finish` <a name="runtime-body-file-source-file-body-source-finish-2"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-finish-2 -->

结束文件后端并报告可能延迟出现的错误。操作由给定回调报告完成。

#### `riwo::http::file_body_source::cancel` <a name="runtime-body-file-source-file-body-source-cancel"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-cancel -->

标记数据源已取消。使用已传输字节前检查读取或结束操作的错误。

#### `riwo::http::file_body_source::size` <a name="runtime-body-file-source-file-body-source-size"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-size -->

已知时返回区间长度。空 optional 表示长度未知。

#### `riwo::http::file_body_source::replayable` <a name="runtime-body-file-source-file-body-source-replayable"></a>

<!-- signature:riwo.http.runtime.body-file-source.file-body-source-replayable -->

报告该后端能否回到开始位置再次传输。

### `memory_body_source` <a name="members-memory-body-source"></a>

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source -->

将传入的 vector 移入数据源。

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-2"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-2 -->

复制输入字节，构造完成后调用方可释放原缓冲区。

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-3"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-3 -->

按默认状态初始化 memory_body_source 对象。

#### `riwo::http::memory_body_source::~memory_body_source` <a name="runtime-body-memory-memory-body-source-destroy-memory-body-source"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-destroy-memory-body-source -->

按 memory_body_source 的所有权契约释放对象持有的资源。

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-4"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-4 -->

复制给定对象及其状态。

#### `riwo::http::memory_body_source::operator =` <a name="runtime-body-memory-memory-body-source-operator-assign"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-operator-assign -->

将另一个对象的状态复制到当前对象。

#### `riwo::http::memory_body_source::memory_body_source` <a name="runtime-body-memory-memory-body-source-5"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-5 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::memory_body_source::operator =` <a name="runtime-body-memory-memory-body-source-operator-assign-2"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-operator-assign-2 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::memory_body_source::read_some` <a name="runtime-body-memory-memory-body-source-read-some"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-read-some -->

将未读字节复制到给定缓冲区。到末尾后，使用非空缓冲区读取会报告 EOF，取消后读取会报告 operation_aborted。操作由给定回调报告完成。

#### `riwo::http::memory_body_source::read_some` <a name="runtime-body-memory-memory-body-source-read-some-2"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-read-some-2 -->

将未读字节复制到给定缓冲区。到末尾后，使用非空缓冲区读取会报告 EOF，取消后读取会报告 operation_aborted。

#### `riwo::http::memory_body_source::rewind` <a name="runtime-body-memory-memory-body-source-rewind"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-rewind -->

将读取位置重置为零，清除取消状态，并成功完成回调。

#### `riwo::http::memory_body_source::cancel` <a name="runtime-body-memory-memory-body-source-cancel"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-cancel -->

标记后续读取为中止，直到调用 rewind()。

#### `riwo::http::memory_body_source::size` <a name="runtime-body-memory-memory-body-source-size"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-size -->

返回所存字节的准确数量，包括已读取的部分。

#### `riwo::http::memory_body_source::replayable` <a name="runtime-body-memory-memory-body-source-replayable"></a>

<!-- signature:riwo.http.runtime.body-memory.memory-body-source-replayable -->

始终为 true。数据源拥有字节存储，可以重置读取偏移。

## 错误与生命周期 <a name="errors"></a>

同步 I/O 用返回值报告字节数，用 `error_code` 报告错误。异步回调接收错误和计数，结束操作则只接收错误。保持缓冲区有效直到操作完成，并在支持时调用 finish() 取得延迟出现的文件错误。

## 相关页面 <a name="related"></a>

- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 客户端文件传输示例](client-file-example.md)
