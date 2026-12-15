HTTP/1 编解码器序列化消息头，并增量解析消息头和分块消息体。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/v1/codec.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

每次调用解析器后，应保留未消费字节。解析结果描述后续消息体的分帧方式；按结果选择使用分块解码器、按 Content-Length 计数，或以传输 EOF 作为消息体结束。

## 公开 API <a name="declarations"></a>

### `riwo::http::v1::body_framing` <a name="v1-body-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing -->

标明在头部之后如何确定消息体边界。

### `riwo::http::v1::body_framing::none` <a name="v1-body-framing-none"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-none -->

消息没有消息体载荷。

### `riwo::http::v1::body_framing::content_length` <a name="v1-body-framing-content-length"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-content-length -->

消息体有已声明的字节长度。

### `riwo::http::v1::body_framing::chunked` <a name="v1-body-framing-chunked"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-chunked -->

消息体以分块传输，最后包含终止块和可选尾字段。

### `riwo::http::v1::body_framing::until_eof` <a name="v1-body-framing-until-eof"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-body-framing-until-eof -->

消息体在传输到达 EOF 时结束。

### `riwo::http::v1::request_target_form` <a name="v1-request-target-form"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form -->

选择请求目标的线路语法。

### `riwo::http::v1::request_target_form::origin` <a name="v1-request-target-form-origin"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-origin -->

origin-form 使用路径和可选查询字符串，适用于发往源站的请求。

### `riwo::http::v1::request_target_form::absolute` <a name="v1-request-target-form-absolute"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-absolute -->

absolute-form 使用完整绝对 URI，例如发往正向代理的请求。

### `riwo::http::v1::request_target_form::authority` <a name="v1-request-target-form-authority"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-authority -->

authority-form 使用主机和端口，例如 CONNECT 请求。

### `riwo::http::v1::request_target_form::asterisk` <a name="v1-request-target-form-asterisk"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-target-form-asterisk -->

asterisk-form 序列化星号目标，例如针对整个服务器的 OPTIONS 请求。

### `riwo::http::v1::connection_disposition` <a name="v1-connection-disposition"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-connection-disposition -->

选择响应结束后是否可以保持 HTTP/1 连接打开。

### `riwo::http::v1::connection_disposition::keep_alive` <a name="v1-connection-disposition-keep-alive"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-connection-disposition-keep-alive -->

分帧方式与协议允许时，要求保持连接。

### `riwo::http::v1::connection_disposition::close` <a name="v1-connection-disposition-close"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-connection-disposition-close -->

指示消息结束后关闭连接。

### `riwo::http::v1::serialized_head` <a name="v1-serialized-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head -->

序列化所得的头部字节及分帧决定。

### `riwo::http::v1::serialized_head::wire` <a name="v1-serialized-head-wire"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head-wire -->

拥有序列化的起始行与字段字节，到消息体之前为止。

### `riwo::http::v1::serialized_head::framing` <a name="v1-serialized-head-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head-framing -->

为后续消息体选择的分帧方式。

### `riwo::http::v1::serialized_head::close_after_message` <a name="v1-serialized-head-close-after-message"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialized-head-close-after-message -->

指示发送完序列化的消息后是否应关闭连接。

### `riwo::http::v1::parsed_request_head` <a name="v1-parsed-request-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head -->

已解析的 HTTP/1 请求头和消息体分帧元数据。

### `riwo::http::v1::parsed_request_head::head` <a name="v1-parsed-request-head-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-head -->

请求起始行数据与字段集合。

### `riwo::http::v1::parsed_request_head::version` <a name="v1-parsed-request-head-version"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-version -->

从请求行解析出的 HTTP/1 版本。

### `riwo::http::v1::parsed_request_head::framing` <a name="v1-parsed-request-head-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-framing -->

根据请求字段和方法选择的分帧方式。

### `riwo::http::v1::parsed_request_head::content_length` <a name="v1-parsed-request-head-content-length"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-content-length -->

分帧方式为 Content-Length 时的已声明消息体长度。

### `riwo::http::v1::parsed_request_head::close_after_message` <a name="v1-parsed-request-head-close-after-message"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-request-head-close-after-message -->

请求消息结束后是否应关闭连接。

### `riwo::http::v1::parsed_response_head` <a name="v1-parsed-response-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head -->

已解析的 HTTP/1 响应头和消息体分帧元数据。

### `riwo::http::v1::parsed_response_head::head` <a name="v1-parsed-response-head-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-head -->

响应状态与收到的字段集合。

### `riwo::http::v1::parsed_response_head::version` <a name="v1-parsed-response-head-version"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-version -->

从状态行解析出的 HTTP/1 版本。

### `riwo::http::v1::parsed_response_head::framing` <a name="v1-parsed-response-head-framing"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-framing -->

结合请求上下文为响应消息体选用的分帧方式。

### `riwo::http::v1::parsed_response_head::content_length` <a name="v1-parsed-response-head-content-length"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-content-length -->

分帧方式为 Content-Length 时的已声明消息体长度。

### `riwo::http::v1::parsed_response_head::close_after_message` <a name="v1-parsed-response-head-close-after-message"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-parsed-response-head-close-after-message -->

响应消息结束后是否关闭连接。

### `riwo::http::v1::head_parse_result` <a name="v1-head-parse-result"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result -->

以已解析头类型为模板参数的增量解析结果。

### `riwo::http::v1::head_parse_result::consumed` <a name="v1-head-parse-result-consumed"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result-consumed -->

本次调用消费的输入字节数。

### `riwo::http::v1::head_parse_result::head` <a name="v1-head-parse-result-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result-head -->

解析完成后包含已解析头。

### `riwo::http::v1::head_parse_result::needs_input` <a name="v1-head-parse-result-needs-input"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-head-parse-result-needs-input -->

表明还需接收数据以完成头部解析。

### `riwo::http::v1::serialize_request_head` <a name="v1-serialize-request-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialize-request-head -->

按所指定的 HTTP/1 版本、消息体模式和目标形式校验并序列化请求头。

### `riwo::http::v1::serialize_response_head` <a name="v1-serialize-response-head"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-serialize-response-head -->

按所选状态、消息体模式、版本与连接处置方式校验并序列化响应头。

### `riwo::http::v1::request_parser` <a name="v1-request-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser -->

单个 HTTP/1 请求头的增量解析器。

### `riwo::http::v1::request_parser::request_parser` <a name="v1-request-parser-request-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-request-parser -->

构造空解析器并复制所给解析限制。

### `riwo::http::v1::request_parser::~request_parser` <a name="v1-request-parser-destroy-request-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-destroy-request-parser -->

销毁解析器及已缓存的不完整头。

### `riwo::http::v1::request_parser::request_parser` <a name="v1-request-parser-request-parser-2"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-request-parser-2 -->

转移已有的输入缓冲区和请求解析状态。

### `riwo::http::v1::request_parser::operator =` <a name="v1-request-parser-assign"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-assign -->

从源对象移动状态以替换请求解析器状态。

### `riwo::http::v1::request_parser::ingest` <a name="v1-request-parser-ingest"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-ingest -->

消费可用字节直到请求头完整或需要更多输入。按返回的已消费计数保留剩余输入。

### `riwo::http::v1::request_parser::reset` <a name="v1-request-parser-reset"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-reset -->

清空请求解析状态，准备新消息。

### `riwo::http::v1::request_parser::complete` <a name="v1-request-parser-complete"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-request-parser-complete -->

报告是否已解析出完整请求头。

### `riwo::http::v1::response_parser` <a name="v1-response-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser -->

单个 HTTP/1 响应头的增量解析器。

### `riwo::http::v1::response_parser::response_parser` <a name="v1-response-parser-response-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-response-parser -->

配置解析限制，以及是否将响应按 HEAD 请求的响应来分帧。

### `riwo::http::v1::response_parser::~response_parser` <a name="v1-response-parser-destroy-response-parser"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-destroy-response-parser -->

销毁响应解析器与缓存的不完整头部字节。

### `riwo::http::v1::response_parser::response_parser` <a name="v1-response-parser-response-parser-2"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-response-parser-2 -->

转移响应解析状态及缓存输入。

### `riwo::http::v1::response_parser::operator =` <a name="v1-response-parser-assign"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-assign -->

移动传入解析器的状态以替换当前响应解析状态。

### `riwo::http::v1::response_parser::ingest` <a name="v1-response-parser-ingest"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-ingest -->

消费可用字节直至一个响应头的末尾，并报告消耗的输入量。

### `riwo::http::v1::response_parser::reset` <a name="v1-response-parser-reset"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-reset -->

清空解析状态，并设置下一份响应的 HEAD 请求上下文。

### `riwo::http::v1::response_parser::complete` <a name="v1-response-parser-complete"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-response-parser-complete -->

报告是否已解析出完整响应头。

### `riwo::http::v1::chunk_decode_result` <a name="v1-chunk-decode-result"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result -->

分块解码调用的进度和已解码内容。

### `riwo::http::v1::chunk_decode_result::consumed` <a name="v1-chunk-decode-result-consumed"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-consumed -->

从所给缓冲区消费的线路字节数。

### `riwo::http::v1::chunk_decode_result::data` <a name="v1-chunk-decode-result-data"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-data -->

本次调用产生的自有解码消息体字节。

### `riwo::http::v1::chunk_decode_result::trailers` <a name="v1-chunk-decode-result-trailers"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-trailers -->

尾字段部分完成时可提供的尾字段集合。

### `riwo::http::v1::chunk_decode_result::message_end` <a name="v1-chunk-decode-result-message-end"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-message-end -->

本次调用是否到达分块消息末尾。

### `riwo::http::v1::chunk_decode_result::needs_input` <a name="v1-chunk-decode-result-needs-input"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decode-result-needs-input -->

不完整分帧是否需要更多输入。

### `riwo::http::v1::chunk_decoder` <a name="v1-chunk-decoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder -->

增量解码 HTTP/1 分块传输编码。

### `riwo::http::v1::chunk_decoder::chunk_decoder` <a name="v1-chunk-decoder-chunk-decoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-chunk-decoder -->

使用调用方提供的内容与尾字段限制构造解码器。

### `riwo::http::v1::chunk_decoder::~chunk_decoder` <a name="v1-chunk-decoder-destroy-chunk-decoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-destroy-chunk-decoder -->

释放分块解码器和缓冲状态。

### `riwo::http::v1::chunk_decoder::chunk_decoder` <a name="v1-chunk-decoder-chunk-decoder-2"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-chunk-decoder-2 -->

转移正在处理的分块消息状态。

### `riwo::http::v1::chunk_decoder::operator =` <a name="v1-chunk-decoder-assign"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-assign -->

用传入解码器转移来的状态替换当前状态。

### `riwo::http::v1::chunk_decoder::ingest` <a name="v1-chunk-decoder-ingest"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-ingest -->

消费分块线路字节，返回本次解出的载荷、尾字段和进度。

### `riwo::http::v1::chunk_decoder::finish_input` <a name="v1-chunk-decoder-finish-input"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-finish-input -->

报告输入 EOF。若消息尚未到达最终分块及尾字段终止处，则返回 unexpected_eof。

### `riwo::http::v1::chunk_decoder::reset` <a name="v1-chunk-decoder-reset"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-reset -->

重置分帧状态，准备新的分块消息。

### `riwo::http::v1::chunk_decoder::complete` <a name="v1-chunk-decoder-complete"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-decoder-complete -->

是否已处理最终分块和尾字段。

### `riwo::http::v1::chunk_encoder` <a name="v1-chunk-encoder"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-encoder -->

对消息体数据与最终分块进行编码的无状态辅助类型。

### `riwo::http::v1::chunk_encoder::encode` <a name="v1-chunk-encoder-encode"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-encoder-encode -->

将输入载荷编码为一个分块，包括十六进制长度与 CRLF 分隔符。此处应提供非空载荷，结束消息时调用 `finish()` 生成终止分块和可选尾字段。

### `riwo::http::v1::chunk_encoder::finish` <a name="v1-chunk-encoder-finish"></a>

<!-- signature:riwo.http.protocol.http1-codec.v1-chunk-encoder-finish -->

格式化长度为零的末尾分块及可选尾字段。

## 错误 <a name="errors"></a>

expected 结果会报告无效起始行、字段、分帧、解析器使用错误和超限。遇到 EOF 时分块消息仍未完成，会返回 unexpected_eof。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
