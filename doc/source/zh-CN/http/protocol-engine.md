protocol_engine 概念描述 HTTP/1 和 HTTP/2 引擎共享的字节输入输出与事件接口。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/engine.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

用 ingest() 输入收到的字节，依据已消费字节数保留余下数据。处理收到的事件，提交输出动作，并调用 produce() 填充可写传输缓冲区。在传输结束时通过 finish_input() 报告 EOF。

## 公开 API <a name="declarations"></a>

### `riwo::http::protocol_role` <a name="protocol-role"></a>

<!-- signature:riwo.http.protocol.protocol-engine.protocol-role -->

指定连接状态机的方向。

### `riwo::http::protocol_role::client` <a name="protocol-role-client"></a>

<!-- signature:riwo.http.protocol.protocol-engine.protocol-role-client -->

客户端角色接收响应并可发起请求。

### `riwo::http::protocol_role::server` <a name="protocol-role-server"></a>

<!-- signature:riwo.http.protocol.protocol-engine.protocol-role-server -->

服务端角色接收请求并可发送响应。

### `riwo::http::ingest_result` <a name="ingest-result"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result -->

汇总输入或报告 EOF 后的进度。

### `riwo::http::ingest_result::consumed` <a name="ingest-result-consumed"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-consumed -->

从输入缓冲区接收的字节数。

### `riwo::http::ingest_result::paused` <a name="ingest-result-paused"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-paused -->

事件处理函数已暂停输入处理。

### `riwo::http::ingest_result::wants_write` <a name="ingest-result-wants-write"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-wants-write -->

引擎有待发送的输出。

### `riwo::http::ingest_result::needs_input` <a name="ingest-result-needs-input"></a>

<!-- signature:riwo.http.protocol.protocol-engine.ingest-result-needs-input -->

解析器需要更多输入以继续处理。

### `riwo::http::produce_result` <a name="produce-result"></a>

<!-- signature:riwo.http.protocol.protocol-engine.produce-result -->

汇总单次 produce() 调用的进度。

### `riwo::http::produce_result::produced` <a name="produce-result-produced"></a>

<!-- signature:riwo.http.protocol.protocol-engine.produce-result-produced -->

写入调用方输出缓冲区的字节数。

### `riwo::http::produce_result::has_more` <a name="produce-result-has-more"></a>

<!-- signature:riwo.http.protocol.protocol-engine.produce-result-has-more -->

表示调用结束后还有待发送输出。

### `riwo::http::concepts::protocol_engine` <a name="concepts-protocol-engine"></a>

<!-- signature:riwo.http.protocol.protocol-engine.concepts-protocol-engine -->

要求提供 selected_protocol()、ingest()、finish_input()、submit()、produce() 和不抛异常的 wants_write()，且返回所声明的类型。

## 错误 <a name="errors"></a>

ingest、submit、produce 和 finish_input 返回 sys_expected。应先处理错误，再使用字节计数或提交后续动作。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)

[协议引擎示例](protocol-example.md)演示了在客户端和服务端之间传输字节，并检查各次调用消费和产生的字节数。
