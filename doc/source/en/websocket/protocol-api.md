## Overview {#overview}

The WebSocket protocol API parses and writes handshake headers and individual frames. Use it when integrating a WebSocket implementation with an existing HTTP stack or processing frames from a custom transport. Use {{page:api.websocket.stream}} for complete messages over a connected stream.

## Header and CMake {#header-and-cmake}

Include `<riwo/websocket/protocol/handshake.h>` for HTTP handshake helpers, `<riwo/websocket/protocol/parser.h>` for incoming frames and `<riwo/websocket/protocol/generator.h>` for outgoing frames. Link the WebSocket component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Behavior {#behavior}

## Declarations {#declarations}

The following entries document handshake, extension, frame, close payload, parser, generator, and error declarations.

## Opening handshake {#opening-handshake}

### `opening_request` and `opening_response` {#opening-request}

{{signature:riwo.websocket.opening-request}}

Owns the client key and the subprotocol and extension offers used when checking the opening handshake.

### `opening_response` {#opening-response}

{{signature:riwo.websocket.opening-response}}

The request owns the client key, offered subprotocols, and offered extensions. The response owns the selected subprotocol, when present, and negotiated extensions.

### `make_client_key()` {#make-client-key}

{{signature:riwo.websocket.make-client-key}}

Encodes the caller's 16-byte nonce into an owned Base64 string. For each client opening handshake, supply a fresh random nonce.

### `make_accept_key()` {#make-accept-key}

{{signature:riwo.websocket.make-accept-key}}

Computes the server acceptance key from a client's encoded key. Leading and trailing HTTP whitespace are trimmed. An invalid client key returns `errc::invalid_upgrade`.

### `make_opening_request_headers()` {#make-opening-request-headers}

{{signature:riwo.websocket.make-opening-request-headers}}

Builds the WebSocket fields for an opening request. For HTTP/1.1 the result also includes `Connection` and `Upgrade`. The caller supplies the HTTP method and other request fields. Invalid key, subprotocol, or extension syntax returns `errc::invalid_upgrade`.

### `parse_opening_request()` {#parse-opening-request}

{{signature:riwo.websocket.parse-opening-request}}

For HTTP/1.1, pass a GET request and its headers. For HTTP/2, pass a CONNECT request and indicate whether the transport received extended CONNECT. The parser checks the WebSocket version, the client key, and the syntax of any offered subprotocols or extensions. It returns `errc::unsupported_version` for an absent or unsupported WebSocket version and `errc::invalid_upgrade` for other malformed input.

### `make_opening_response_headers()` {#make-opening-response-headers}

{{signature:riwo.websocket.make-opening-response-headers}}

Supply the validated request and the server's selected options. The helper generates `Sec-WebSocket-Accept` and adds any selected subprotocol and extension values. An unoffered subprotocol returns `errc::unsupported_subprotocol`. Apply your extension negotiation policy before calling this function.

### `parse_opening_response()` {#parse-opening-response}

{{signature:riwo.websocket.parse-opening-response}}

Pass the request originally sent to the server. For HTTP/1.1, the server must return status 101 with upgrade headers. For HTTP/2, the response must have a 2xx status. The helper checks the acceptance key and selected subprotocol. It parses extension values for the caller to validate against the offer and supported options.

## Extensions {#extensions}

### `extension_parameter` {#extension-parameter}

{{signature:riwo.websocket.extension-parameter}}

The name and optional value own their text. An empty optional represents a parameter without an equals-value.

### `extension` {#extension}

{{signature:riwo.websocket.extension}}

Owns an extension name and its ordered list of parameters.

### `permessage_deflate_options` {#permessage-deflate-options}

{{signature:riwo.websocket.permessage-deflate-options}}

Each side's no-context-takeover flag requests a reset of its compression state between messages. Max-window-bits values range from 8 through 15. Set `offer_client_max_window_bits` to advertise this parameter with no value when making an offer.

### `permessage_deflate_extension()` {#permessage-deflate-extension}

{{signature:riwo.websocket.permessage-deflate-extension.default}}

Builds an extension offer that requests no context takeover for either endpoint.

#### `permessage_deflate_extension(options)` {#permessage-deflate-with-options}

{{signature:riwo.websocket.permessage-deflate-extension.options}}

Serializes the supplied takeover flags and window parameters into an extension value. A client window parameter can be offered without a value.

### `is_permessage_deflate_extension()` {#is-permessage-deflate-extension}

{{signature:riwo.websocket.is-permessage-deflate-extension}}

Checks the case-sensitive extension name and parameter syntax. Unsupported parameters, duplicates and out-of-range window bits return `false`.

## Frame representation {#frame-representation}

### `role` {#role}

{{signature:riwo.websocket.role}}

Set the local endpoint role in `frame_codec_config`. A server parser expects masked incoming frames and a client parser expects unmasked incoming frames.

### `reserved_bit` and `reserved_bits` {#reserved-bit}

{{signature:riwo.websocket.reserved-bit}}

Identifies one of the three RSV bits. Use `reserved_bits` for a combination required by negotiated extensions.

### `reserved_bits` {#reserved-bits}

The `reserved_bits` alias is generated from `reserved_bit` by the project flag declaration macro.

The flags represent RSV1, RSV2 and RSV3 from the frame header. Set only bits allowed by negotiated extensions.

### `opcode` {#opcode}

{{signature:riwo.websocket.opcode}}

`text` and `binary` start data messages. `continuation` carries later fragments. `close`, `ping`, and `pong` are control opcodes.

### `frame_codec_config` {#frame-codec-config}

{{signature:riwo.websocket.frame-codec-config}}

Defaults to a client role and a 16 MiB frame payload limit. Set `max_frame_size` to zero to disable this limit. `allowed_rsv` defaults to an empty flag set.

### `masking_key` {#masking-key}

{{signature:riwo.websocket.masking-key}}

Owns four key bytes. Supply a fresh unpredictable key for each client frame you encode.

### `frame_header` {#frame-header}

{{signature:riwo.websocket.frame-header}}

Holds the final-fragment flag, RSV flags, opcode, payload length in bytes, and optional mask key. Populate `mask` for outbound client frames.

## Parsing frames {#parsing-frames}

### `frame_parser` {#frame-parser}

{{signature:riwo.websocket.frame-parser}}

A move-only parser that retains framing state across input buffers. Serialize calls to a single instance.

#### `~frame_parser()` {#frame-parser-destructor}

{{signature:riwo.websocket.frame-parser.destructor}}

Releases the stored state, including any incomplete header or frame.

#### `frame_parser(frame_parser&&)` {#frame-parser-move-constructor}

{{signature:riwo.websocket.frame-parser.move-constructor}}

Transfers the source parser's current state, including a partial frame if present.

#### `frame_parser::operator=(frame_parser&&)` {#frame-parser-move-assignment}

{{signature:riwo.websocket.frame-parser.move-assignment}}

Replaces the current parser state with the moved state of the supplied parser.

### `frame_parser(config)` {#frame-parser-constructor}

{{signature:riwo.websocket.frame-parser.constructor}}

Construct one parser per incoming byte stream, passing the local role and negotiated frame options. The parser is movable and tracks partial headers, frame payload length, and fragmented message state. Serialize calls to a parser instance.

### `frame_parser::parse()` {#frame-parser-parse}

{{signature:riwo.websocket.frame-parser.parse}}

Pass available bytes from the transport. Advance the input by `consumed` and pass the remaining bytes again if they include the next frame. The parser returns one payload slice at a time and can consume a partial header without returning payload. The application applies the mask, if present, before interpreting payload bytes.

### `frame_parse_result` {#frame-parse-result}

{{signature:riwo.websocket.frame-parse-result}}

`header_ready` marks the call that completed the header. Read `header()` then and keep its mask key for all slices of that frame. `payload` borrows the supplied input, and `payload_offset` is the slice's byte offset from the start of the frame payload. `frame_finished` identifies the final slice or a complete empty frame.

### Parser observations {#parser-observations}

#### `frame_parser::header()` {#frame-parser-header}

{{signature:riwo.websocket.frame-parser.header}}

Borrows the current parsed header. Read it after `header_ready` is set and copy it if you need it after parsing another header.

#### `frame_parser::payload_remaining()` {#frame-parser-payload-remaining}

{{signature:riwo.websocket.frame-parser.payload-remaining}}

Returns the number of payload bytes still expected for the current frame.

#### `frame_parser::config()` {#frame-parser-config}

{{signature:riwo.websocket.frame-parser.config}}

Copies the codec settings in effect for the parser, including its role and framing options.

#### `frame_parser::failed()` {#frame-parser-failed}

{{signature:riwo.websocket.frame-parser.failed}}

Returns true once the parser has recorded an error. Reset it before supplying a new frame sequence.

#### `frame_parser::last_error()` {#frame-parser-last-error}

{{signature:riwo.websocket.frame-parser.last-error}}

Returns the recorded error code. Subsequent parse calls keep reporting the same error until reset.

### `frame_parser::reset()` {#frame-parser-reset}

{{signature:riwo.websocket.frame-parser.reset}}

Clears the partial header, payload and fragmented-message state, and stored error. The configuration stays the same. Start supplying bytes at the beginning of a frame.

## Generating frames {#generating-frames}

### `encoded_frame_header` {#encoded-frame-header}

{{signature:riwo.websocket.encoded-frame-header}}

Owns up to 14 bytes and records the number of bytes in use.

### `encoded_frame_header::buffer()` {#encoded-frame-header-buffer}

{{signature:riwo.websocket.encoded-frame-header.buffer}}

Returns a view into the used bytes. Keep the encoded object alive and unchanged until the transport finishes writing them.

### `encode_frame_header()` {#encode-frame-header}

{{signature:riwo.websocket.encode-frame-header}}

Validates the header and writes it in network order. Errors include invalid opcodes, unexpected RSV bits, invalid lengths, oversized or fragmented control frames and incorrect mask presence for the role. Only the header bytes are produced. Send the payload separately.

### Masking slices {#apply-mask}

{{signature:riwo.websocket.apply-mask}}

`apply_mask()` XORs the mutable buffer in place. Use each slice's frame-relative offset so masking continues at the correct position in the key. Applying the same key and offset a second time restores the original bytes.

### `mask_copy()` {#mask-copy}

{{signature:riwo.websocket.mask-copy}}

Copies and masks the source bytes into the destination, returning the byte count. Overlapping buffers are supported. A short destination returns `std::errc::no_buffer_space`.

## Close payloads {#close-payloads}

### `close_code` {#close-code}

{{signature:riwo.websocket.close-code}}

Lists the standard close status codes supported by Riwo.

### `close_frame` {#close-frame}

{{signature:riwo.websocket.close-frame}}

Owns a status code and reason. The default code is `normal_closure` and the default reason is empty.

#### `close_frame(close_code, text)` {#close-frame-constructor-code}

{{signature:riwo.websocket.close-frame.constructor-code}}

Converts the enumerator to its numeric value and stores the optional reason text.

#### `close_frame(uint16_t, text)` {#close-frame-constructor-number}

{{signature:riwo.websocket.close-frame.constructor-number}}

Stores a numeric status code and the optional reason. Close-payload encoding validates both values.

### `close_payload_view` {#close-payload-view}

{{signature:riwo.websocket.close-payload-view}}

An absent code represents an empty close payload and requires an empty reason. The reason borrows the backing bytes.

### `encoded_close_payload` {#encoded-close-payload}

{{signature:riwo.websocket.encoded-close-payload}}

Owns up to 125 bytes of encoded payload.

### `encoded_close_payload::buffer()` {#encoded-close-payload-buffer}

{{signature:riwo.websocket.encoded-close-payload.buffer}}

Returns a view of the used bytes. Keep the object alive and unchanged until the transport finishes writing them.

### `encode_close_payload(frame)` {#encode-close-payload}

{{signature:riwo.websocket.encode-close-payload.frame}}

Encodes the status and reason owned by the frame into an owned payload. It applies the same validation as the view overload.

#### `encode_close_payload(payload)` {#encode-close-payload-view}

{{signature:riwo.websocket.encode-close-payload.view}}

Accepts a borrowed view. A missing status requires an empty reason and produces an empty payload. A present status is encoded into two network-order bytes followed by up to 123 UTF-8 bytes. Invalid status, oversized reason, and invalid UTF-8 return distinct protocol errors.

### `decode_close_payload()` {#decode-close-payload}

{{signature:riwo.websocket.decode-close-payload}}

Pass the entire unmasked close payload. A zero-byte buffer succeeds with no status. A one-byte buffer, an invalid status, or more than 125 bytes returns `protocol_errc::invalid_close_payload`. Invalid reason text returns `protocol_errc::invalid_utf8`. The returned reason references the input buffer.

### `is_valid_close_code()` {#is-valid-close-code}

{{signature:riwo.websocket.is-valid-close-code}}

Accepts the named `close_code` values and the range 3000 through 4999.

## Error categories and predicates {#errors}

### `protocol_errc` {#protocol-errc}

{{signature:riwo.websocket.protocol-errc}}

Frame parsing and encoding use this category for invalid frame structure, fragmentation or payloads.

### `protocol_error_category()` {#protocol-error-category}

{{signature:riwo.websocket.protocol-error-category}}

Returns the shared error category for framing, fragmentation and payload failures.

#### `make_error_code(protocol_errc)` {#make-error-code-protocol}

{{signature:riwo.websocket.make-error-code.protocol}}

Converts a protocol error enumerator to an error code in the protocol category. Compare it against parser or encoder failures.

### `close_code_for()` {#close-code-for}

{{signature:riwo.websocket.close-code-for}}

Maps invalid UTF-8 to `invalid_payload`, oversized frames to `message_too_big`, and other protocol errors to `protocol_error`.

### `errc` {#errc}

{{signature:riwo.websocket.errc}}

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

### `error_category()` {#error-category}

{{signature:riwo.websocket.error-category}}

Returns the shared error category for WebSocket operation errors such as opening handshakes and stream-state failures.

#### `make_error_code(errc)` {#make-error-code-operation}

{{signature:riwo.websocket.make-error-code.operation}}

Converts an operation error enumerator to a comparable error code in the WebSocket operation category.

### Opcode predicates {#opcode-predicates}

#### `is_known_opcode()` {#is-known-opcode}

{{signature:riwo.websocket.is-known-opcode}}

Returns true for the six defined opcodes, including continuation, text, binary, close, ping and pong.

#### `is_control_opcode()` {#is-control-opcode}

{{signature:riwo.websocket.is-control-opcode}}

Identifies the close, ping and pong control opcodes.

#### `is_data_opcode()` {#is-data-opcode}

{{signature:riwo.websocket.is-data-opcode}}

Identifies text and binary, the opcodes that begin a data message. Continuation is tested separately.

## Members, overloads, and values {#member-reference}

Include `<riwo/websocket/cxx/configs.h>` to query the installed build's compression support. The generated `RIWO_WEBSOCKET_ZLIB_SUPPORT` macro also reflects the CMake option of the same name. The `reserved_bits` flags combine `reserved_bit` values using the bitwise operators, for example `reserved_bit::rsv1 | reserved_bit::rsv2`. Both WebSocket error enums support conversion through the error-code backend selected by the build.

### `encoded_frame_header` {#members-protocol-encoded-frame-header}

#### `riwo::websocket::encoded_frame_header::storage` {#encoded-frame-header-storage}

{{signature:riwo.websocket.encoded-frame-header.storage}}

Stores up to 14 encoded header bytes. Use buffer() for the active prefix.

#### `riwo::websocket::encoded_frame_header::size` {#encoded-frame-header-size}

{{signature:riwo.websocket.encoded-frame-header.size}}

Number of active bytes in storage, or zero for the default value.

### `encoded_close_payload` {#members-protocol-encoded-close-payload}

#### `riwo::websocket::encoded_close_payload::storage` {#encoded-close-payload-storage}

{{signature:riwo.websocket.encoded-close-payload.storage}}

Stores the encoded close status and reason, up to 125 bytes. Use buffer() for its active prefix.

#### `riwo::websocket::encoded_close_payload::size` {#encoded-close-payload-size}

{{signature:riwo.websocket.encoded-close-payload.size}}

Number of encoded close payload bytes in storage.

### `opening_request` {#members-protocol-opening-request}

#### `riwo::websocket::opening_request::key` {#opening-request-key}

{{signature:riwo.websocket.opening-request.key}}

Owns the HTTP/1 WebSocket handshake key. Extended CONNECT does not require this key.

#### `riwo::websocket::opening_request::subprotocols` {#opening-request-subprotocols}

{{signature:riwo.websocket.opening-request.subprotocols}}

Owns the requested subprotocol tokens in offer order.

#### `riwo::websocket::opening_request::extensions` {#opening-request-extensions}

{{signature:riwo.websocket.opening-request.extensions}}

Owns the requested extension offers and their parameters.

### `opening_response` {#members-protocol-opening-response}

#### `riwo::websocket::opening_response::subprotocol` {#opening-response-subprotocol}

{{signature:riwo.websocket.opening-response.subprotocol}}

Optional subprotocol selected in the server's handshake response.

#### `riwo::websocket::opening_response::extensions` {#opening-response-extensions}

{{signature:riwo.websocket.opening-response.extensions}}

Owns the negotiated extensions parsed from or written to the response.

### `frame_parse_result` {#members-protocol-frame-parse-result}

#### `riwo::websocket::frame_parse_result::consumed` {#frame-parse-result-consumed}

{{signature:riwo.websocket.frame-parse-result.consumed}}

Number of bytes consumed from this call's input, including header and payload bytes.

#### `riwo::websocket::frame_parse_result::payload` {#frame-parse-result-payload}

{{signature:riwo.websocket.frame-parse-result.payload}}

Borrows the current payload slice from the caller's input buffer. Keep that buffer valid or copy the data.

#### `riwo::websocket::frame_parse_result::payload_offset` {#frame-parse-result-payload-offset}

{{signature:riwo.websocket.frame-parse-result.payload-offset}}

Byte offset within the current frame for the returned payload slice. Use it when applying a mask incrementally.

#### `riwo::websocket::frame_parse_result::header_ready` {#frame-parse-result-header-ready}

{{signature:riwo.websocket.frame-parse-result.header-ready}}

True when this call reads a complete header, so header() exposes its parsed fields.

#### `riwo::websocket::frame_parse_result::frame_finished` {#frame-parse-result-frame-finished}

{{signature:riwo.websocket.frame-parse-result.frame-finished}}

True when this call consumes the last byte of the frame, including a header-only frame with a zero-length payload.

### `role` {#members-protocol-role}

#### `riwo::websocket::role::client` {#role-client}

{{signature:riwo.websocket.role.client}}

Applies client-side framing rules. Outgoing frames use a mask, and incoming frames must be unmasked.

#### `riwo::websocket::role::server` {#role-server}

{{signature:riwo.websocket.role.server}}

Applies server-side framing rules. Incoming client frames must be masked.

### `reserved_bit` {#members-protocol-reserved-bit}

#### `riwo::websocket::reserved_bit::rsv1` {#reserved-bit-rsv1}

{{signature:riwo.websocket.reserved-bit.rsv1}}

First reserved bit. Negotiated permessage-deflate uses this bit for compressed messages.

#### `riwo::websocket::reserved_bit::rsv2` {#reserved-bit-rsv2}

{{signature:riwo.websocket.reserved-bit.rsv2}}

Second reserved bit, available only when the frame codec permits it.

#### `riwo::websocket::reserved_bit::rsv3` {#reserved-bit-rsv3}

{{signature:riwo.websocket.reserved-bit.rsv3}}

Third reserved bit, available only when the frame codec permits it.

### `extension_parameter` {#members-protocol-extension-parameter}

#### `riwo::websocket::extension_parameter::name` {#extension-parameter-name}

{{signature:riwo.websocket.extension-parameter.name}}

Owns the parameter token in the extension offer or response.

#### `riwo::websocket::extension_parameter::value` {#extension-parameter-value}

{{signature:riwo.websocket.extension-parameter.value}}

Owns the optional parameter value. An empty optional represents a parameter with no assigned value.

### `extension` {#members-protocol-extension}

#### `riwo::websocket::extension::name` {#extension-name}

{{signature:riwo.websocket.extension.name}}

Owns the extension token, such as permessage-deflate.

#### `riwo::websocket::extension::parameters` {#extension-parameters}

{{signature:riwo.websocket.extension.parameters}}

Owns the extension's parameter list.

### `permessage_deflate_options` {#members-protocol-permessage-deflate-options}

#### `riwo::websocket::permessage_deflate_options::server_no_context_takeover` {#permessage-deflate-options-server-no-context-takeover}

{{signature:riwo.websocket.permessage-deflate-options.server-no-context-takeover}}

Requests that the server reset its compression context between messages.

#### `riwo::websocket::permessage_deflate_options::client_no_context_takeover` {#permessage-deflate-options-client-no-context-takeover}

{{signature:riwo.websocket.permessage-deflate-options.client-no-context-takeover}}

Requests that the client reset its compression context between messages.

#### `riwo::websocket::permessage_deflate_options::server_max_window_bits` {#permessage-deflate-options-server-max-window-bits}

{{signature:riwo.websocket.permessage-deflate-options.server-max-window-bits}}

Optional limit on the server's deflate window, expressed as its base-two exponent.

#### `riwo::websocket::permessage_deflate_options::client_max_window_bits` {#permessage-deflate-options-client-max-window-bits}

{{signature:riwo.websocket.permessage-deflate-options.client-max-window-bits}}

Optional limit on the client's deflate window, expressed as its base-two exponent.

#### `riwo::websocket::permessage_deflate_options::offer_client_max_window_bits` {#permessage-deflate-options-offer-client-max-window-bits}

{{signature:riwo.websocket.permessage-deflate-options.offer-client-max-window-bits}}

Includes a client_max_window_bits offer without a value when no explicit value is supplied.

### `frame_codec_config` {#members-protocol-frame-codec-config}

#### `riwo::websocket::frame_codec_config::local_role` {#frame-codec-config-local-role}

{{signature:riwo.websocket.frame-codec-config.local-role}}

Selects local client or server masking rules.

#### `riwo::websocket::frame_codec_config::max_frame_size` {#frame-codec-config-max-frame-size}

{{signature:riwo.websocket.frame-codec-config.max-frame-size}}

Maximum accepted frame payload in bytes. Zero disables this size check.

#### `riwo::websocket::frame_codec_config::allowed_rsv` {#frame-codec-config-allowed-rsv}

{{signature:riwo.websocket.frame-codec-config.allowed-rsv}}

Reserved bits explicitly permitted by the codec configuration.

### `opcode` {#members-protocol-opcode}

#### `riwo::websocket::opcode::continuation` {#opcode-continuation}

{{signature:riwo.websocket.opcode.continuation}}

Continues the current fragmented data message.

#### `riwo::websocket::opcode::text` {#opcode-text}

{{signature:riwo.websocket.opcode.text}}

Starts a text data message.

#### `riwo::websocket::opcode::binary` {#opcode-binary}

{{signature:riwo.websocket.opcode.binary}}

Starts a binary data message.

#### `riwo::websocket::opcode::close` {#opcode-close}

{{signature:riwo.websocket.opcode.close}}

The close control frame starts or acknowledges connection closing.

#### `riwo::websocket::opcode::ping` {#opcode-ping}

{{signature:riwo.websocket.opcode.ping}}

Requests a pong with matching payload.

#### `riwo::websocket::opcode::pong` {#opcode-pong}

{{signature:riwo.websocket.opcode.pong}}

Replies to a ping or carries an unsolicited pong.

### `close_code` {#members-protocol-close-code}

#### `riwo::websocket::close_code::normal_closure` {#close-code-normal-closure}

{{signature:riwo.websocket.close-code.normal-closure}}

The peer completed the purpose of the connection and is closing normally.

#### `riwo::websocket::close_code::going_away` {#close-code-going-away}

{{signature:riwo.websocket.close-code.going-away}}

An endpoint is going away, such as when a service shuts down.

#### `riwo::websocket::close_code::protocol_error` {#close-code-protocol-error}

{{signature:riwo.websocket.close-code.protocol-error}}

The peer detected a WebSocket protocol error.

#### `riwo::websocket::close_code::unsupported_data` {#close-code-unsupported-data}

{{signature:riwo.websocket.close-code.unsupported-data}}

The peer cannot accept the supplied type of data.

#### `riwo::websocket::close_code::invalid_payload` {#close-code-invalid-payload}

{{signature:riwo.websocket.close-code.invalid-payload}}

The message contains invalid payload data, such as malformed UTF-8 text.

#### `riwo::websocket::close_code::policy_violation` {#close-code-policy-violation}

{{signature:riwo.websocket.close-code.policy-violation}}

The message violates a policy applied by the peer.

#### `riwo::websocket::close_code::message_too_big` {#close-code-message-too-big}

{{signature:riwo.websocket.close-code.message-too-big}}

The message exceeds the peer's supported limits.

#### `riwo::websocket::close_code::mandatory_extension` {#close-code-mandatory-extension}

{{signature:riwo.websocket.close-code.mandatory-extension}}

The client expected an extension that the server did not negotiate.

#### `riwo::websocket::close_code::internal_error` {#close-code-internal-error}

{{signature:riwo.websocket.close-code.internal-error}}

A server condition prevented it from fulfilling the request.

#### `riwo::websocket::close_code::service_restart` {#close-code-service-restart}

{{signature:riwo.websocket.close-code.service-restart}}

The service is restarting.

#### `riwo::websocket::close_code::try_again_later` {#close-code-try-again-later}

{{signature:riwo.websocket.close-code.try-again-later}}

The peer indicates that the operation can be retried later.

#### `riwo::websocket::close_code::bad_gateway` {#close-code-bad-gateway}

{{signature:riwo.websocket.close-code.bad-gateway}}

A gateway or proxy received an invalid upstream response.

### `close_frame` {#members-protocol-close-frame}

#### `riwo::websocket::close_frame::code` {#close-frame-code}

{{signature:riwo.websocket.close-frame.code}}

Status encoded into the close payload. Defaults to normal_closure.

#### `riwo::websocket::close_frame::reason` {#close-frame-reason}

{{signature:riwo.websocket.close-frame.reason}}

Owns the UTF-8 reason text. Encoding validates UTF-8 and the overall control-frame size limit.

#### `riwo::websocket::close_frame::close_frame` {#close-frame-construct-default}

{{signature:riwo.websocket.close-frame.construct-default}}

Creates a normal-closure frame with an empty reason.

### `close_payload_view` {#members-protocol-close-payload-view}

#### `riwo::websocket::close_payload_view::code` {#close-payload-view-code}

{{signature:riwo.websocket.close-payload-view.code}}

Status from the payload, or empty for a close frame with no payload.

#### `riwo::websocket::close_payload_view::reason` {#close-payload-view-reason}

{{signature:riwo.websocket.close-payload-view.reason}}

UTF-8 reason view that borrows the decoded input buffer.

### `masking_key` {#members-protocol-masking-key}

#### `riwo::websocket::masking_key::bytes` {#masking-key-bytes}

{{signature:riwo.websocket.masking-key.bytes}}

Four mask bytes applied cyclically across the payload.

#### `riwo::websocket::masking_key::operator==` {#masking-key-operator-assign}

{{signature:riwo.websocket.masking-key.operator-assign}}

Compares all four mask bytes for equality.

### `frame_header` {#members-protocol-frame-header}

#### `riwo::websocket::frame_header::fin` {#frame-header-fin}

{{signature:riwo.websocket.frame-header.fin}}

Indicates that the frame finishes the message or is an unfragmented control frame.

#### `riwo::websocket::frame_header::rsv` {#frame-header-rsv}

{{signature:riwo.websocket.frame-header.rsv}}

Reserved-bit flags from the wire header.

#### `riwo::websocket::frame_header::op` {#frame-header-op}

{{signature:riwo.websocket.frame-header.op}}

Operation code carried by the frame.

#### `riwo::websocket::frame_header::payload_size` {#frame-header-payload-size}

{{signature:riwo.websocket.frame-header.payload-size}}

Declared payload size in bytes, excluding the encoded header.

#### `riwo::websocket::frame_header::mask` {#frame-header-mask}

{{signature:riwo.websocket.frame-header.mask}}

Optional four-byte key. Presence must follow the client/server framing rules.

### `protocol_errc` {#members-protocol-protocol-errc}

#### `riwo::websocket::protocol_errc::reserved_opcode` {#protocol-errc-reserved-opcode}

{{signature:riwo.websocket.protocol-errc.reserved-opcode}}

The received or outgoing opcode is not one of the supported frame opcodes.

#### `riwo::websocket::protocol_errc::unexpected_rsv` {#protocol-errc-unexpected-rsv}

{{signature:riwo.websocket.protocol-errc.unexpected-rsv}}

The frame sets a reserved bit that was not allowed in its context.

#### `riwo::websocket::protocol_errc::unexpected_mask` {#protocol-errc-unexpected-mask}

{{signature:riwo.websocket.protocol-errc.unexpected-mask}}

The frame has a mask where the role rules prohibit it.

#### `riwo::websocket::protocol_errc::missing_mask` {#protocol-errc-missing-mask}

{{signature:riwo.websocket.protocol-errc.missing-mask}}

The role rules require a mask, but the frame omitted it.

#### `riwo::websocket::protocol_errc::noncanonical_length` {#protocol-errc-noncanonical-length}

{{signature:riwo.websocket.protocol-errc.noncanonical-length}}

The frame encoded the length in a larger form than needed.

#### `riwo::websocket::protocol_errc::invalid_64bit_length` {#protocol-errc-invalid-64bit-length}

{{signature:riwo.websocket.protocol-errc.invalid-64bit-length}}

The high bit of a 64-bit payload length is set.

#### `riwo::websocket::protocol_errc::fragmented_control_frame` {#protocol-errc-fragmented-control-frame}

{{signature:riwo.websocket.protocol-errc.fragmented-control-frame}}

A control frame was marked as a non-final fragment.

#### `riwo::websocket::protocol_errc::ctrl_payload_too_large` {#protocol-errc-ctrl-payload-too-large}

{{signature:riwo.websocket.protocol-errc.ctrl-payload-too-large}}

A control frame carries more than 125 payload bytes.

#### `riwo::websocket::protocol_errc::frame_too_large` {#protocol-errc-frame-too-large}

{{signature:riwo.websocket.protocol-errc.frame-too-large}}

The payload exceeds the configured frame limit.

#### `riwo::websocket::protocol_errc::invalid_close_payload` {#protocol-errc-invalid-close-payload}

{{signature:riwo.websocket.protocol-errc.invalid-close-payload}}

A close payload contains an invalid length or invalid status code.

#### `riwo::websocket::protocol_errc::invalid_utf8` {#protocol-errc-invalid-utf8}

{{signature:riwo.websocket.protocol-errc.invalid-utf8}}

Text message data or a close reason is not valid UTF-8.

#### `riwo::websocket::protocol_errc::unexpected_continuation` {#protocol-errc-unexpected-continuation}

{{signature:riwo.websocket.protocol-errc.unexpected-continuation}}

A continuation frame arrived without an active fragmented message.

#### `riwo::websocket::protocol_errc::data_during_fragmentation` {#protocol-errc-data-during-fragmentation}

{{signature:riwo.websocket.protocol-errc.data-during-fragmentation}}

A new data frame started before the active fragmented message ended.

#### `riwo::websocket::protocol_errc::invalid_compressed_payload` {#protocol-errc-invalid-compressed-payload}

{{signature:riwo.websocket.protocol-errc.invalid-compressed-payload}}

The compressed payload could not be decoded using the negotiated compression.

### Free functions and constants {#members-protocol-websocket}

#### `riwo::websocket::permessage_deflate_available_v` {#permessage-deflate-available}

{{signature:riwo.websocket.permessage-deflate.available}}

Compile-time check for the installed SDK's Zlib-backed compression support. A connection still has to negotiate permessage-deflate before using it.

## Related pages {#related}

- {{page:api.websocket.client}}
- {{page:api.websocket.server}}
- {{page:api.websocket.stream}}
