HTTP/1 编解码器序列化消息头，并增量解析消息头和分块消息体。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/http/protocol/v1/codec.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 {#behavior}

每次调用解析器后，应保留未消费字节。解析结果描述后续消息体的分帧方式；按结果选择使用分块解码器、按 Content-Length 计数，或以传输 EOF 作为消息体结束。

## 公开 API {#declarations}

### `riwo::http::v1::body_framing` {#v1-body-framing}

{{signature:riwo.http.protocol.http1-codec.v1-body-framing}}

标明在头部之后如何确定消息体边界。

### `riwo::http::v1::body_framing::none` {#v1-body-framing-none}

{{signature:riwo.http.protocol.http1-codec.v1-body-framing-none}}

消息没有消息体载荷。

### `riwo::http::v1::body_framing::content_length` {#v1-body-framing-content-length}

{{signature:riwo.http.protocol.http1-codec.v1-body-framing-content-length}}

消息体有已声明的字节长度。

### `riwo::http::v1::body_framing::chunked` {#v1-body-framing-chunked}

{{signature:riwo.http.protocol.http1-codec.v1-body-framing-chunked}}

消息体以分块传输，最后包含终止块和可选尾字段。

### `riwo::http::v1::body_framing::until_eof` {#v1-body-framing-until-eof}

{{signature:riwo.http.protocol.http1-codec.v1-body-framing-until-eof}}

消息体在传输到达 EOF 时结束。

### `riwo::http::v1::request_target_form` {#v1-request-target-form}

{{signature:riwo.http.protocol.http1-codec.v1-request-target-form}}

选择请求目标的线路语法。

### `riwo::http::v1::request_target_form::origin` {#v1-request-target-form-origin}

{{signature:riwo.http.protocol.http1-codec.v1-request-target-form-origin}}

origin-form 使用路径和可选查询字符串，适用于发往源站的请求。

### `riwo::http::v1::request_target_form::absolute` {#v1-request-target-form-absolute}

{{signature:riwo.http.protocol.http1-codec.v1-request-target-form-absolute}}

absolute-form 使用完整绝对 URI，例如发往正向代理的请求。

### `riwo::http::v1::request_target_form::authority` {#v1-request-target-form-authority}

{{signature:riwo.http.protocol.http1-codec.v1-request-target-form-authority}}

authority-form 使用主机和端口，例如 CONNECT 请求。

### `riwo::http::v1::request_target_form::asterisk` {#v1-request-target-form-asterisk}

{{signature:riwo.http.protocol.http1-codec.v1-request-target-form-asterisk}}

asterisk-form 序列化星号目标，例如针对整个服务器的 OPTIONS 请求。

### `riwo::http::v1::connection_disposition` {#v1-connection-disposition}

{{signature:riwo.http.protocol.http1-codec.v1-connection-disposition}}

选择响应结束后是否可以保持 HTTP/1 连接打开。

### `riwo::http::v1::connection_disposition::keep_alive` {#v1-connection-disposition-keep-alive}

{{signature:riwo.http.protocol.http1-codec.v1-connection-disposition-keep-alive}}

分帧方式与协议允许时，要求保持连接。

### `riwo::http::v1::connection_disposition::close` {#v1-connection-disposition-close}

{{signature:riwo.http.protocol.http1-codec.v1-connection-disposition-close}}

指示消息结束后关闭连接。

### `riwo::http::v1::serialized_head` {#v1-serialized-head}

{{signature:riwo.http.protocol.http1-codec.v1-serialized-head}}

序列化所得的头部字节及分帧决定。

### `riwo::http::v1::serialized_head::wire` {#v1-serialized-head-wire}

{{signature:riwo.http.protocol.http1-codec.v1-serialized-head-wire}}

拥有序列化的起始行与字段字节，到消息体之前为止。

### `riwo::http::v1::serialized_head::framing` {#v1-serialized-head-framing}

{{signature:riwo.http.protocol.http1-codec.v1-serialized-head-framing}}

为后续消息体选择的分帧方式。

### `riwo::http::v1::serialized_head::close_after_message` {#v1-serialized-head-close-after-message}

{{signature:riwo.http.protocol.http1-codec.v1-serialized-head-close-after-message}}

指示发送完序列化的消息后是否应关闭连接。

### `riwo::http::v1::parsed_request_head` {#v1-parsed-request-head}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-request-head}}

已解析的 HTTP/1 请求头和消息体分帧元数据。

### `riwo::http::v1::parsed_request_head::head` {#v1-parsed-request-head-head}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-head}}

请求起始行数据与字段集合。

### `riwo::http::v1::parsed_request_head::version` {#v1-parsed-request-head-version}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-version}}

从请求行解析出的 HTTP/1 版本。

### `riwo::http::v1::parsed_request_head::framing` {#v1-parsed-request-head-framing}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-framing}}

根据请求字段和方法选择的分帧方式。

### `riwo::http::v1::parsed_request_head::content_length` {#v1-parsed-request-head-content-length}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-content-length}}

分帧方式为 Content-Length 时的已声明消息体长度。

### `riwo::http::v1::parsed_request_head::close_after_message` {#v1-parsed-request-head-close-after-message}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-close-after-message}}

请求消息结束后是否应关闭连接。

### `riwo::http::v1::parsed_response_head` {#v1-parsed-response-head}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-response-head}}

已解析的 HTTP/1 响应头和消息体分帧元数据。

### `riwo::http::v1::parsed_response_head::head` {#v1-parsed-response-head-head}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-head}}

响应状态与收到的字段集合。

### `riwo::http::v1::parsed_response_head::version` {#v1-parsed-response-head-version}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-version}}

从状态行解析出的 HTTP/1 版本。

### `riwo::http::v1::parsed_response_head::framing` {#v1-parsed-response-head-framing}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-framing}}

结合请求上下文为响应消息体选用的分帧方式。

### `riwo::http::v1::parsed_response_head::content_length` {#v1-parsed-response-head-content-length}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-content-length}}

分帧方式为 Content-Length 时的已声明消息体长度。

### `riwo::http::v1::parsed_response_head::close_after_message` {#v1-parsed-response-head-close-after-message}

{{signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-close-after-message}}

响应消息结束后是否关闭连接。

### `riwo::http::v1::head_parse_result` {#v1-head-parse-result}

{{signature:riwo.http.protocol.http1-codec.v1-head-parse-result}}

以已解析头类型为模板参数的增量解析结果。

### `riwo::http::v1::head_parse_result::consumed` {#v1-head-parse-result-consumed}

{{signature:riwo.http.protocol.http1-codec.v1-head-parse-result-consumed}}

本次调用消费的输入字节数。

### `riwo::http::v1::head_parse_result::head` {#v1-head-parse-result-head}

{{signature:riwo.http.protocol.http1-codec.v1-head-parse-result-head}}

解析完成后包含已解析头。

### `riwo::http::v1::head_parse_result::needs_input` {#v1-head-parse-result-needs-input}

{{signature:riwo.http.protocol.http1-codec.v1-head-parse-result-needs-input}}

表明还需接收数据以完成头部解析。

### `riwo::http::v1::serialize_request_head` {#v1-serialize-request-head}

{{signature:riwo.http.protocol.http1-codec.v1-serialize-request-head}}

按所指定的 HTTP/1 版本、消息体模式和目标形式校验并序列化请求头。

### `riwo::http::v1::serialize_response_head` {#v1-serialize-response-head}

{{signature:riwo.http.protocol.http1-codec.v1-serialize-response-head}}

按所选状态、消息体模式、版本与连接处置方式校验并序列化响应头。

### `riwo::http::v1::request_parser` {#v1-request-parser}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser}}

单个 HTTP/1 请求头的增量解析器。

### `riwo::http::v1::request_parser::request_parser` {#v1-request-parser-request-parser}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-request-parser}}

构造空解析器并复制所给解析限制。

### `riwo::http::v1::request_parser::~request_parser` {#v1-request-parser-destroy-request-parser}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-destroy-request-parser}}

销毁解析器及已缓存的不完整头。

### `riwo::http::v1::request_parser::request_parser` {#v1-request-parser-request-parser-2}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-request-parser-2}}

转移已有的输入缓冲区和请求解析状态。

### `riwo::http::v1::request_parser::operator =` {#v1-request-parser-assign}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-assign}}

从源对象移动状态以替换请求解析器状态。

### `riwo::http::v1::request_parser::ingest` {#v1-request-parser-ingest}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-ingest}}

消费可用字节直到请求头完整或需要更多输入。按返回的已消费计数保留剩余输入。

### `riwo::http::v1::request_parser::reset` {#v1-request-parser-reset}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-reset}}

清空请求解析状态，准备新消息。

### `riwo::http::v1::request_parser::complete` {#v1-request-parser-complete}

{{signature:riwo.http.protocol.http1-codec.v1-request-parser-complete}}

报告是否已解析出完整请求头。

### `riwo::http::v1::response_parser` {#v1-response-parser}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser}}

单个 HTTP/1 响应头的增量解析器。

### `riwo::http::v1::response_parser::response_parser` {#v1-response-parser-response-parser}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-response-parser}}

配置解析限制，以及是否将响应按 HEAD 请求的响应来分帧。

### `riwo::http::v1::response_parser::~response_parser` {#v1-response-parser-destroy-response-parser}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-destroy-response-parser}}

销毁响应解析器与缓存的不完整头部字节。

### `riwo::http::v1::response_parser::response_parser` {#v1-response-parser-response-parser-2}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-response-parser-2}}

转移响应解析状态及缓存输入。

### `riwo::http::v1::response_parser::operator =` {#v1-response-parser-assign}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-assign}}

移动传入解析器的状态以替换当前响应解析状态。

### `riwo::http::v1::response_parser::ingest` {#v1-response-parser-ingest}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-ingest}}

消费可用字节直至一个响应头的末尾，并报告消耗的输入量。

### `riwo::http::v1::response_parser::reset` {#v1-response-parser-reset}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-reset}}

清空解析状态，并设置下一份响应的 HEAD 请求上下文。

### `riwo::http::v1::response_parser::complete` {#v1-response-parser-complete}

{{signature:riwo.http.protocol.http1-codec.v1-response-parser-complete}}

报告是否已解析出完整响应头。

### `riwo::http::v1::chunk_decode_result` {#v1-chunk-decode-result}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result}}

分块解码调用的进度和已解码内容。

### `riwo::http::v1::chunk_decode_result::consumed` {#v1-chunk-decode-result-consumed}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-consumed}}

从所给缓冲区消费的线路字节数。

### `riwo::http::v1::chunk_decode_result::data` {#v1-chunk-decode-result-data}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-data}}

本次调用产生的自有解码消息体字节。

### `riwo::http::v1::chunk_decode_result::trailers` {#v1-chunk-decode-result-trailers}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-trailers}}

尾字段部分完成时可提供的尾字段集合。

### `riwo::http::v1::chunk_decode_result::message_end` {#v1-chunk-decode-result-message-end}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-message-end}}

本次调用是否到达分块消息末尾。

### `riwo::http::v1::chunk_decode_result::needs_input` {#v1-chunk-decode-result-needs-input}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-needs-input}}

不完整分帧是否需要更多输入。

### `riwo::http::v1::chunk_decoder` {#v1-chunk-decoder}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder}}

增量解码 HTTP/1 分块传输编码。

### `riwo::http::v1::chunk_decoder::chunk_decoder` {#v1-chunk-decoder-chunk-decoder}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-chunk-decoder}}

使用调用方提供的内容与尾字段限制构造解码器。

### `riwo::http::v1::chunk_decoder::~chunk_decoder` {#v1-chunk-decoder-destroy-chunk-decoder}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-destroy-chunk-decoder}}

释放分块解码器和缓冲状态。

### `riwo::http::v1::chunk_decoder::chunk_decoder` {#v1-chunk-decoder-chunk-decoder-2}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-chunk-decoder-2}}

转移正在处理的分块消息状态。

### `riwo::http::v1::chunk_decoder::operator =` {#v1-chunk-decoder-assign}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-assign}}

用传入解码器转移来的状态替换当前状态。

### `riwo::http::v1::chunk_decoder::ingest` {#v1-chunk-decoder-ingest}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-ingest}}

消费分块线路字节，返回本次解出的载荷、尾字段和进度。

### `riwo::http::v1::chunk_decoder::finish_input` {#v1-chunk-decoder-finish-input}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-finish-input}}

报告输入 EOF。若消息尚未到达最终分块及尾字段终止处，则返回 unexpected_eof。

### `riwo::http::v1::chunk_decoder::reset` {#v1-chunk-decoder-reset}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-reset}}

重置分帧状态，准备新的分块消息。

### `riwo::http::v1::chunk_decoder::complete` {#v1-chunk-decoder-complete}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-complete}}

是否已处理最终分块和尾字段。

### `riwo::http::v1::chunk_encoder` {#v1-chunk-encoder}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-encoder}}

对消息体数据与最终分块进行编码的无状态辅助类型。

### `riwo::http::v1::chunk_encoder::encode` {#v1-chunk-encoder-encode}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-encoder-encode}}

将输入载荷编码为一个分块，包括十六进制长度与 CRLF 分隔符。此处应提供非空载荷，结束消息时调用 `finish()` 生成终止分块和可选尾字段。

### `riwo::http::v1::chunk_encoder::finish` {#v1-chunk-encoder-finish}

{{signature:riwo.http.protocol.http1-codec.v1-chunk-encoder-finish}}

格式化长度为零的末尾分块及可选尾字段。

## 错误 {#errors}

expected 结果会报告无效起始行、字段、分帧、解析器使用错误和超限。遇到 EOF 时分块消息仍未完成，会返回 unexpected_eof。

## 参见 {#related}

{{page:api.http.protocol}}
