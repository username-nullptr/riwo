## Overview <a name="overview"></a>

The WebSocket protocol API parses and writes handshake headers and individual frames. Use it when integrating a WebSocket implementation with an existing HTTP stack or processing frames from a custom transport. Use [WebSocket stream messages, frames and close](stream-api.md) for complete messages over a connected stream.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/websocket/protocol/handshake.h>` for HTTP handshake helpers, `<riwo/websocket/protocol/parser.h>` for incoming frames and `<riwo/websocket/protocol/generator.h>` for outgoing frames. Link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Behavior <a name="behavior"></a>

## Declarations <a name="declarations"></a>

The following entries document handshake, extension, frame, close payload, parser, generator, and error declarations.

## Opening handshake <a name="opening-handshake"></a>

### `opening_request` and `opening_response` <a name="opening-request"></a>

<!-- signature:riwo.websocket.opening-request -->

Owns the client key and the subprotocol and extension offers used when checking the opening handshake.

### `opening_response` <a name="opening-response"></a>

<!-- signature:riwo.websocket.opening-response -->

The request owns the client key, offered subprotocols, and offered extensions. The response owns the selected subprotocol, when present, and negotiated extensions.

### `make_client_key()` <a name="make-client-key"></a>

<!-- signature:riwo.websocket.make-client-key -->

Encodes the caller's 16-byte nonce into an owned Base64 string. For each client opening handshake, supply a fresh random nonce.

### `make_accept_key()` <a name="make-accept-key"></a>

<!-- signature:riwo.websocket.make-accept-key -->

Computes the server acceptance key from a client's encoded key. Leading and trailing HTTP whitespace are trimmed. An invalid client key returns `errc::invalid_upgrade`.

### `make_opening_request_headers()` <a name="make-opening-request-headers"></a>

<!-- signature:riwo.websocket.make-opening-request-headers -->

Builds the WebSocket fields for an opening request. For HTTP/1.1 the result also includes `Connection` and `Upgrade`. The caller supplies the HTTP method and other request fields. Invalid key, subprotocol, or extension syntax returns `errc::invalid_upgrade`.

### `parse_opening_request()` <a name="parse-opening-request"></a>

<!-- signature:riwo.websocket.parse-opening-request -->

For HTTP/1.1, pass a GET request and its headers. For HTTP/2, pass a CONNECT request and indicate whether the transport received extended CONNECT. The parser checks the WebSocket version, the client key, and the syntax of any offered subprotocols or extensions. It returns `errc::unsupported_version` for an absent or unsupported WebSocket version and `errc::invalid_upgrade` for other malformed input.

### `make_opening_response_headers()` <a name="make-opening-response-headers"></a>

<!-- signature:riwo.websocket.make-opening-response-headers -->

Supply the validated request and the server's selected options. The helper generates `Sec-WebSocket-Accept` and adds any selected subprotocol and extension values. An unoffered subprotocol returns `errc::unsupported_subprotocol`. Apply your extension negotiation policy before calling this function.

### `parse_opening_response()` <a name="parse-opening-response"></a>

<!-- signature:riwo.websocket.parse-opening-response -->

Pass the request originally sent to the server. For HTTP/1.1, the server must return status 101 with upgrade headers. For HTTP/2, the response must have a 2xx status. The helper checks the acceptance key and selected subprotocol. It parses extension values for the caller to validate against the offer and supported options.

## Extensions <a name="extensions"></a>

### `extension_parameter` <a name="extension-parameter"></a>

<!-- signature:riwo.websocket.extension-parameter -->

The name and optional value own their text. An empty optional represents a parameter without an equals-value.

### `extension` <a name="extension"></a>

<!-- signature:riwo.websocket.extension -->

Owns an extension name and its ordered list of parameters.

### `permessage_deflate_options` <a name="permessage-deflate-options"></a>

<!-- signature:riwo.websocket.permessage-deflate-options -->

Each side's no-context-takeover flag requests a reset of its compression state between messages. Max-window-bits values range from 8 through 15. Set `offer_client_max_window_bits` to advertise this parameter with no value when making an offer.

### `permessage_deflate_extension()` <a name="permessage-deflate-extension"></a>

<!-- signature:riwo.websocket.permessage-deflate-extension.default -->

Builds an extension offer that requests no context takeover for either endpoint.

#### `permessage_deflate_extension(options)` <a name="permessage-deflate-with-options"></a>

<!-- signature:riwo.websocket.permessage-deflate-extension.options -->

Serializes the supplied takeover flags and window parameters into an extension value. A client window parameter can be offered without a value.

### `is_permessage_deflate_extension()` <a name="is-permessage-deflate-extension"></a>

<!-- signature:riwo.websocket.is-permessage-deflate-extension -->

Checks the case-sensitive extension name and parameter syntax. Unsupported parameters, duplicates and out-of-range window bits return `false`.

## Frame representation <a name="frame-representation"></a>

### `role` <a name="role"></a>

<!-- signature:riwo.websocket.role -->

Set the local endpoint role in `frame_codec_config`. A server parser expects masked incoming frames and a client parser expects unmasked incoming frames.

### `reserved_bit` and `reserved_bits` <a name="reserved-bit"></a>

<!-- signature:riwo.websocket.reserved-bit -->

Identifies one of the three RSV bits. Use `reserved_bits` for a combination required by negotiated extensions.

### `reserved_bits` <a name="reserved-bits"></a>

The `reserved_bits` alias is generated from `reserved_bit` by the project flag declaration macro.

The flags represent RSV1, RSV2 and RSV3 from the frame header. Set only bits allowed by negotiated extensions.

### `opcode` <a name="opcode"></a>

<!-- signature:riwo.websocket.opcode -->

`text` and `binary` start data messages. `continuation` carries later fragments. `close`, `ping`, and `pong` are control opcodes.

### `frame_codec_config` <a name="frame-codec-config"></a>

<!-- signature:riwo.websocket.frame-codec-config -->

Defaults to a client role and a 16 MiB frame payload limit. Set `max_frame_size` to zero to disable this limit. `allowed_rsv` defaults to an empty flag set.

### `masking_key` <a name="masking-key"></a>

<!-- signature:riwo.websocket.masking-key -->

Owns four key bytes. Supply a fresh unpredictable key for each client frame you encode.

### `frame_header` <a name="frame-header"></a>

<!-- signature:riwo.websocket.frame-header -->

Holds the final-fragment flag, RSV flags, opcode, payload length in bytes, and optional mask key. Populate `mask` for outbound client frames.

## Parsing frames <a name="parsing-frames"></a>

### `frame_parser` <a name="frame-parser"></a>

<!-- signature:riwo.websocket.frame-parser -->

A move-only parser that retains framing state across input buffers. Serialize calls to a single instance.

#### `~frame_parser()` <a name="frame-parser-destructor"></a>

<!-- signature:riwo.websocket.frame-parser.destructor -->

Releases the stored state, including any incomplete header or frame.

#### `frame_parser(frame_parser&&)` <a name="frame-parser-move-constructor"></a>

<!-- signature:riwo.websocket.frame-parser.move-constructor -->

Transfers the source parser's current state, including a partial frame if present.

#### `frame_parser::operator=(frame_parser&&)` <a name="frame-parser-move-assignment"></a>

<!-- signature:riwo.websocket.frame-parser.move-assignment -->

Replaces the current parser state with the moved state of the supplied parser.

### `frame_parser(config)` <a name="frame-parser-constructor"></a>

<!-- signature:riwo.websocket.frame-parser.constructor -->

Construct one parser per incoming byte stream, passing the local role and negotiated frame options. The parser is movable and tracks partial headers, frame payload length, and fragmented message state. Serialize calls to a parser instance.

### `frame_parser::parse()` <a name="frame-parser-parse"></a>

<!-- signature:riwo.websocket.frame-parser.parse -->

Pass available bytes from the transport. Advance the input by `consumed` and pass the remaining bytes again if they include the next frame. The parser returns one payload slice at a time and can consume a partial header without returning payload. The application applies the mask, if present, before interpreting payload bytes.

### `frame_parse_result` <a name="frame-parse-result"></a>

<!-- signature:riwo.websocket.frame-parse-result -->

`header_ready` marks the call that completed the header. Read `header()` then and keep its mask key for all slices of that frame. `payload` borrows the supplied input, and `payload_offset` is the slice's byte offset from the start of the frame payload. `frame_finished` identifies the final slice or a complete empty frame.

### Parser observations <a name="parser-observations"></a>

#### `frame_parser::header()` <a name="frame-parser-header"></a>

<!-- signature:riwo.websocket.frame-parser.header -->

Borrows the current parsed header. Read it after `header_ready` is set and copy it if you need it after parsing another header.

#### `frame_parser::payload_remaining()` <a name="frame-parser-payload-remaining"></a>

<!-- signature:riwo.websocket.frame-parser.payload-remaining -->

Returns the number of payload bytes still expected for the current frame.

#### `frame_parser::config()` <a name="frame-parser-config"></a>

<!-- signature:riwo.websocket.frame-parser.config -->

Copies the codec settings in effect for the parser, including its role and framing options.

#### `frame_parser::failed()` <a name="frame-parser-failed"></a>

<!-- signature:riwo.websocket.frame-parser.failed -->

Returns true once the parser has recorded an error. Reset it before supplying a new frame sequence.

#### `frame_parser::last_error()` <a name="frame-parser-last-error"></a>

<!-- signature:riwo.websocket.frame-parser.last-error -->

Returns the recorded error code. Subsequent parse calls keep reporting the same error until reset.

### `frame_parser::reset()` <a name="frame-parser-reset"></a>

<!-- signature:riwo.websocket.frame-parser.reset -->

Clears the partial header, payload and fragmented-message state, and stored error. The configuration stays the same. Start supplying bytes at the beginning of a frame.

## Generating frames <a name="generating-frames"></a>

### `encoded_frame_header` <a name="encoded-frame-header"></a>

<!-- signature:riwo.websocket.encoded-frame-header -->

Owns up to 14 bytes and records the number of bytes in use.

### `encoded_frame_header::buffer()` <a name="encoded-frame-header-buffer"></a>

<!-- signature:riwo.websocket.encoded-frame-header.buffer -->

Returns a view into the used bytes. Keep the encoded object alive and unchanged until the transport finishes writing them.

### `encode_frame_header()` <a name="encode-frame-header"></a>

<!-- signature:riwo.websocket.encode-frame-header -->

Validates the header and writes it in network order. Errors include invalid opcodes, unexpected RSV bits, invalid lengths, oversized or fragmented control frames and incorrect mask presence for the role. Only the header bytes are produced. Send the payload separately.

### Masking slices <a name="apply-mask"></a>

<!-- signature:riwo.websocket.apply-mask -->

`apply_mask()` XORs the mutable buffer in place. Use each slice's frame-relative offset so masking continues at the correct position in the key. Applying the same key and offset a second time restores the original bytes.

### `mask_copy()` <a name="mask-copy"></a>

<!-- signature:riwo.websocket.mask-copy -->

Copies and masks the source bytes into the destination, returning the byte count. Overlapping buffers are supported. A short destination returns `std::errc::no_buffer_space`.

## Close payloads <a name="close-payloads"></a>

### `close_code` <a name="close-code"></a>

<!-- signature:riwo.websocket.close-code -->

Lists the standard close status codes supported by Riwo.

### `close_frame` <a name="close-frame"></a>

<!-- signature:riwo.websocket.close-frame -->

Owns a status code and reason. The default code is `normal_closure` and the default reason is empty.

#### `close_frame(close_code, text)` <a name="close-frame-constructor-code"></a>

<!-- signature:riwo.websocket.close-frame.constructor-code -->

Converts the enumerator to its numeric value and stores the optional reason text.

#### `close_frame(uint16_t, text)` <a name="close-frame-constructor-number"></a>

<!-- signature:riwo.websocket.close-frame.constructor-number -->

Stores a numeric status code and the optional reason. Close-payload encoding validates both values.

### `close_payload_view` <a name="close-payload-view"></a>

<!-- signature:riwo.websocket.close-payload-view -->

An absent code represents an empty close payload and requires an empty reason. The reason borrows the backing bytes.

### `encoded_close_payload` <a name="encoded-close-payload"></a>

<!-- signature:riwo.websocket.encoded-close-payload -->

Owns up to 125 bytes of encoded payload.

### `encoded_close_payload::buffer()` <a name="encoded-close-payload-buffer"></a>

<!-- signature:riwo.websocket.encoded-close-payload.buffer -->

Returns a view of the used bytes. Keep the object alive and unchanged until the transport finishes writing them.

### `encode_close_payload(frame)` <a name="encode-close-payload"></a>

<!-- signature:riwo.websocket.encode-close-payload.frame -->

Encodes the status and reason owned by the frame into an owned payload. It applies the same validation as the view overload.

#### `encode_close_payload(payload)` <a name="encode-close-payload-view"></a>

<!-- signature:riwo.websocket.encode-close-payload.view -->

Accepts a borrowed view. A missing status requires an empty reason and produces an empty payload. A present status is encoded into two network-order bytes followed by up to 123 UTF-8 bytes. Invalid status, oversized reason, and invalid UTF-8 return distinct protocol errors.

### `decode_close_payload()` <a name="decode-close-payload"></a>

<!-- signature:riwo.websocket.decode-close-payload -->

Pass the entire unmasked close payload. A zero-byte buffer succeeds with no status. A one-byte buffer, an invalid status, or more than 125 bytes returns `protocol_errc::invalid_close_payload`. Invalid reason text returns `protocol_errc::invalid_utf8`. The returned reason references the input buffer.

### `is_valid_close_code()` <a name="is-valid-close-code"></a>

<!-- signature:riwo.websocket.is-valid-close-code -->

Accepts the named `close_code` values and the range 3000 through 4999.

## Error categories and predicates <a name="errors"></a>

### `protocol_errc` <a name="protocol-errc"></a>

<!-- signature:riwo.websocket.protocol-errc -->

Frame parsing and encoding use this category for invalid frame structure, fragmentation or payloads.

### `protocol_error_category()` <a name="protocol-error-category"></a>

<!-- signature:riwo.websocket.protocol-error-category -->

Returns the shared error category for framing, fragmentation and payload failures.

#### `make_error_code(protocol_errc)` <a name="make-error-code-protocol"></a>

<!-- signature:riwo.websocket.make-error-code.protocol -->

Converts a protocol error enumerator to an error code in the protocol category. Compare it against parser or encoder failures.

### `close_code_for()` <a name="close-code-for"></a>

<!-- signature:riwo.websocket.close-code-for -->

Maps invalid UTF-8 to `invalid_payload`, oversized frames to `message_too_big`, and other protocol errors to `protocol_error`.

### `errc` <a name="errc"></a>

<!-- signature:riwo.websocket.errc -->

Represents opening handshake, redirect policy, stream state and queued write failures. A stream can also return an error from the underlying connection.

| Value | Code | When it occurs |
| --- | ---: | --- |
| `handshake_rejected` | 1 | The HTTP response or a server validator rejected the opening handshake. |
| `invalid_upgrade` | 2 | Request or response fields did not form a valid WebSocket upgrade. |
| `invalid_accept_key` | 3 | The server's HTTP/1 accept key did not match the handshake request. |
| `unsupported_version` | 4 | The request did not offer a supported WebSocket version. |
| `unsupported_subprotocol` | 5 | The selected subprotocol was invalid or no required subprotocol could be selected. |
| `unsupported_extension` | 6 | The extension offer, response or required stream extension was unsupported. |
| `redirect_limit_exceeded` | 7 | Following the redirect would exceed the request's redirect budget. |
| `insecure_redirect` | 8 | A wss-to-ws redirect was rejected by the request policy. |
| `message_too_big` | 9 | The message exceeded the configured message size limit. |
| `write_queue_full` | 10 | The application write queue could not admit the operation. |
| `already_open` | 11 | Adoption was requested on a stream that was no longer idle. |
| `not_open` | 12 | The operation required an open stream. |
| `closing` | 13 | A close handshake was already in progress. |
| `closed` | 14 | The stream's transport had already closed. |

### `error_category()` <a name="error-category"></a>

<!-- signature:riwo.websocket.error-category -->

Returns the shared error category for WebSocket operation errors such as opening handshakes and stream-state failures.

#### `make_error_code(errc)` <a name="make-error-code-operation"></a>

<!-- signature:riwo.websocket.make-error-code.operation -->

Converts an operation error enumerator to a comparable error code in the WebSocket operation category.

### Opcode predicates <a name="opcode-predicates"></a>

#### `is_known_opcode()` <a name="is-known-opcode"></a>

<!-- signature:riwo.websocket.is-known-opcode -->

Returns true for the six defined opcodes, including continuation, text, binary, close, ping and pong.

#### `is_control_opcode()` <a name="is-control-opcode"></a>

<!-- signature:riwo.websocket.is-control-opcode -->

Identifies the close, ping and pong control opcodes.

#### `is_data_opcode()` <a name="is-data-opcode"></a>

<!-- signature:riwo.websocket.is-data-opcode -->

Identifies text and binary, the opcodes that begin a data message. Continuation is tested separately.

## Members, overloads, and values <a name="member-reference"></a>

Include `<riwo/websocket/cxx/configs.h>` to query the installed build's compression support. The generated `RIWO_WEBSOCKET_ZLIB_SUPPORT` macro also reflects the CMake option of the same name. The `reserved_bits` flags combine `reserved_bit` values using the bitwise operators, for example `reserved_bit::rsv1 | reserved_bit::rsv2`. Both WebSocket error enums support conversion through the error-code backend selected by the build.

### `encoded_frame_header` <a name="members-protocol-encoded-frame-header"></a>

#### `riwo::websocket::encoded_frame_header::storage` <a name="encoded-frame-header-storage"></a>

<!-- signature:riwo.websocket.encoded-frame-header.storage -->

Stores up to 14 encoded header bytes. Use buffer() for the active prefix.

#### `riwo::websocket::encoded_frame_header::size` <a name="encoded-frame-header-size"></a>

<!-- signature:riwo.websocket.encoded-frame-header.size -->

Number of active bytes in storage, or zero for the default value.

### `encoded_close_payload` <a name="members-protocol-encoded-close-payload"></a>

#### `riwo::websocket::encoded_close_payload::storage` <a name="encoded-close-payload-storage"></a>

<!-- signature:riwo.websocket.encoded-close-payload.storage -->

Stores the encoded close status and reason, up to 125 bytes. Use buffer() for its active prefix.

#### `riwo::websocket::encoded_close_payload::size` <a name="encoded-close-payload-size"></a>

<!-- signature:riwo.websocket.encoded-close-payload.size -->

Number of encoded close payload bytes in storage.

### `opening_request` <a name="members-protocol-opening-request"></a>

#### `riwo::websocket::opening_request::key` <a name="opening-request-key"></a>

<!-- signature:riwo.websocket.opening-request.key -->

Owns the HTTP/1 WebSocket handshake key. Extended CONNECT does not require this key.

#### `riwo::websocket::opening_request::subprotocols` <a name="opening-request-subprotocols"></a>

<!-- signature:riwo.websocket.opening-request.subprotocols -->

Owns the requested subprotocol tokens in offer order.

#### `riwo::websocket::opening_request::extensions` <a name="opening-request-extensions"></a>

<!-- signature:riwo.websocket.opening-request.extensions -->

Owns the requested extension offers and their parameters.

### `opening_response` <a name="members-protocol-opening-response"></a>

#### `riwo::websocket::opening_response::subprotocol` <a name="opening-response-subprotocol"></a>

<!-- signature:riwo.websocket.opening-response.subprotocol -->

Optional subprotocol selected in the server's handshake response.

#### `riwo::websocket::opening_response::extensions` <a name="opening-response-extensions"></a>

<!-- signature:riwo.websocket.opening-response.extensions -->

Owns the negotiated extensions parsed from or written to the response.

### `frame_parse_result` <a name="members-protocol-frame-parse-result"></a>

#### `riwo::websocket::frame_parse_result::consumed` <a name="frame-parse-result-consumed"></a>

<!-- signature:riwo.websocket.frame-parse-result.consumed -->

Number of bytes consumed from this call's input, including header and payload bytes.

#### `riwo::websocket::frame_parse_result::payload` <a name="frame-parse-result-payload"></a>

<!-- signature:riwo.websocket.frame-parse-result.payload -->

Borrows the current payload slice from the caller's input buffer. Keep that buffer valid or copy the data.

#### `riwo::websocket::frame_parse_result::payload_offset` <a name="frame-parse-result-payload-offset"></a>

<!-- signature:riwo.websocket.frame-parse-result.payload-offset -->

Byte offset within the current frame for the returned payload slice. Use it when applying a mask incrementally.

#### `riwo::websocket::frame_parse_result::header_ready` <a name="frame-parse-result-header-ready"></a>

<!-- signature:riwo.websocket.frame-parse-result.header-ready -->

True when this call reads a complete header, so header() exposes its parsed fields.

#### `riwo::websocket::frame_parse_result::frame_finished` <a name="frame-parse-result-frame-finished"></a>

<!-- signature:riwo.websocket.frame-parse-result.frame-finished -->

True when this call consumes the last byte of the frame, including a header-only frame with a zero-length payload.

### `role` <a name="members-protocol-role"></a>

#### `riwo::websocket::role::client` <a name="role-client"></a>

<!-- signature:riwo.websocket.role.client -->

Applies client-side framing rules. Outgoing frames use a mask, and incoming frames must be unmasked.

#### `riwo::websocket::role::server` <a name="role-server"></a>

<!-- signature:riwo.websocket.role.server -->

Applies server-side framing rules. Incoming client frames must be masked.

### `reserved_bit` <a name="members-protocol-reserved-bit"></a>

#### `riwo::websocket::reserved_bit::rsv1` <a name="reserved-bit-rsv1"></a>

<!-- signature:riwo.websocket.reserved-bit.rsv1 -->

First reserved bit. Negotiated permessage-deflate uses this bit for compressed messages.

#### `riwo::websocket::reserved_bit::rsv2` <a name="reserved-bit-rsv2"></a>

<!-- signature:riwo.websocket.reserved-bit.rsv2 -->

Second reserved bit, available only when the frame codec permits it.

#### `riwo::websocket::reserved_bit::rsv3` <a name="reserved-bit-rsv3"></a>

<!-- signature:riwo.websocket.reserved-bit.rsv3 -->

Third reserved bit, available only when the frame codec permits it.

### `extension_parameter` <a name="members-protocol-extension-parameter"></a>

#### `riwo::websocket::extension_parameter::name` <a name="extension-parameter-name"></a>

<!-- signature:riwo.websocket.extension-parameter.name -->

Owns the parameter token in the extension offer or response.

#### `riwo::websocket::extension_parameter::value` <a name="extension-parameter-value"></a>

<!-- signature:riwo.websocket.extension-parameter.value -->

Owns the optional parameter value. An empty optional represents a parameter with no assigned value.

### `extension` <a name="members-protocol-extension"></a>

#### `riwo::websocket::extension::name` <a name="extension-name"></a>

<!-- signature:riwo.websocket.extension.name -->

Owns the extension token, such as permessage-deflate.

#### `riwo::websocket::extension::parameters` <a name="extension-parameters"></a>

<!-- signature:riwo.websocket.extension.parameters -->

Owns the extension's parameter list.

### `permessage_deflate_options` <a name="members-protocol-permessage-deflate-options"></a>

#### `riwo::websocket::permessage_deflate_options::server_no_context_takeover` <a name="permessage-deflate-options-server-no-context-takeover"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.server-no-context-takeover -->

Requests that the server reset its compression context between messages.

#### `riwo::websocket::permessage_deflate_options::client_no_context_takeover` <a name="permessage-deflate-options-client-no-context-takeover"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.client-no-context-takeover -->

Requests that the client reset its compression context between messages.

#### `riwo::websocket::permessage_deflate_options::server_max_window_bits` <a name="permessage-deflate-options-server-max-window-bits"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.server-max-window-bits -->

Optional limit on the server's deflate window, expressed as its base-two exponent.

#### `riwo::websocket::permessage_deflate_options::client_max_window_bits` <a name="permessage-deflate-options-client-max-window-bits"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.client-max-window-bits -->

Optional limit on the client's deflate window, expressed as its base-two exponent.

#### `riwo::websocket::permessage_deflate_options::offer_client_max_window_bits` <a name="permessage-deflate-options-offer-client-max-window-bits"></a>

<!-- signature:riwo.websocket.permessage-deflate-options.offer-client-max-window-bits -->

Includes a client_max_window_bits offer without a value when no explicit value is supplied.

### `frame_codec_config` <a name="members-protocol-frame-codec-config"></a>

#### `riwo::websocket::frame_codec_config::local_role` <a name="frame-codec-config-local-role"></a>

<!-- signature:riwo.websocket.frame-codec-config.local-role -->

Selects local client or server masking rules.

#### `riwo::websocket::frame_codec_config::max_frame_size` <a name="frame-codec-config-max-frame-size"></a>

<!-- signature:riwo.websocket.frame-codec-config.max-frame-size -->

Maximum accepted frame payload in bytes. Zero disables this size check.

#### `riwo::websocket::frame_codec_config::allowed_rsv` <a name="frame-codec-config-allowed-rsv"></a>

<!-- signature:riwo.websocket.frame-codec-config.allowed-rsv -->

Reserved bits explicitly permitted by the codec configuration.

### `opcode` <a name="members-protocol-opcode"></a>

#### `riwo::websocket::opcode::continuation` <a name="opcode-continuation"></a>

<!-- signature:riwo.websocket.opcode.continuation -->

Continues the current fragmented data message.

#### `riwo::websocket::opcode::text` <a name="opcode-text"></a>

<!-- signature:riwo.websocket.opcode.text -->

Starts a text data message.

#### `riwo::websocket::opcode::binary` <a name="opcode-binary"></a>

<!-- signature:riwo.websocket.opcode.binary -->

Starts a binary data message.

#### `riwo::websocket::opcode::close` <a name="opcode-close"></a>

<!-- signature:riwo.websocket.opcode.close -->

The close control frame starts or acknowledges connection closing.

#### `riwo::websocket::opcode::ping` <a name="opcode-ping"></a>

<!-- signature:riwo.websocket.opcode.ping -->

Requests a pong with matching payload.

#### `riwo::websocket::opcode::pong` <a name="opcode-pong"></a>

<!-- signature:riwo.websocket.opcode.pong -->

Replies to a ping or carries an unsolicited pong.

### `close_code` <a name="members-protocol-close-code"></a>

#### `riwo::websocket::close_code::normal_closure` <a name="close-code-normal-closure"></a>

<!-- signature:riwo.websocket.close-code.normal-closure -->

The peer completed the purpose of the connection and is closing normally.

#### `riwo::websocket::close_code::going_away` <a name="close-code-going-away"></a>

<!-- signature:riwo.websocket.close-code.going-away -->

An endpoint is going away, such as when a service shuts down.

#### `riwo::websocket::close_code::protocol_error` <a name="close-code-protocol-error"></a>

<!-- signature:riwo.websocket.close-code.protocol-error -->

The peer detected a WebSocket protocol error.

#### `riwo::websocket::close_code::unsupported_data` <a name="close-code-unsupported-data"></a>

<!-- signature:riwo.websocket.close-code.unsupported-data -->

The peer cannot accept the supplied type of data.

#### `riwo::websocket::close_code::invalid_payload` <a name="close-code-invalid-payload"></a>

<!-- signature:riwo.websocket.close-code.invalid-payload -->

The message contains invalid payload data, such as malformed UTF-8 text.

#### `riwo::websocket::close_code::policy_violation` <a name="close-code-policy-violation"></a>

<!-- signature:riwo.websocket.close-code.policy-violation -->

The message violates a policy applied by the peer.

#### `riwo::websocket::close_code::message_too_big` <a name="close-code-message-too-big"></a>

<!-- signature:riwo.websocket.close-code.message-too-big -->

The message exceeds the peer's supported limits.

#### `riwo::websocket::close_code::mandatory_extension` <a name="close-code-mandatory-extension"></a>

<!-- signature:riwo.websocket.close-code.mandatory-extension -->

The client expected an extension that the server did not negotiate.

#### `riwo::websocket::close_code::internal_error` <a name="close-code-internal-error"></a>

<!-- signature:riwo.websocket.close-code.internal-error -->

A server condition prevented it from fulfilling the request.

#### `riwo::websocket::close_code::service_restart` <a name="close-code-service-restart"></a>

<!-- signature:riwo.websocket.close-code.service-restart -->

The service is restarting.

#### `riwo::websocket::close_code::try_again_later` <a name="close-code-try-again-later"></a>

<!-- signature:riwo.websocket.close-code.try-again-later -->

The peer indicates that the operation can be retried later.

#### `riwo::websocket::close_code::bad_gateway` <a name="close-code-bad-gateway"></a>

<!-- signature:riwo.websocket.close-code.bad-gateway -->

A gateway or proxy received an invalid upstream response.

### `close_frame` <a name="members-protocol-close-frame"></a>

#### `riwo::websocket::close_frame::code` <a name="close-frame-code"></a>

<!-- signature:riwo.websocket.close-frame.code -->

Status encoded into the close payload. Defaults to normal_closure.

#### `riwo::websocket::close_frame::reason` <a name="close-frame-reason"></a>

<!-- signature:riwo.websocket.close-frame.reason -->

Owns the UTF-8 reason text. Encoding validates UTF-8 and the overall control-frame size limit.

#### `riwo::websocket::close_frame::close_frame` <a name="close-frame-construct-default"></a>

<!-- signature:riwo.websocket.close-frame.construct-default -->

Creates a normal-closure frame with an empty reason.

### `close_payload_view` <a name="members-protocol-close-payload-view"></a>

#### `riwo::websocket::close_payload_view::code` <a name="close-payload-view-code"></a>

<!-- signature:riwo.websocket.close-payload-view.code -->

Status from the payload, or empty for a close frame with no payload.

#### `riwo::websocket::close_payload_view::reason` <a name="close-payload-view-reason"></a>

<!-- signature:riwo.websocket.close-payload-view.reason -->

UTF-8 reason view that borrows the decoded input buffer.

### `masking_key` <a name="members-protocol-masking-key"></a>

#### `riwo::websocket::masking_key::bytes` <a name="masking-key-bytes"></a>

<!-- signature:riwo.websocket.masking-key.bytes -->

Four mask bytes applied cyclically across the payload.

#### `riwo::websocket::masking_key::operator==` <a name="masking-key-operator-assign"></a>

<!-- signature:riwo.websocket.masking-key.operator-assign -->

Compares all four mask bytes for equality.

### `frame_header` <a name="members-protocol-frame-header"></a>

#### `riwo::websocket::frame_header::fin` <a name="frame-header-fin"></a>

<!-- signature:riwo.websocket.frame-header.fin -->

Indicates that the frame finishes the message or is an unfragmented control frame.

#### `riwo::websocket::frame_header::rsv` <a name="frame-header-rsv"></a>

<!-- signature:riwo.websocket.frame-header.rsv -->

Reserved-bit flags from the wire header.

#### `riwo::websocket::frame_header::op` <a name="frame-header-op"></a>

<!-- signature:riwo.websocket.frame-header.op -->

Operation code carried by the frame.

#### `riwo::websocket::frame_header::payload_size` <a name="frame-header-payload-size"></a>

<!-- signature:riwo.websocket.frame-header.payload-size -->

Declared payload size in bytes, excluding the encoded header.

#### `riwo::websocket::frame_header::mask` <a name="frame-header-mask"></a>

<!-- signature:riwo.websocket.frame-header.mask -->

Optional four-byte key. Presence must follow the client/server framing rules.

### `protocol_errc` <a name="members-protocol-protocol-errc"></a>

#### `riwo::websocket::protocol_errc::reserved_opcode` <a name="protocol-errc-reserved-opcode"></a>

<!-- signature:riwo.websocket.protocol-errc.reserved-opcode -->

The received or outgoing opcode is not one of the supported frame opcodes.

#### `riwo::websocket::protocol_errc::unexpected_rsv` <a name="protocol-errc-unexpected-rsv"></a>

<!-- signature:riwo.websocket.protocol-errc.unexpected-rsv -->

The frame sets a reserved bit that was not allowed in its context.

#### `riwo::websocket::protocol_errc::unexpected_mask` <a name="protocol-errc-unexpected-mask"></a>

<!-- signature:riwo.websocket.protocol-errc.unexpected-mask -->

The frame has a mask where the role rules prohibit it.

#### `riwo::websocket::protocol_errc::missing_mask` <a name="protocol-errc-missing-mask"></a>

<!-- signature:riwo.websocket.protocol-errc.missing-mask -->

The role rules require a mask, but the frame omitted it.

#### `riwo::websocket::protocol_errc::noncanonical_length` <a name="protocol-errc-noncanonical-length"></a>

<!-- signature:riwo.websocket.protocol-errc.noncanonical-length -->

The frame encoded the length in a larger form than needed.

#### `riwo::websocket::protocol_errc::invalid_64bit_length` <a name="protocol-errc-invalid-64bit-length"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-64bit-length -->

The high bit of a 64-bit payload length is set.

#### `riwo::websocket::protocol_errc::fragmented_control_frame` <a name="protocol-errc-fragmented-control-frame"></a>

<!-- signature:riwo.websocket.protocol-errc.fragmented-control-frame -->

A control frame was marked as a non-final fragment.

#### `riwo::websocket::protocol_errc::ctrl_payload_too_large` <a name="protocol-errc-ctrl-payload-too-large"></a>

<!-- signature:riwo.websocket.protocol-errc.ctrl-payload-too-large -->

A control frame carries more than 125 payload bytes.

#### `riwo::websocket::protocol_errc::frame_too_large` <a name="protocol-errc-frame-too-large"></a>

<!-- signature:riwo.websocket.protocol-errc.frame-too-large -->

The payload exceeds the configured frame limit.

#### `riwo::websocket::protocol_errc::invalid_close_payload` <a name="protocol-errc-invalid-close-payload"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-close-payload -->

A close payload contains an invalid length or invalid status code.

#### `riwo::websocket::protocol_errc::invalid_utf8` <a name="protocol-errc-invalid-utf8"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-utf8 -->

Text message data or a close reason is not valid UTF-8.

#### `riwo::websocket::protocol_errc::unexpected_continuation` <a name="protocol-errc-unexpected-continuation"></a>

<!-- signature:riwo.websocket.protocol-errc.unexpected-continuation -->

A continuation frame arrived without an active fragmented message.

#### `riwo::websocket::protocol_errc::data_during_fragmentation` <a name="protocol-errc-data-during-fragmentation"></a>

<!-- signature:riwo.websocket.protocol-errc.data-during-fragmentation -->

A new data frame started before the active fragmented message ended.

#### `riwo::websocket::protocol_errc::invalid_compressed_payload` <a name="protocol-errc-invalid-compressed-payload"></a>

<!-- signature:riwo.websocket.protocol-errc.invalid-compressed-payload -->

The compressed payload could not be decoded using the negotiated compression.

### Free functions and constants <a name="members-protocol-websocket"></a>

#### `riwo::websocket::permessage_deflate_available_v` <a name="permessage-deflate-available"></a>

<!-- signature:riwo.websocket.permessage-deflate.available -->

Compile-time check for the installed SDK's Zlib-backed compression support. A connection still has to negotiate permessage-deflate before using it.

## Related pages <a name="related"></a>

- [WebSocket client handshakes and messages](client-api.md)
- [WebSocket server routes and handshakes](server-api.md)
- [WebSocket stream messages, frames and close](stream-api.md)
