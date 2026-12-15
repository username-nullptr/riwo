## 概述 <a name="overview"></a>

WebSocket 协议接口负责解析和生成握手头字段及数据帧。将 WebSocket 接入已有 HTTP 栈或自定义传输层时，可以使用这些接口。用已连接的流收发完整消息时，参见 [WebSocket stream 消息、帧与关闭](stream-api.md)。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/protocol/handshake.h>` 使用 HTTP 握手函数，包含 `<riwo/websocket/protocol/parser.h>` 解析入站帧，包含 `<riwo/websocket/protocol/generator.h>` 生成出站帧。链接 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 行为 <a name="behavior"></a>

## 声明 <a name="declarations"></a>

以下条目说明握手、扩展、帧、关闭负载、解析器、生成器和错误声明。

## 开始握手 <a name="opening-handshake"></a>

### `opening_request` <a name="opening-request"></a>

<!-- signature:riwo.websocket.opening-request -->

保存客户端密钥、候选子协议和扩展列表，供校验握手时使用。

### `opening_response` <a name="opening-response"></a>

<!-- signature:riwo.websocket.opening-response -->

请求拥有客户端密钥、提供的子协议列表和扩展列表。响应拥有选定的子协议（如果有）及协商出的扩展。

### `make_client_key()` <a name="make-client-key"></a>

<!-- signature:riwo.websocket.make-client-key -->

将调用方提供的 16 字节随机数编码为独立的 Base64 字符串。每次客户端握手均应生成新的随机数。

### `make_accept_key()` <a name="make-accept-key"></a>

<!-- signature:riwo.websocket.make-accept-key -->

根据客户端编码后的密钥计算服务端接受密钥。函数会去掉两端的 HTTP 空白字符，客户端密钥无效时返回 `errc::invalid_upgrade`。

### `make_opening_request_headers()` <a name="make-opening-request-headers"></a>

<!-- signature:riwo.websocket.make-opening-request-headers -->

生成握手请求的 WebSocket 头字段。HTTP/1.1 的结果还包含 `Connection` 和 `Upgrade`。调用方填写 HTTP 方法及其余请求头。密钥、子协议或扩展语法无效时返回 `errc::invalid_upgrade`。

### `parse_opening_request()` <a name="parse-opening-request"></a>

<!-- signature:riwo.websocket.parse-opening-request -->

HTTP/1.1 传入 GET 请求和头字段。HTTP/2 传入 CONNECT 请求，并指明传输层收到的是否为扩展 CONNECT。函数检查 WebSocket 版本、客户端密钥及子协议和扩展的语法。WebSocket 版本缺失或不受支持时返回 `errc::unsupported_version`，其他格式错误返回 `errc::invalid_upgrade`。

### `make_opening_response_headers()` <a name="make-opening-response-headers"></a>

<!-- signature:riwo.websocket.make-opening-response-headers -->

传入已验证的握手请求及服务端选项。函数生成 `Sec-WebSocket-Accept`，并写入所选子协议与扩展。选择请求中未提供的子协议会返回 `errc::unsupported_subprotocol`。调用前应根据应用的策略完成扩展协商。

### `parse_opening_response()` <a name="parse-opening-response"></a>

<!-- signature:riwo.websocket.parse-opening-response -->

传入最初发给服务端的握手请求。HTTP/1.1 响应须包含状态码 101 和升级头字段，HTTP/2 响应须是 2xx。函数检查接受密钥和选定的子协议，并解析扩展内容。调用方需根据原来的请求和支持的选项验证扩展。

## 扩展 <a name="extensions"></a>

### `extension_parameter` <a name="extension-parameter"></a>

<!-- signature:riwo.websocket.extension-parameter -->

参数名和可选值拥有各自的字符串。空的可选值代表只包含名称的参数。

### `extension` <a name="extension"></a>

<!-- signature:riwo.websocket.extension -->

拥有扩展名及有序的参数列表。

### `permessage_deflate_options` <a name="permessage-deflate-options"></a>

<!-- signature:riwo.websocket.permessage-deflate-options -->

客户端和服务端各自的 no-context-takeover 标志要求在消息之间重置压缩状态。窗口位数范围是 8 到 15。在发出协商请求时，可以设置 `offer_client_max_window_bits` 来声明没有具体值的参数。

### `permessage_deflate_extension()` <a name="permessage-deflate-extension"></a>

<!-- signature:riwo.websocket.permessage-deflate-extension.default -->

生成扩展提议，要求客户端和服务端都不在消息间保留压缩上下文。

#### `permessage_deflate_extension(options)` <a name="permessage-deflate-with-options"></a>

<!-- signature:riwo.websocket.permessage-deflate-extension.options -->

将传入的上下文保留标志和窗口参数序列化为扩展值。可以提议客户端窗口参数而不附带具体值。

### `is_permessage_deflate_extension()` <a name="is-permessage-deflate-extension"></a>

<!-- signature:riwo.websocket.is-permessage-deflate-extension -->

区分大小写地检查扩展名和参数语法。参数不受支持、重复或窗口位数超出范围时返回 `false`。

## 帧类型 <a name="frame-representation"></a>

### `role` <a name="role"></a>

<!-- signature:riwo.websocket.role -->

在 `frame_codec_config` 中设置本地端的角色。服务端解析器接收有掩码的入站帧，客户端解析器接收无掩码的入站帧。

### `reserved_bit` <a name="reserved-bit"></a>

<!-- signature:riwo.websocket.reserved-bit -->

标识三个 RSV 位中的一个。通过 `reserved_bits` 表示协商后的扩展需要占用的位组合。

### `reserved_bits` <a name="reserved-bits"></a>

项目通过标志声明宏从 `reserved_bit` 生成 `reserved_bits` 类型别名。

帧头中的 RSV1、RSV2、RSV3 位可组成标志集。只设置已协商扩展允许的位。

### `opcode` <a name="opcode"></a>

<!-- signature:riwo.websocket.opcode -->

`text` 和 `binary` 开始数据消息，`continuation` 承载后续分片，`close`、`ping` 和 `pong` 是控制操作码。

### `frame_codec_config` <a name="frame-codec-config"></a>

<!-- signature:riwo.websocket.frame-codec-config -->

默认角色是客户端，帧负载上限是 16 MiB。将 `max_frame_size` 设为零可取消这个上限。默认的 `allowed_rsv` 是空标志集。

### `masking_key` <a name="masking-key"></a>

<!-- signature:riwo.websocket.masking-key -->

拥有 4 字节掩码。客户端编码每一帧时都应使用新的不可预测的掩码。

### `frame_header` <a name="frame-header"></a>

<!-- signature:riwo.websocket.frame-header -->

包含最后分片标志、RSV 位集合、操作码、负载字节数以及可选的掩码。生成客户端出站帧时设置 `mask`。

## 解析帧 <a name="parsing-frames"></a>

### `frame_parser` <a name="frame-parser"></a>

<!-- signature:riwo.websocket.frame-parser -->

仅可移动的帧解析器，可跨输入缓冲区保存分帧状态。同一实例上的调用需串行执行。

#### `~frame_parser()` <a name="frame-parser-destructor"></a>

<!-- signature:riwo.websocket.frame-parser.destructor -->

释放已保存的解析状态，包括尚未完成的帧头或帧。

#### `frame_parser(frame_parser&&)` <a name="frame-parser-move-constructor"></a>

<!-- signature:riwo.websocket.frame-parser.move-constructor -->

转移源解析器的当前状态，包括尚未解析完整的帧。

#### `frame_parser::operator=(frame_parser&&)` <a name="frame-parser-move-assignment"></a>

<!-- signature:riwo.websocket.frame-parser.move-assignment -->

移动传入解析器的状态以替换当前解析状态。

### `frame_parser(config)` <a name="frame-parser-constructor"></a>

<!-- signature:riwo.websocket.frame-parser.constructor -->

每个入站字节流创建一个解析器，传入本地角色和协商后的帧选项。解析器可以移动，保存部分帧头、帧的剩余字节数及消息分片状态。对同一解析器实例的调用需串行执行。

### `frame_parser::parse()` <a name="frame-parser-parse"></a>

<!-- signature:riwo.websocket.frame-parser.parse -->

传入传输层已收到的字节。输入按 `consumed` 向前推进，如剩余数据包含后续帧，再次传入。解析器每次返回一段负载，也可能仅消费未完整的帧头。有掩码时，调用方需要先解除掩码再使用负载。

### `frame_parse_result` <a name="frame-parse-result"></a>

<!-- signature:riwo.websocket.frame-parse-result -->

`header_ready` 表示本次调用完成帧头解析。此时读取 `header()` 并保留掩码，直到该帧的所有负载处理完成。`payload` 引用调用方的输入缓冲区，`payload_offset` 是这段数据在当前帧负载中的偏移。最后一段负载或空帧完成时，`frame_finished` 为真。

### 查询解析状态 <a name="parser-observations"></a>

#### `frame_parser::header()` <a name="frame-parser-header"></a>

<!-- signature:riwo.websocket.frame-parser.header -->

借用当前已解析的帧头。在 `header_ready` 为真后读取，且若后续解析另一帧头后仍需使用，请先复制。

#### `frame_parser::payload_remaining()` <a name="frame-parser-payload-remaining"></a>

<!-- signature:riwo.websocket.frame-parser.payload-remaining -->

返回当前帧尚待接收的负载字节数。

#### `frame_parser::config()` <a name="frame-parser-config"></a>

<!-- signature:riwo.websocket.frame-parser.config -->

返回解析器当前编解码设置的副本，包括端点角色和分帧选项。

#### `frame_parser::failed()` <a name="frame-parser-failed"></a>

<!-- signature:riwo.websocket.frame-parser.failed -->

解析器记录错误后返回 true。重新输入一组帧前应先重置解析器。

#### `frame_parser::last_error()` <a name="frame-parser-last-error"></a>

<!-- signature:riwo.websocket.frame-parser.last-error -->

返回已记录的错误码。重置前，后续解析调用会继续报告同一错误。

### `frame_parser::reset()` <a name="frame-parser-reset"></a>

<!-- signature:riwo.websocket.frame-parser.reset -->

清除部分帧头、负载和消息分片状态，以及记录的错误。继续使用原有配置。重新从帧的起始字节开始传入数据。

## 生成帧 <a name="generating-frames"></a>

### `encoded_frame_header` <a name="encoded-frame-header"></a>

<!-- signature:riwo.websocket.encoded-frame-header -->

拥有最多 14 字节的帧头存储，记录其中实际使用的字节数。

### `encoded_frame_header::buffer()` <a name="encoded-frame-header-buffer"></a>

<!-- signature:riwo.websocket.encoded-frame-header.buffer -->

返回已使用字节的视图。传输层写入完成前，保持编码结果对象存活且内容不变。

### `encode_frame_header()` <a name="encode-frame-header"></a>

<!-- signature:riwo.websocket.encode-frame-header -->

验证帧头，再按网络字节序写入结果。可能的错误包括未知操作码、不允许的 RSV 位、无效长度、过大或分片的控制帧，以及掩码与本地角色不匹配。函数仅生成帧头，负载由调用方单独发送。

### 为负载应用掩码 <a name="apply-mask"></a>

<!-- signature:riwo.websocket.apply-mask -->

`apply_mask()` 在可写缓冲区中就地异或。传入负载片段在帧内的偏移，让掩码从正确的字节开始。再使用同一掩码和偏移调用一次可还原数据。

### `mask_copy()` <a name="mask-copy"></a>

<!-- signature:riwo.websocket.mask-copy -->

边复制边对负载应用掩码，并返回写入字节数。支持缓冲区重叠。目标容量不足时返回 `std::errc::no_buffer_space`。

## 关闭负载 <a name="close-payloads"></a>

### `close_code` <a name="close-code"></a>

<!-- signature:riwo.websocket.close-code -->

列出 Riwo 支持的标准关闭状态码。

### `close_frame` <a name="close-frame"></a>

<!-- signature:riwo.websocket.close-frame -->

拥有一个状态码及其原因。默认状态码为 `normal_closure`，原因默认为空。

#### `close_frame(close_code, text)` <a name="close-frame-constructor-code"></a>

<!-- signature:riwo.websocket.close-frame.constructor-code -->

将枚举项转换为数字状态码并存储可选的原因文本。

#### `close_frame(uint16_t, text)` <a name="close-frame-constructor-number"></a>

<!-- signature:riwo.websocket.close-frame.constructor-number -->

存储数字状态码和可选原因。关闭负载编码时会校验这两个值。

### `close_payload_view` <a name="close-payload-view"></a>

<!-- signature:riwo.websocket.close-payload-view -->

没有关闭码表示空关闭负载，此时原因也必须为空。原因字符串视图借用原始字节。

### `encoded_close_payload` <a name="encoded-close-payload"></a>

<!-- signature:riwo.websocket.encoded-close-payload -->

拥有最多 125 字节的编码后负载。

### `encoded_close_payload::buffer()` <a name="encoded-close-payload-buffer"></a>

<!-- signature:riwo.websocket.encoded-close-payload.buffer -->

返回已使用字节的视图。传输层写入完成前，保持该对象存活且内容不变。

### `encode_close_payload(frame)` <a name="encode-close-payload"></a>

<!-- signature:riwo.websocket.encode-close-payload.frame -->

将帧拥有的关闭码和原因编码为独立的关闭负载。采用与视图重载相同的校验规则。

#### `encode_close_payload(payload)` <a name="encode-close-payload-view"></a>

<!-- signature:riwo.websocket.encode-close-payload.view -->

接收借用视图。未提供关闭码时要求原因为空，并生成空负载。提供关闭码时使用两个网络字节序字节编码关闭码，后接最多 123 字节的 UTF-8 原因。关闭码无效、原因过长和 UTF-8 无效会返回各自的协议错误。

### `decode_close_payload()` <a name="decode-close-payload"></a>

<!-- signature:riwo.websocket.decode-close-payload -->

传入已去除掩码的完整关闭负载。零字节输入成功，结果没有状态码。单字节、无效状态码或超过 125 字节的输入返回 `protocol_errc::invalid_close_payload`。原因的 UTF-8 无效时返回 `protocol_errc::invalid_utf8`。结果中的原因引用输入缓冲区。

### `is_valid_close_code()` <a name="is-valid-close-code"></a>

<!-- signature:riwo.websocket.is-valid-close-code -->

接受 `close_code` 中定义的值，以及从 3000 到 4999 的数字状态码。

## 错误类别和操作码判断 <a name="errors"></a>

### `protocol_errc` <a name="protocol-errc"></a>

<!-- signature:riwo.websocket.protocol-errc -->

帧解析或编码遇到无效的结构、分片或负载时，使用该错误类别。

### `protocol_error_category()` <a name="protocol-error-category"></a>

<!-- signature:riwo.websocket.protocol-error-category -->

返回用于分帧、分片和负载错误的共享错误类别。

#### `make_error_code(protocol_errc)` <a name="make-error-code-protocol"></a>

<!-- signature:riwo.websocket.make-error-code.protocol -->

将协议错误枚举值转换为协议类别的错误码，可用于比较解析或编码失败。

### `close_code_for()` <a name="close-code-for"></a>

<!-- signature:riwo.websocket.close-code-for -->

将无效的 UTF-8 映射为 `invalid_payload`，将超长帧映射为 `message_too_big`，其余协议错误映射为 `protocol_error`。

### `errc` <a name="errc"></a>

<!-- signature:riwo.websocket.errc -->

表示握手、重定向策略、流状态及写入队列相关错误。流也可能返回底层连接的错误码。

| 值 | 编号 | 发生条件 |
| --- | ---: | --- |
| `handshake_rejected` | 1 | HTTP 响应或服务端校验器拒绝了打开握手。 |
| `invalid_upgrade` | 2 | 请求或响应字段无法构成有效的 WebSocket 升级。 |
| `invalid_accept_key` | 3 | 服务端 HTTP/1 accept key 与握手请求不匹配。 |
| `unsupported_version` | 4 | 请求未提出受支持的 WebSocket 版本。 |
| `unsupported_subprotocol` | 5 | 子协议选择无效，或必须选择子协议时没有匹配项。 |
| `unsupported_extension` | 6 | 扩展要约、响应或流所要求的扩展不受支持。 |
| `redirect_limit_exceeded` | 7 | 跟踪本次重定向会超过请求的重定向预算。 |
| `insecure_redirect` | 8 | 请求策略拒绝从 wss 重定向到 ws。 |
| `message_too_big` | 9 | 消息超过配置的消息长度限制。 |
| `write_queue_full` | 10 | 应用写队列没有容纳此项操作的容量。 |
| `already_open` | 11 | 应用请求在已不是空闲状态的流上采用连接。 |
| `not_open` | 12 | 此项操作要求使用已打开的流。 |
| `closing` | 13 | 关闭握手已经在进行。 |
| `closed` | 14 | 流的传输已经关闭。 |

### `error_category()` <a name="error-category"></a>

<!-- signature:riwo.websocket.error-category -->

返回用于 WebSocket 操作错误的共享错误类别，例如开启握手或流状态错误。

#### `make_error_code(errc)` <a name="make-error-code-operation"></a>

<!-- signature:riwo.websocket.make-error-code.operation -->

将操作错误枚举值转换为 WebSocket 操作类别中可比较的错误码。

### 判断操作码 <a name="opcode-predicates"></a>

#### `is_known_opcode()` <a name="is-known-opcode"></a>

<!-- signature:riwo.websocket.is-known-opcode -->

对已定义的六种操作码返回 true，包括 continuation、text、binary、close、ping 和 pong。

#### `is_control_opcode()` <a name="is-control-opcode"></a>

<!-- signature:riwo.websocket.is-control-opcode -->

识别 close、ping 和 pong 三种控制操作码。

#### `is_data_opcode()` <a name="is-data-opcode"></a>

<!-- signature:riwo.websocket.is-data-opcode -->

识别用于开始数据消息的 text 和 binary 操作码。continuation 需要单独判断。

## 成员、重载与值 <a name="member-reference"></a>

包含 `<riwo/websocket/cxx/configs.h>` 可查询已安装构建的压缩支持。生成的 `RIWO_WEBSOCKET_ZLIB_SUPPORT` 宏也反映同名 CMake 选项。可用按位运算符将 `reserved_bit` 组合成 `reserved_bits`，例如 `reserved_bit::rsv1 | reserved_bit::rsv2`。两个 WebSocket 错误枚举均支持转换为构建选定的错误码后端类型。

### `encoded_frame_header` <a name="members-protocol-encoded-frame-header"></a>

#### `riwo::websocket::encoded_frame_header::storage` <a name="encoded-frame-header-storage"></a>

<!-- signature:riwo.websocket.encoded-frame-header.storage -->

最多存储 14 字节的已编码帧头。用 `buffer()` 获取其中已使用的前缀。

#### `riwo::websocket::encoded_frame_header::size` <a name="encoded-frame-header-size"></a>

<!-- signature:riwo.websocket.encoded-frame-header.size -->

`storage` 中已使用的字节数。默认值为 0。

### `encoded_close_payload` <a name="members-protocol-encoded-close-payload"></a>

#### `riwo::websocket::encoded_close_payload::storage` <a name="encoded-close-payload-storage"></a>

<!-- signature:riwo.websocket.encoded-close-payload.storage -->

存储已编码的关闭状态码及原因，最多 125 字节。用 `buffer()` 获取其中已使用的前缀。

#### `riwo::websocket::encoded_close_payload::size` <a name="encoded-close-payload-size"></a>

<!-- signature:riwo.websocket.encoded-close-payload.size -->

`storage` 中已编码关闭负载的字节数。

### `opening_request` <a name="members-protocol-opening-request"></a>

#### `riwo::websocket::opening_request::key` <a name="opening-request-key"></a>

<!-- signature:riwo.websocket.opening-request.key -->

持有 HTTP/1 WebSocket 握手密钥。扩展 CONNECT 不需要此密钥。

#### `riwo::websocket::opening_request::subprotocols` <a name="opening-request-subprotocols"></a>

<!-- signature:riwo.websocket.opening-request.subprotocols -->

持有请求的子协议令牌，按提议顺序排列。

#### `riwo::websocket::opening_request::extensions` <a name="opening-request-extensions"></a>

<!-- signature:riwo.websocket.opening-request.extensions -->

持有请求中的扩展提议及其参数。

### `opening_response` <a name="members-protocol-opening-response"></a>

#### `riwo::websocket::opening_response::subprotocol` <a name="opening-response-subprotocol"></a>

<!-- signature:riwo.websocket.opening-response.subprotocol -->

服务端在握手响应中选定的可选子协议。

#### `riwo::websocket::opening_response::extensions` <a name="opening-response-extensions"></a>

<!-- signature:riwo.websocket.opening-response.extensions -->

持有从响应中解析出的或将写入响应的协商扩展。

### `frame_parse_result` <a name="members-protocol-frame-parse-result"></a>

#### `riwo::websocket::frame_parse_result::consumed` <a name="frame-parse-result-consumed"></a>

<!-- signature:riwo.websocket.frame-parse-result.consumed -->

本次从输入中消费的字节数，包括帧头和负载字节。

#### `riwo::websocket::frame_parse_result::payload` <a name="frame-parse-result-payload"></a>

<!-- signature:riwo.websocket.frame-parse-result.payload -->

借用调用方输入缓冲区中的当前负载片段。请保持缓冲区有效，或复制所需字节。

#### `riwo::websocket::frame_parse_result::payload_offset` <a name="frame-parse-result-payload-offset"></a>

<!-- signature:riwo.websocket.frame-parse-result.payload-offset -->

返回的负载片段在当前帧负载中的字节偏移。分段应用掩码时使用此偏移。

#### `riwo::websocket::frame_parse_result::header_ready` <a name="frame-parse-result-header-ready"></a>

<!-- signature:riwo.websocket.frame-parse-result.header-ready -->

本次调用读完帧头时为真。此时可通过 `header()` 访问已解析的字段。

#### `riwo::websocket::frame_parse_result::frame_finished` <a name="frame-parse-result-frame-finished"></a>

<!-- signature:riwo.websocket.frame-parse-result.frame-finished -->

本次调用消费当前帧的最后一个字节时为真，也包括负载长度为零、只有帧头的情况。

### `role` <a name="members-protocol-role"></a>

#### `riwo::websocket::role::client` <a name="role-client"></a>

<!-- signature:riwo.websocket.role.client -->

采用客户端分帧规则。出站帧使用掩码，入站帧必须不带掩码。

#### `riwo::websocket::role::server` <a name="role-server"></a>

<!-- signature:riwo.websocket.role.server -->

采用服务端分帧规则。来自客户端的入站帧必须带掩码。

### `reserved_bit` <a name="members-protocol-reserved-bit"></a>

#### `riwo::websocket::reserved_bit::rsv1` <a name="reserved-bit-rsv1"></a>

<!-- signature:riwo.websocket.reserved-bit.rsv1 -->

第一个保留位。协商启用 `permessage-deflate` 后，用此位标记压缩消息。

#### `riwo::websocket::reserved_bit::rsv2` <a name="reserved-bit-rsv2"></a>

<!-- signature:riwo.websocket.reserved-bit.rsv2 -->

第二个保留位，仅在帧编解码器允许时可用。

#### `riwo::websocket::reserved_bit::rsv3` <a name="reserved-bit-rsv3"></a>

<!-- signature:riwo.websocket.reserved-bit.rsv3 -->

第三个保留位，仅在帧编解码器允许时可用。

### `extension_parameter` <a name="members-protocol-extension-parameter"></a>

#### `riwo::websocket::extension_parameter::name` <a name="extension-parameter-name"></a>

<!-- signature:riwo.websocket.extension-parameter.name -->

持有扩展提议或响应中的参数令牌。

#### `riwo::websocket::extension_parameter::value` <a name="extension-parameter-value"></a>

<!-- signature:riwo.websocket.extension-parameter.value -->

持有可选的参数值。空 optional 表示该参数未赋值。

### `extension` <a name="members-protocol-extension"></a>

#### `riwo::websocket::extension::name` <a name="extension-name"></a>

<!-- signature:riwo.websocket.extension.name -->

持有扩展令牌，例如 `permessage-deflate`。

#### `riwo::websocket::extension::parameters` <a name="extension-parameters"></a>

<!-- signature:riwo.websocket.extension.parameters -->

持有扩展的参数列表。

### `permessage_deflate_options` <a name="members-protocol-permessage-deflate-options"></a>

#### `riwo::websocket::permessage_deflate_options::server_no_context_takeover` <a name="permessage-deflate-options-server-no-context-takeover"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.server-no-context-takeover -->

请求服务端在消息之间重置压缩上下文。

#### `riwo::websocket::permessage_deflate_options::client_no_context_takeover` <a name="permessage-deflate-options-client-no-context-takeover"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.client-no-context-takeover -->

请求客户端在消息之间重置压缩上下文。

#### `riwo::websocket::permessage_deflate_options::server_max_window_bits` <a name="permessage-deflate-options-server-max-window-bits"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.server-max-window-bits -->

服务端 DEFLATE 窗口的可选上限，用以 2 为底的指数表示。

#### `riwo::websocket::permessage_deflate_options::client_max_window_bits` <a name="permessage-deflate-options-client-max-window-bits"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.client-max-window-bits -->

客户端 DEFLATE 窗口的可选上限，用以 2 为底的指数表示。

#### `riwo::websocket::permessage_deflate_options::offer_client_max_window_bits` <a name="permessage-deflate-options-offer-client-max-window-bits"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.offer-client-max-window-bits -->

未提供明确值时，在提议中包含不带值的 `client_max_window_bits` 参数。

### `frame_codec_config` <a name="members-protocol-frame-codec-config"></a>

#### `riwo::websocket::frame_codec_config::local_role` <a name="frame-codec-config-local-role"></a>

<!-- signature:riwo.websocket.frame-codec-config.local-role -->

选择本端采用客户端还是服务端的掩码规则。

#### `riwo::websocket::frame_codec_config::max_frame_size` <a name="frame-codec-config-max-frame-size"></a>

<!-- signature:riwo.websocket.frame-codec-config.max-frame-size -->

可接收的帧负载字节数上限。设为 0 表示不检查此上限。

#### `riwo::websocket::frame_codec_config::allowed_rsv` <a name="frame-codec-config-allowed-rsv"></a>

<!-- signature:riwo.websocket.frame-codec-config.allowed-rsv -->

编解码器配置显式允许使用的保留位。

### `opcode` <a name="members-protocol-opcode"></a>

#### `riwo::websocket::opcode::continuation` <a name="opcode-continuation"></a>

<!-- signature:riwo.websocket.opcode.continuation -->

延续当前的分片数据消息。

#### `riwo::websocket::opcode::text` <a name="opcode-text"></a>

<!-- signature:riwo.websocket.opcode.text -->

开始一条文本数据消息。

#### `riwo::websocket::opcode::binary` <a name="opcode-binary"></a>

<!-- signature:riwo.websocket.opcode.binary -->

开始一条二进制数据消息。

#### `riwo::websocket::opcode::close` <a name="opcode-close"></a>

<!-- signature:riwo.websocket.opcode.close -->

关闭控制帧，用于发起或确认连接关闭。

#### `riwo::websocket::opcode::ping` <a name="opcode-ping"></a>

<!-- signature:riwo.websocket.opcode.ping -->

请求对端返回带有相同负载的 Pong。

#### `riwo::websocket::opcode::pong` <a name="opcode-pong"></a>

<!-- signature:riwo.websocket.opcode.pong -->

回应 Ping，也可主动发送。

### `close_code` <a name="members-protocol-close-code"></a>

#### `riwo::websocket::close_code::normal_closure` <a name="close-code-normal-closure"></a>

<!-- signature:riwo.websocket.close-code.normal-closure -->

对端已完成此次连接的用途，正在正常关闭连接。

#### `riwo::websocket::close_code::going_away` <a name="close-code-going-away"></a>

<!-- signature:riwo.websocket.close-code.going-away -->

端点即将离开，例如服务即将关闭。

#### `riwo::websocket::close_code::protocol_error` <a name="close-code-protocol-error"></a>

<!-- signature:riwo.websocket.close-code.protocol-error -->

对端检测到 WebSocket 协议错误。

#### `riwo::websocket::close_code::unsupported_data` <a name="close-code-unsupported-data"></a>

<!-- signature:riwo.websocket.close-code.unsupported-data -->

对端无法接受所提供的数据类型。

#### `riwo::websocket::close_code::invalid_payload` <a name="close-code-invalid-payload"></a>

<!-- signature:riwo.websocket.close-code.invalid-payload -->

消息包含无效负载数据，例如格式不正确的 UTF-8 文本。

#### `riwo::websocket::close_code::policy_violation` <a name="close-code-policy-violation"></a>

<!-- signature:riwo.websocket.close-code.policy-violation -->

消息违反了对端的策略。

#### `riwo::websocket::close_code::message_too_big` <a name="close-code-message-too-big"></a>

<!-- signature:riwo.websocket.close-code.message-too-big -->

消息超过对端支持的大小上限。

#### `riwo::websocket::close_code::mandatory_extension` <a name="close-code-mandatory-extension"></a>

<!-- signature:riwo.websocket.close-code.mandatory-extension -->

客户端要求的扩展未能与服务端协商成功。

#### `riwo::websocket::close_code::internal_error` <a name="close-code-internal-error"></a>

<!-- signature:riwo.websocket.close-code.internal-error -->

服务端的内部异常导致其无法完成请求。

#### `riwo::websocket::close_code::service_restart` <a name="close-code-service-restart"></a>

<!-- signature:riwo.websocket.close-code.service-restart -->

服务正在重启。

#### `riwo::websocket::close_code::try_again_later` <a name="close-code-try-again-later"></a>

<!-- signature:riwo.websocket.close-code.try-again-later -->

对端表示可以稍后重试操作。

#### `riwo::websocket::close_code::bad_gateway` <a name="close-code-bad-gateway"></a>

<!-- signature:riwo.websocket.close-code.bad-gateway -->

网关或代理收到了无效的上游响应。

### `close_frame` <a name="members-protocol-close-frame"></a>

#### `riwo::websocket::close_frame::code` <a name="close-frame-code"></a>

<!-- signature:riwo.websocket.close-frame.code -->

编码到关闭负载中的状态码，默认为 `normal_closure`。

#### `riwo::websocket::close_frame::reason` <a name="close-frame-reason"></a>

<!-- signature:riwo.websocket.close-frame.reason -->

持有 UTF-8 格式的关闭原因。编码时会校验 UTF-8 格式和控制帧总大小。

#### `riwo::websocket::close_frame::close_frame` <a name="close-frame-construct-default"></a>

<!-- signature:riwo.websocket.close-frame.construct-default -->

构造一个原因文本为空的正常关闭帧。

### `close_payload_view` <a name="members-protocol-close-payload-view"></a>

#### `riwo::websocket::close_payload_view::code` <a name="close-payload-view-code"></a>

<!-- signature:riwo.websocket.close-payload-view.code -->

关闭负载中的状态码。关闭帧没有负载时为空。

#### `riwo::websocket::close_payload_view::reason` <a name="close-payload-view-reason"></a>

<!-- signature:riwo.websocket.close-payload-view.reason -->

借用解码输入缓冲区中的 UTF-8 关闭原因视图。

### `masking_key` <a name="members-protocol-masking-key"></a>

#### `riwo::websocket::masking_key::bytes` <a name="masking-key-bytes"></a>

<!-- signature:riwo.websocket.masking-key.bytes -->

四字节掩码，按字节循环应用到整个负载。

#### `riwo::websocket::masking_key::operator==` <a name="masking-key-operator-assign"></a>

<!-- signature:riwo.websocket.masking-key.operator-assign -->

逐一比较四个掩码字节，全部相同才判为相等。

### `frame_header` <a name="members-protocol-frame-header"></a>

#### `riwo::websocket::frame_header::fin` <a name="frame-header-fin"></a>

<!-- signature:riwo.websocket.frame-header.fin -->

指示这是消息的最后一帧，或这是一个未分片的控制帧。

#### `riwo::websocket::frame_header::rsv` <a name="frame-header-rsv"></a>

<!-- signature:riwo.websocket.frame-header.rsv -->

线路帧头中的保留位标志。

#### `riwo::websocket::frame_header::op` <a name="frame-header-op"></a>

<!-- signature:riwo.websocket.frame-header.op -->

帧携带的操作码。

#### `riwo::websocket::frame_header::payload_size` <a name="frame-header-payload-size"></a>

<!-- signature:riwo.websocket.frame-header.payload-size -->

声明的负载大小，单位为字节，不计入已编码的帧头。

#### `riwo::websocket::frame_header::mask` <a name="frame-header-mask"></a>

<!-- signature:riwo.websocket.frame-header.mask -->

可选的四字节掩码。是否携带掩码必须符合客户端或服务端的分帧规则。

### `protocol_errc` <a name="members-protocol-protocol-errc"></a>

#### `riwo::websocket::protocol_errc::reserved_opcode` <a name="protocol-errc-reserved-opcode"></a>

<!-- signature:riwo.websocket.protocol-errc.reserved-opcode -->

接收或发送的操作码不属于受支持的帧操作码。

#### `riwo::websocket::protocol_errc::unexpected_rsv` <a name="protocol-errc-unexpected-rsv"></a>

<!-- signature:riwo.websocket.protocol-errc.unexpected-rsv -->

帧在当前上下文不允许使用的位置设置了保留位。

#### `riwo::websocket::protocol_errc::unexpected_mask` <a name="protocol-errc-unexpected-mask"></a>

<!-- signature:riwo.websocket.protocol-errc.unexpected-mask -->

帧携带了当前端点角色规则禁止的掩码。

#### `riwo::websocket::protocol_errc::missing_mask` <a name="protocol-errc-missing-mask"></a>

<!-- signature:riwo.websocket.protocol-errc.missing-mask -->

当前端点角色的规则要求使用掩码，但帧未携带掩码。

#### `riwo::websocket::protocol_errc::noncanonical_length` <a name="protocol-errc-noncanonical-length"></a>

<!-- signature:riwo.websocket.protocol-errc.noncanonical-length -->

帧使用了长于必要形式的长度编码。

#### `riwo::websocket::protocol_errc::invalid_64bit_length` <a name="protocol-errc-invalid-64bit-length"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-64bit-length -->

64 位负载长度字段的最高位被置位。

#### `riwo::websocket::protocol_errc::fragmented_control_frame` <a name="protocol-errc-fragmented-control-frame"></a>

<!-- signature:riwo.websocket.protocol-errc.fragmented-control-frame -->

控制帧被标记为非最后一个分片。

#### `riwo::websocket::protocol_errc::ctrl_payload_too_large` <a name="protocol-errc-ctrl-payload-too-large"></a>

<!-- signature:riwo.websocket.protocol-errc.ctrl-payload-too-large -->

控制帧携带的负载超过 125 字节。

#### `riwo::websocket::protocol_errc::frame_too_large` <a name="protocol-errc-frame-too-large"></a>

<!-- signature:riwo.websocket.protocol-errc.frame-too-large -->

负载超过已配置的帧大小上限。

#### `riwo::websocket::protocol_errc::invalid_close_payload` <a name="protocol-errc-invalid-close-payload"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-close-payload -->

关闭负载的长度或关闭状态码无效。

#### `riwo::websocket::protocol_errc::invalid_utf8` <a name="protocol-errc-invalid-utf8"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-utf8 -->

文本消息数据或关闭原因不是有效的 UTF-8。

#### `riwo::websocket::protocol_errc::unexpected_continuation` <a name="protocol-errc-unexpected-continuation"></a>

<!-- signature:riwo.websocket.protocol-errc.unexpected-continuation -->

没有正在接收的分片消息，却收到了延续帧。

#### `riwo::websocket::protocol_errc::data_during_fragmentation` <a name="protocol-errc-data-during-fragmentation"></a>

<!-- signature:riwo.websocket.protocol-errc.data-during-fragmentation -->

当前分片消息尚未结束，就收到了开始新消息的数据帧。

#### `riwo::websocket::protocol_errc::invalid_compressed_payload` <a name="protocol-errc-invalid-compressed-payload"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-compressed-payload -->

无法用已协商的压缩方式解码该负载。

### 自由函数与常量 <a name="members-protocol-websocket"></a>

#### `riwo::websocket::permessage_deflate_available_v` <a name="permessage-deflate-available"></a>

<!-- signature:riwo.websocket.permessage-deflate.available -->

在编译期检查已安装的 SDK 是否支持基于 zlib 的压缩。连接仍需先协商 `permessage-deflate` 才能使用。

## 相关页面 <a name="related"></a>

- [WebSocket 客户端握手与消息](client-api.md)
- [WebSocket 服务端路由与握手](server-api.md)
- [WebSocket stream 消息、帧与关闭](stream-api.md)
