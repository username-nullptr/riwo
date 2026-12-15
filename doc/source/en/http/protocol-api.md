Use `riwo::http::protocol_policy` to choose which protocol versions a client may use. On success, inspect the negotiated version and HTTP response status. On failure, inspect the operation’s `riwo::error_code`.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/version.h>` for wire versions, `<riwo/http/protocol/policy.h>` for selection policy, and `<riwo/http/error.h>` for error codes and diagnostics. Include `<riwo/http/cxx/configs.h>` to query the features compiled into the installed library.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations <a name="declarations"></a>

### `riwo::http::protocol` <a name="protocol"></a>

`<riwo/http/version.h>`

```cpp
enum class protocol
{
	v1_0, v1_1, v1 = v1_1,
#if RIWO_HTTP_HTTP2_SUPPORT
	v2_0, v2 = v2_0
#endif //RIWO_HTTP_HTTP2_SUPPORT
};
```

Use this enum for the wire version. For example, `reply.selected_protocol()` returns the version selected for the connection.

### `protocol::v1_0` <a name="protocol-v1-0"></a>

Selects HTTP/1.0 when configuring an HTTP/1 engine or interpreting the reported version.

### `protocol::v1_1` <a name="protocol-v1-1"></a>

Selects HTTP/1.1. This is the default version for an HTTP/1 connection engine.

### `protocol::v1` <a name="protocol-v1"></a>

Alias for `protocol::v1_1`. Use one spelling in a `switch` because both have the same value.

### `protocol::v2_0` <a name="protocol-v2-0"></a>

Selects HTTP/2. This enumerator is declared only when `RIWO_HTTP_HTTP2_SUPPORT` is enabled.

### `protocol::v2` <a name="protocol-v2"></a>

Alias for `protocol::v2_0`, declared under the same HTTP/2 build condition.

### `riwo::http::protocol_requirement` <a name="protocol-requirement"></a>

`<riwo/http/protocol/policy.h>`

```cpp
enum class protocol_requirement
{
	automatic, v1,
#if RIWO_HTTP_HTTP2_SUPPORT
	v2
#endif //RIWO_HTTP_HTTP2_SUPPORT
};
```

`automatic` lets the transport select an eligible version. `v1` requires HTTP/1. With HTTP/2 enabled, `v2` requires HTTP/2. These are requirements used before opening the connection.

### `riwo::http::protocol_policy` <a name="protocol-policy"></a>

`<riwo/http/protocol/policy.h>`

```cpp
struct protocol_policy
{
	std::vector<protocol> preference {
#if RIWO_HTTP_HTTP2_SUPPORT
		protocol::v2,
#endif //RIWO_HTTP_HTTP2_SUPPORT
		protocol::v1_1
	};
	protocol_requirement requirement = protocol_requirement::automatic;
};
```

Set `requirement` to constrain the selection, and `preference` to supply ordered candidate versions. By default, `requirement` is `automatic`. With HTTP/2 enabled, the default list is `protocol::v2`, then `protocol::v1_1`. Otherwise it contains `protocol::v1_1` alone. The transport also constrains the result. For a cleartext HTTP client with default settings, automatic selection uses HTTP/1.1.

### `riwo::http::http2_available_v` <a name="http2-available"></a>

`<riwo/http/cxx/configs.h>`

<!-- signature:riwo.http.http2-available -->

This compile-time boolean reports whether this library includes HTTP/2. Use the corresponding preprocessor guard around code naming `protocol::v2_0` or an HTTP/2-only type. With `RIWO_HTTP2_SUPPORT=AUTO`, the Riwo build determines availability from the installed nghttp2 dependency.

### `gzip_available_v` <a name="gzip-available"></a>

`<riwo/http/cxx/configs.h>`

<!-- signature:riwo.http.gzip-available -->

This compile-time boolean reports whether Riwo was built with HTTP zlib support. The `RIWO_HTTP_ZLIB_SUPPORT` CMake option enables it. A particular response’s content encoding is a property of that response.

### `riwo::http::errc` <a name="errc"></a>

`<riwo/http/error.h>`

<!-- signature:riwo.http.errc -->

Lists errors from Riwo’s HTTP implementation. Compare an operation error to `make_error_code(errc::...)` to identify a particular failure. The error guide below includes all 20 named codes.

### `riwo::http::error_category()` <a name="error-category"></a>

`<riwo/http/error.h>`

<!-- signature:riwo.http.error-category -->

Returns a reference to the shared HTTP error category. Its `name()` is `riwo::http`. An HTTP operation can also return an error from the underlying transport or system.

### `riwo::http::make_error_code()` <a name="make-error-code"></a>

`<riwo/http/error.h>`

<!-- signature:riwo.http.make-error-code -->

Returns an error code containing the integer value of the enumerator and `error_category()`. Inspect the returned code’s `message()` for its description.

### `riwo::http::error_info` <a name="error-info"></a>

`<riwo/http/error.h>`

```cpp
struct error_info
{
	error_code code {};
	error_scope scope = error_scope::application;

	optional<protocol> selected_protocol {};
	optional<int32_t> stream_id {};
	optional<uint32_t> wire_error_code {};

	request_delivery delivery = request_delivery::not_started;
	bool retryable = false;
};
```

A stream reset event carries this diagnostic record. For an HTTP/2 reset, the engine supplies the selected protocol, stream ID and peer wire error code when available. Test each optional before accessing it.

### `riwo::http::error_scope` <a name="error-scope"></a>

`<riwo/http/error.h>`

```cpp
enum class error_scope
{
	transport,
	negotiation,
	connection_protocol,
	stream_protocol,
	timeout,
	cancelled,
	application
};
```

Classifies the failure location or cause. For example, `stream_protocol` identifies a protocol failure associated with a stream, while `connection_protocol` identifies one associated with the connection.

### `riwo::http::request_delivery` <a name="request-delivery"></a>

`<riwo/http/error.h>`

```cpp
enum class request_delivery
{
	not_started,
	definitely_not_processed,
	possibly_processed
};
```

Describes what is known about request delivery. With `possibly_processed`, the peer may already have performed the operation. The client retry path rules out replay in that state and also consults the retry policy and body replayability.

## Choose a version and inspect the result <a name="behavior"></a>

This function takes an already constructed client. It requests HTTP/1 and waits for the reply head. A status such as `404` is a valid HTTP response: read it from the reply after checking the operation error. When reading the body, check the result of that operation separately.

```cpp
#include <riwo/http/client.h>
#include <iostream>

void inspect(riwo::http::client &client)
{
	namespace http = riwo::http;
	auto config = client.config();
	config.protocols.requirement = http::protocol_requirement::v1;
	client.set_config(std::move(config));

	riwo::error_code error;
	auto reply = client.get("http://127.0.0.1:8080/hello/Riwo", error);
	if( error == http::make_error_code(http::errc::negotiation_failed) )
	{
		std::cerr << "Protocol negotiation failed\n";
		return ;
	}
	if( error )
	{
		std::cerr << error.message() << '\n';
		return ;
	}
	if( reply.selected_protocol() == http::protocol::v1_1 )
		std::cout << "HTTP/1.1 ";
	std::cout << reply.status().code() << '\n';
}
```

## HTTP error codes <a name="errors"></a>

Each entry below is a member of `riwo::http::errc`. The number in parentheses is its value in Riwo’s HTTP error category. Compare the complete error code so that errors from other categories stay distinguishable.

### Request and response syntax <a name="message-errors"></a>

- `invalid_method` (1) The method is invalid. Check the method token supplied by the caller.
- `invalid_status` (2) The status is invalid for the operation. For example, `inform()` accepts informational statuses and excludes `101 Switching Protocols`.
- `invalid_target` (3) Check the URL scheme, host and request target. For example, the HTTP client rejects a URL containing a fragment.
- `invalid_field_name` (4) Inspect the header name and whether the protocol or client reserves it.
- `invalid_field_value` (5) Inspect the value in context. For HTTP/2, an empty extended CONNECT protocol is one invalid value.
- `invalid_trailer` (6) Check that the trailing fields are allowed by the message framing and agree with the trailer declaration.
- `invalid_cookie` (18) Cookie parsing failed. Check the name and value in the Cookie or Set-Cookie field.

### Body framing and limits <a name="body-errors"></a>

- `header_limit_exceeded` (7) The header block exceeded a configured limit. Inspect its size and the applicable header limits.
- `body_length_mismatch` (8) The body length disagrees with its declared length. Check both Content-Length and the bytes actually written before finishing.
- `body_not_allowed` (9) A response used a nonempty body specification where its status forbids a body. Check the status before choosing the body specification.
- `request_body_closed` (10) The request body is closed. Inspect the request body lifecycle when reporting this code.
- `buffer_limit_exceeded` (13) A buffering limit was reached. For a buffered reply, inspect `max_buffered_body` or consume the response incrementally.
- `unexpected_eof` (19) Input ended while the protocol engine still expected data. Check the peer shutdown and message framing.

### Negotiation and protocol state <a name="state-errors"></a>

- `operation_in_progress` (11) An incompatible operation is pending. For example, a second response cannot start while the first response is being submitted.
- `operation_not_permitted` (12) The operation is incompatible with the current state. A server exchange reports it when another response has already started.
- `negotiation_failed` (14) The requested policy could not select a protocol, or a required handshake failed. For example, the client rejects an empty protocol preference list.
- `connection_protocol_error` (15) The protocol error concerns the connection. Inspect connection-level input and diagnostics.
- `stream_protocol_error` (16) The protocol error concerns a stream. An HTTP/2 stream reset may include the stream ID and the wire error code.
- `operation_not_supported` (17) The requested capability is unavailable. One example is submitting a streaming response body to the HTTP/1.0 serializer.
- `invalid_protocol_action` (20) The engine rejected an action for its role or state. For example, opening a request on the HTTP/2 engine requires the client role and a fresh, nonzero stream token.

## See also <a name="related"></a>

Use [`riwo::http::method`](method.md#method) for the request method, [`riwo::http::status`](status.md#status) for the response status, and [fields class](fields.md) to read and update header fields.

The [HTTP client example](client-example.md) chooses a protocol policy and prints the selected version. The [protocol engine example](protocol-example.md) transfers bytes between client and server engines. The [synchronous client](client-sync-example.md) checks errors from both the request and body read. See [CMake options](../cmake/options-reference.md) for the HTTP/2 and zlib configuration switches.

## Protocol options and diagnostics <a name="additional-protocol-declarations"></a>

### `riwo::http::core_concepts` <a name="core-concepts"></a>

<!-- signature:riwo.http.protocol.protocol-api.core-concepts -->

Namespace alias for the [Core](../modules/core-index.md) C++ constraints used by the HTTP signatures, such as text_p and string_p.

### `RIWO_HTTP_SUPPORT` <a name="riwo-http-support"></a>

<!-- signature:riwo.http.protocol.protocol-api.riwo-http-support -->

Identifies the installed HTTP component. Its generated header defines it to 1.

### `RIWO_HTTP_HTTP2_SUPPORT` <a name="riwo-http-http2-support"></a>

<!-- signature:riwo.http.protocol.protocol-api.riwo-http-http2-support -->

Declared when `!defined(RIWO_HTTP_HTTP2_SUPPORT)`.

Compile-time flag for the HTTP/2 surface. Use `#if RIWO_HTTP_HTTP2_SUPPORT` around declarations that reference HTTP/2-only types.

### `RIWO_HTTP_ZLIB_SUPPORT` <a name="riwo-http-zlib-support"></a>

<!-- signature:riwo.http.protocol.protocol-api.riwo-http-zlib-support -->

Declared when `!defined(RIWO_HTTP_ZLIB_SUPPORT)`.

Compile-time flag for gzip support. The header is generated from the HTTP zlib configuration selected at build time.

### `riwo::http::error_scope::transport` <a name="error-scope-transport"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-transport -->

Failure occurred while connecting, reading, writing or otherwise using the transport.

### `riwo::http::error_scope::negotiation` <a name="error-scope-negotiation"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-negotiation -->

The connection could not select or establish the required HTTP protocol.

### `riwo::http::error_scope::connection_protocol` <a name="error-scope-connection-protocol"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-connection-protocol -->

A wire-level failure applies to the connection as a whole.

### `riwo::http::error_scope::stream_protocol` <a name="error-scope-stream-protocol"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-stream-protocol -->

A wire-level failure applies to one stream.

### `riwo::http::error_scope::timeout` <a name="error-scope-timeout"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-timeout -->

An operation exceeded a configured deadline.

### `riwo::http::error_scope::cancelled` <a name="error-scope-cancelled"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-cancelled -->

The operation was cancelled.

### `riwo::http::error_scope::application` <a name="error-scope-application"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-scope-application -->

Identifies a failure in application handling or a diagnostic without a more specific scope.

### `riwo::http::request_delivery::not_started` <a name="request-delivery-not-started"></a>

<!-- signature:riwo.http.protocol.protocol-api.request-delivery-not-started -->

No request delivery has started.

### `riwo::http::request_delivery::definitely_not_processed` <a name="request-delivery-definitely-not-processed"></a>

<!-- signature:riwo.http.protocol.protocol-api.request-delivery-definitely-not-processed -->

The transport or protocol classified the request as definitely not processed.

### `riwo::http::request_delivery::possibly_processed` <a name="request-delivery-possibly-processed"></a>

<!-- signature:riwo.http.protocol.protocol-api.request-delivery-possibly-processed -->

The peer may already have processed the request; preserve this distinction when deciding whether a retry is appropriate.

### `riwo::http::error_info::code` <a name="error-info-code"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-code -->

Operation error code from the HTTP category or an underlying transport/system category.

### `riwo::http::error_info::scope` <a name="error-info-scope"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-scope -->

Identifies the phase or layer in which the failure occurred; defaults to application.

### `riwo::http::error_info::selected_protocol` <a name="error-info-selected-protocol"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-selected-protocol -->

Wire protocol if a version was selected before the failure.

### `riwo::http::error_info::stream_id` <a name="error-info-stream-id"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-stream-id -->

Optional wire stream identifier, when the protocol supplies one.

### `riwo::http::error_info::wire_error_code` <a name="error-info-wire-error-code"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-wire-error-code -->

Optional native protocol error code received from a peer or produced by the engine.

### `riwo::http::error_info::delivery` <a name="error-info-delivery"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-delivery -->

Tracks whether the request had started and whether the peer may have processed it.

### `riwo::http::error_info::retryable` <a name="error-info-retryable"></a>

<!-- signature:riwo.http.protocol.protocol-api.error-info-retryable -->

Diagnostic retryability hint. Request delivery, method properties, replayability and client policy still apply.

### `riwo::http::protocol_requirement::automatic` <a name="protocol-requirement-automatic"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-requirement-automatic -->

Allows negotiation to choose an eligible version from the preference list and transport capabilities.

### `riwo::http::protocol_requirement::v1` <a name="protocol-requirement-v1"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-requirement-v1 -->

Requires the HTTP/1 family; the preference list still distinguishes permitted HTTP/1 versions.

### `riwo::http::protocol_requirement::v2` <a name="protocol-requirement-v2"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-requirement-v2 -->

Declared when `RIWO_HTTP_HTTP2_SUPPORT`.

Requires HTTP/2 when the feature is compiled in.

### `riwo::http::protocol_policy::preference` <a name="protocol-policy-preference"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-policy-preference -->

Ordered candidate versions. The generated default prefers HTTP/2 when available, with HTTP/1.1 following it.

### `riwo::http::protocol_policy::requirement` <a name="protocol-policy-requirement"></a>

<!-- signature:riwo.http.protocol.protocol-api.protocol-policy-requirement -->

Constrains negotiation to a protocol family or permits automatic selection.
