双向通道用于在 HTTP 升级或成功建立隧道后传输字节。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/duplex_channel.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

HTTP/1 通道拥有升级后的连接。HTTP/2 扩展 CONNECT 通道拥有该连接中的一条流。通道只可移动，异步操作完成前须保持缓冲区有效。可检查所选协议以理解端点与关闭行为。

## 公开 API <a name="declarations"></a>

### `riwo::http::duplex_channel_io` <a name="duplex-channel-io"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io -->

表示已有通道状态的类型擦除异步读写接口。

### `riwo::http::duplex_channel_io_ptr` <a name="duplex-channel-io-ptr"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-ptr -->

通道类型擦除 I/O 接口的共享所有权句柄。

### `riwo::http::basic_duplex_channel` <a name="basic-duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel -->

拥有已分离交换的通道及其关联执行器。

### `riwo::http::basic_duplex_channel::executor_type` <a name="basic-duplex-channel-executor-type"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-executor-type -->

此特化选择的执行器类型。

### `riwo::http::basic_duplex_channel::executor_t` <a name="basic-duplex-channel-executor-t"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-executor-t -->

executor_type 的别名。

### `riwo::http::basic_duplex_channel::endpoint_t` <a name="basic-duplex-channel-endpoint-t"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-endpoint-t -->

端点查询使用的 TCP 端点值。

### `riwo::http::basic_duplex_channel::duplex_state_ptr` <a name="basic-duplex-channel-duplex-state-ptr"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-duplex-state-ptr -->

指向内部通道状态的共享指针，用于接收已准备状态的构造函数。

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel -->

默认 Riwo 执行器兼容时，在其上构造未绑定通道。

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-2"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-2 -->

用传入的执行器或调度对象构造未绑定通道。

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-3"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-3 -->

把现有通道状态与默认 Riwo 执行器关联。

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-4"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-4 -->

把现有通道状态与所给执行器或调度对象关联。

### `riwo::http::basic_duplex_channel::basic_duplex_channel` <a name="basic-duplex-channel-basic-duplex-channel-5"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-basic-duplex-channel-5 -->

转移通道状态并保留执行器关联。

### `riwo::http::basic_duplex_channel::operator =` <a name="basic-duplex-channel-assign"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-assign -->

当前通道打开时先取消，再转移传入对象的状态和执行器。

### `riwo::http::basic_duplex_channel::~basic_duplex_channel` <a name="basic-duplex-channel-destroy-basic-duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-destroy-basic-duplex-channel -->

底层通道仍打开时取消通道。

### `riwo::http::basic_duplex_channel::read_some` <a name="basic-duplex-channel-read-some"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-read-some -->

将部分字节读入给定可写缓冲区。完成时报告错误和字节数，缓冲区在完成前应保持有效。

### `riwo::http::basic_duplex_channel::write` <a name="basic-duplex-channel-write"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-write -->

从一个缓冲区写入字节，并通过完成令牌报告字节数。

### `riwo::http::basic_duplex_channel::write` <a name="basic-duplex-channel-write-2"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-write-2 -->

写入一组缓冲区。异步写入完成前须保持底层字节有效。

### `riwo::http::basic_duplex_channel::close` <a name="basic-duplex-channel-close"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-close -->

关闭通道并通过传入的令牌报告完成。

### `riwo::http::basic_duplex_channel::cancel` <a name="basic-duplex-channel-cancel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-cancel -->

通道已绑定状态时请求取消底层通道。

### `riwo::http::basic_duplex_channel::get_executor` <a name="basic-duplex-channel-get-executor"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-get-executor -->

返回通道关联的执行器。

### `riwo::http::basic_duplex_channel::selected_protocol` <a name="basic-duplex-channel-selected-protocol"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-selected-protocol -->

返回已绑定状态报告的协议。未绑定时返回 HTTP/1.1 作为回退值。

### `riwo::http::basic_duplex_channel::is_open` <a name="basic-duplex-channel-is-open"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-is-open -->

指示是否已绑定状态且对应状态处于打开状态。

### `riwo::http::basic_duplex_channel::remote_endpoint` <a name="basic-duplex-channel-remote-endpoint"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-remote-endpoint -->

查询远端 TCP 端点，并通过 error 输出失败信息。

### `riwo::http::basic_duplex_channel::local_endpoint` <a name="basic-duplex-channel-local-endpoint"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-local-endpoint -->

查询本地 TCP 端点，并通过 error 输出失败信息。

### `riwo::http::basic_duplex_channel::next_layer` <a name="basic-duplex-channel-next-layer"></a>

<!-- signature:riwo.http.protocol.duplex-channel.basic-duplex-channel-next-layer -->

返回底层异步 I/O 接口的共享访问指针，未绑定状态时为空指针。

### `riwo::http::duplex_channel` <a name="duplex-channel"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel -->

使用默认执行器类型的 basic_duplex_channel 特化。

### `riwo::http::duplex_channel_io::io_handler_t` <a name="duplex-channel-io-io-handler-t"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-io-handler-t -->

接收错误码与字节数的完成处理函数类型。

### `riwo::http::duplex_channel_io::duplex_channel_io` <a name="duplex-channel-io-duplex-channel-io"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-duplex-channel-io -->

类型擦除接口实现所用的默认构造函数。

### `riwo::http::duplex_channel_io::~duplex_channel_io` <a name="duplex-channel-io-destroy-duplex-channel-io"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-destroy-duplex-channel-io -->

允许通过接口指针销毁实现对象的虚析构函数。

### `riwo::http::duplex_channel_io::read_some` <a name="duplex-channel-io-read-some"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-read-some -->

异步读取到调用方存储并报告已读取字节数的实现接口。

### `riwo::http::duplex_channel_io::write` <a name="duplex-channel-io-write"></a>

<!-- signature:riwo.http.protocol.duplex-channel.duplex-channel-io-write -->

异步写入借用缓冲区序列并报告已写入字节数的实现接口。

## 错误 <a name="errors"></a>

读取、写入和关闭按完成令牌的规则报告错误。未绑定通道的 I/O 会报告 operation_not_permitted。端点函数显式接收 error_code 输出参数。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
