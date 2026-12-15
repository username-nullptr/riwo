Use message limits for byte and count budgets, and timeout_policy for client wait durations.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/limits.h>`, `<riwo/http/timeout.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

HTTP engines use the limits on message syntax. Client and server operations also use body budgets when buffering or discarding data. A larger decoded body may have a separate compression limit.

## Public API {#declarations}

### `riwo::http::message_limits` {#message-limits}

{{signature:riwo.http.protocol.message-limits.message-limits}}

Value settings shared by protocol parsing and client/server body handling.

### `riwo::http::message_limits::max_start_line_size` {#message-limits-max-start-line-size}

{{signature:riwo.http.protocol.message-limits.message-limits-max-start-line-size}}

Maximum start-line byte count. The default is 8 KiB.

### `riwo::http::message_limits::max_field_name_size` {#message-limits-max-field-name-size}

{{signature:riwo.http.protocol.message-limits.message-limits-max-field-name-size}}

Maximum individual field-name byte count. The default is 8 KiB.

### `riwo::http::message_limits::max_field_value_size` {#message-limits-max-field-value-size}

{{signature:riwo.http.protocol.message-limits.message-limits-max-field-value-size}}

Maximum individual field-value byte count. The default is 16 KiB.

### `riwo::http::message_limits::max_header_list_size` {#message-limits-max-header-list-size}

{{signature:riwo.http.protocol.message-limits.message-limits-max-header-list-size}}

Maximum aggregate header-list size, default 64 KiB.

### `riwo::http::message_limits::max_field_count` {#message-limits-max-field-count}

{{signature:riwo.http.protocol.message-limits.message-limits-max-field-count}}

Maximum number of fields, default 100.

### `riwo::http::message_limits::max_body_size` {#message-limits-max-body-size}

{{signature:riwo.http.protocol.message-limits.message-limits-max-body-size}}

Optional maximum body size. An empty value leaves this particular limit unset.

### `riwo::http::message_limits::max_buffered_body` {#message-limits-max-buffered-body}

{{signature:riwo.http.protocol.message-limits.message-limits-max-buffered-body}}

Maximum bytes allowed for operations that accumulate a body, default 8 MiB.

### `riwo::http::message_limits::max_discard_body` {#message-limits-max-discard-body}

{{signature:riwo.http.protocol.message-limits.message-limits-max-discard-body}}

Maximum bytes to discard when consuming an unwanted body, default 1 MiB.

### `riwo::http::timeout_policy` {#timeout-policy}

{{signature:riwo.http.protocol.message-limits.timeout-policy}}

Client wait durations in milliseconds, with an optional overall deadline.

### `riwo::http::timeout_policy::connect` {#timeout-policy-connect}

{{signature:riwo.http.protocol.message-limits.timeout-policy-connect}}

Connection-stage timeout, default 30 seconds.

### `riwo::http::timeout_policy::header` {#timeout-policy-header}

{{signature:riwo.http.protocol.message-limits.timeout-policy-header}}

Wait for the response header, default 30 seconds.

### `riwo::http::timeout_policy::body_idle` {#timeout-policy-body-idle}

{{signature:riwo.http.protocol.message-limits.timeout-policy-body-idle}}

Maximum idle wait between body I/O progress, default 30 seconds.

### `riwo::http::timeout_policy::overall` {#timeout-policy-overall}

{{signature:riwo.http.protocol.message-limits.timeout-policy-overall}}

Optional timeout for the operation as a whole. The default leaves it unset.

### `riwo::http::timeout_policy::pool_wait` {#timeout-policy-pool-wait}

{{signature:riwo.http.protocol.message-limits.timeout-policy-pool-wait}}

Wait for pooled connection capacity, default 30 seconds.

## Errors {#errors}

Input that exceeds a parsing limit can return header_limit_exceeded. A buffered-body or application budget can report buffer_limit_exceeded. Timeout failures use the operation's regular error result.

## See also {#related}

{{page:api.http.protocol}}
