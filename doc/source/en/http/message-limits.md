Use message limits for byte and count budgets, and timeout_policy for client wait durations.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/limits.h>`, `<riwo/http/timeout.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

HTTP engines use the limits on message syntax. Client and server operations also use body budgets when buffering or discarding data. A larger decoded body may have a separate compression limit.

## Public API <a name="declarations"></a>

### `riwo::http::message_limits` <a name="message-limits"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits -->

Value settings shared by protocol parsing and client/server body handling.

### `riwo::http::message_limits::max_start_line_size` <a name="message-limits-max-start-line-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-start-line-size -->

Maximum start-line byte count. The default is 8 KiB.

### `riwo::http::message_limits::max_field_name_size` <a name="message-limits-max-field-name-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-field-name-size -->

Maximum individual field-name byte count. The default is 8 KiB.

### `riwo::http::message_limits::max_field_value_size` <a name="message-limits-max-field-value-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-field-value-size -->

Maximum individual field-value byte count. The default is 16 KiB.

### `riwo::http::message_limits::max_header_list_size` <a name="message-limits-max-header-list-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-header-list-size -->

Maximum aggregate header-list size, default 64 KiB.

### `riwo::http::message_limits::max_field_count` <a name="message-limits-max-field-count"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-field-count -->

Maximum number of fields, default 100.

### `riwo::http::message_limits::max_body_size` <a name="message-limits-max-body-size"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-body-size -->

Optional maximum body size. An empty value leaves this particular limit unset.

### `riwo::http::message_limits::max_buffered_body` <a name="message-limits-max-buffered-body"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-buffered-body -->

Maximum bytes allowed for operations that accumulate a body, default 8 MiB.

### `riwo::http::message_limits::max_discard_body` <a name="message-limits-max-discard-body"></a>

<!-- signature:riwo.http.protocol.message-limits.message-limits-max-discard-body -->

Maximum bytes to discard when consuming an unwanted body, default 1 MiB.

### `riwo::http::timeout_policy` <a name="timeout-policy"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy -->

Client wait durations in milliseconds, with an optional overall deadline.

### `riwo::http::timeout_policy::connect` <a name="timeout-policy-connect"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-connect -->

Connection-stage timeout, default 30 seconds.

### `riwo::http::timeout_policy::header` <a name="timeout-policy-header"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-header -->

Wait for the response header, default 30 seconds.

### `riwo::http::timeout_policy::body_idle` <a name="timeout-policy-body-idle"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-body-idle -->

Maximum idle wait between body I/O progress, default 30 seconds.

### `riwo::http::timeout_policy::overall` <a name="timeout-policy-overall"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-overall -->

Optional timeout for the operation as a whole. The default leaves it unset.

### `riwo::http::timeout_policy::pool_wait` <a name="timeout-policy-pool-wait"></a>

<!-- signature:riwo.http.protocol.message-limits.timeout-policy-pool-wait -->

Wait for pooled connection capacity, default 30 seconds.

## Errors <a name="errors"></a>

Input that exceeds a parsing limit can return header_limit_exceeded. A buffered-body or application budget can report buffer_limit_exceeded. Timeout failures use the operation's regular error result.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
