## Overview <a name="overview"></a>

`retry_open()` repeats a WebSocket handshake after selected connection failures. It is useful when a client should reconnect according to an explicit delay and retry policy.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/websocket/retry.h>` and link `Riwo::websocket`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## Behavior <a name="behavior"></a>

## Declarations <a name="declarations"></a>

The following entries describe the retry policy, callbacks, result, and opening overloads.

## Retry configuration <a name="configuration"></a>

### `riwo::websocket::retry_open_options` <a name="retry-options"></a>

<!-- signature:riwo.websocket.retry-options -->

Configures backoff and observation. The defaults begin at 500 ms, multiply the delay by two, cap it at 30 seconds, and add up to 20 percent jitter. `max_attempts == 0` means unbounded retries. Set a finite attempt count when the caller needs a stopping condition. The `decide` callback overrides the default decision and `observe` receives opening and waiting events.

### `riwo::websocket::retry_open_context` <a name="retry-context"></a>

<!-- signature:riwo.websocket.retry-context -->

Describes an opening attempt or its last failure. `attempt` is the completed attempt number, `error` contains the failure, and `endpoint` records the attempted URL. When the server returned an HTTP response, `http_status` is set so policy can distinguish status-based failures.

### `retry_open_decision` <a name="retry-decision"></a>

<!-- signature:riwo.websocket.retry-decision -->

Return `stop()` to finish with the current failure or `retry_after(delay)` to schedule another attempt. Negative delays passed to `retry_after()` are clamped to zero.

### `suggest_retry_open_delay()` <a name="suggest-delay"></a>

<!-- signature:riwo.websocket.suggest-retry-delay -->

Calculates a capped exponential delay using `initial_delay`, `multiplier`, `max_delay`, and `jitter`. A zero failed-attempt count produces zero delay. Invalid multiplier and jitter values are treated as one and zero, respectively.

### `default_retry_open_decision()` <a name="default-decision"></a>

<!-- signature:riwo.websocket.default-retry-decision -->

Retries transient network errors and HTTP status `408`, `429`, or `5xx`. It stops for cancellation, WebSocket protocol or handshake errors, other HTTP statuses, and unrecognized error categories. TLS verification errors therefore stop by default. Provide `decide` to customize this behavior.

### Retry events and callbacks <a name="retry-callbacks"></a>

Both callbacks run on the client executor. Keep their captured objects valid until the operation completes, and avoid blocking the executor.

#### `retry_open_event` <a name="retry-callbacks-retry-event"></a>

<!-- signature:riwo.websocket.retry-event -->

`opening` is emitted before an open attempt starts. `waiting` is emitted after a failed attempt has been selected for retry.

#### `retry_open_decider` <a name="retry-callbacks-retry-decider"></a>

<!-- signature:riwo.websocket.retry-decider -->

Receives the failed attempt context and suggested delay. Return `stop()` to finish or `retry_after(delay)` to continue. A thrown exception stops retries.

#### `retry_open_observer` <a name="retry-callbacks-retry-observer"></a>

<!-- signature:riwo.websocket.retry-observer -->

Receives the event and borrowed context without changing the retry decision. The implementation ignores exceptions from this callback.

## Opening with retries <a name="retry-open"></a>

### `retry_open()` with a request and options <a name="retry-open-request"></a>

<!-- signature:riwo.websocket.retry-open.request-options -->

Pass a client, a `connect_request`, optional retry options, and an asynchronous completion token. The operation returns a `basic_retry_open_result` containing the opened stream on success, the number of attempts, handshake diagnostics, and the last failure. The request is reused for each attempt. If headers, credentials, or endpoint need to change between attempts, use the request factory overload.

### `retry_open()` with a request and default options <a name="retry-open-request-default"></a>

<!-- signature:riwo.websocket.retry-open.request-default -->

This overload uses a default-constructed `retry_open_options` and otherwise follows the same retry policy.

### `retry_open()` with a request factory and options <a name="retry-open-factory"></a>

<!-- signature:riwo.websocket.retry-open.factory-options -->

The factory receives the previous `retry_open_context` and may return a request directly or an awaitable request. This allows refresh of credentials or selection of another endpoint. The factory runs on the client executor. The operation accepts asynchronous completion tokens and supports cancellation through its associated cancellation slot.

### `retry_open()` with a request factory and default options <a name="retry-open-factory-default"></a>

<!-- signature:riwo.websocket.retry-open.factory-default -->

Uses default retry options with the same request-factory behavior.

### `basic_retry_open_result` <a name="retry-result"></a>

<!-- signature:riwo.websocket.retry-result -->

Owns the resulting stream and records `attempts`, the last open diagnostics, and `last_failure`. Inspect the completion error first. On failure, the result still carries diagnostics to explain which endpoint and response were observed.

## Cancellation <a name="cancellation"></a>

`retry_open()` uses asynchronous completion tokens and observes cancellation while opening or waiting between attempts. Keep the client alive until the operation completes. Use `max_attempts` or a custom decision callback to bound reconnect work.

## Errors <a name="errors"></a>

The operation completes with the last connection or handshake error when the policy stops or the attempt limit is reached. Cancellation completes through the supplied asynchronous token.

## Members, overloads, and values <a name="member-reference"></a>

### `retry_open_event` <a name="members-retry-retry-open-event"></a>

#### `riwo::websocket::retry_open_event::opening` <a name="retry-event-opening"></a>

<!-- signature:riwo.websocket.retry-event.opening -->

Emitted immediately before counting and starting a handshake attempt.

#### `riwo::websocket::retry_open_event::waiting` <a name="retry-event-waiting"></a>

<!-- signature:riwo.websocket.retry-event.waiting -->

Emitted after a failed open when the policy chooses another attempt, before the retry timer starts.

### `retry_open_context` <a name="members-retry-retry-open-context"></a>

#### `riwo::websocket::retry_open_context::attempt` <a name="retry-context-attempt"></a>

<!-- signature:riwo.websocket.retry-context.attempt -->

One-based handshake attempt number. The context passed to a factory before its first attempt has the default value zero.

#### `riwo::websocket::retry_open_context::error` <a name="retry-context-error"></a>

<!-- signature:riwo.websocket.retry-context.error -->

The failure error code. The opening event starts with a default, clear code.

#### `riwo::websocket::retry_open_context::endpoint` <a name="retry-context-endpoint"></a>

<!-- signature:riwo.websocket.retry-context.endpoint -->

Owns the endpoint being opened or the endpoint stored by handshake diagnostics after a failure.

#### `riwo::websocket::retry_open_context::http_status` <a name="retry-context-http-status"></a>

<!-- signature:riwo.websocket.retry-context.http-status -->

Contains the response status when a failed attempt received a response head.

### `retry_open_decision` <a name="members-retry-retry-open-decision"></a>

#### `riwo::websocket::retry_open_decision::retry` <a name="retry-decision-retry"></a>

<!-- signature:riwo.websocket.retry-decision.retry -->

When true, schedules another attempt if the retry limit and cancellation allow it.

#### `riwo::websocket::retry_open_decision::delay` <a name="retry-decision-delay"></a>

<!-- signature:riwo.websocket.retry-decision.delay -->

Wait time before another attempt. Negative durations are treated as zero by the retry loop.

#### `riwo::websocket::retry_open_decision::stop` <a name="retry-decision-stop"></a>

<!-- signature:riwo.websocket.retry-decision.stop -->

Creates a decision that stops retrying immediately.

#### `riwo::websocket::retry_open_decision::retry_after` <a name="retry-decision-retry-after"></a>

<!-- signature:riwo.websocket.retry-decision.retry-after -->

Creates a retry decision and clamps a negative delay to zero.

### `retry_open_options` <a name="members-retry-retry-open-options"></a>

#### `riwo::websocket::retry_open_options::initial_delay` <a name="retry-options-initial-delay"></a>

<!-- signature:riwo.websocket.retry-options.initial-delay -->

Suggested delay after the first failed attempt before jitter, defaulting to 500 ms. Negative values are treated as zero.

#### `riwo::websocket::retry_open_options::max_delay` <a name="retry-options-max-delay"></a>

<!-- signature:riwo.websocket.retry-options.max-delay -->

Caps the suggested delay after jitter. If lower than the nonnegative initial delay, the initial delay becomes the cap.

#### `riwo::websocket::retry_open_options::multiplier` <a name="retry-options-multiplier"></a>

<!-- signature:riwo.websocket.retry-options.multiplier -->

Growth factor for subsequent suggested delays, defaulting to 2. Values below 1 or nonfinite values use 1.

#### `riwo::websocket::retry_open_options::jitter` <a name="retry-options-jitter"></a>

<!-- signature:riwo.websocket.retry-options.jitter -->

Fractional variation applied to the suggested delay. It defaults to 0.2; values outside [0, 1] are treated as zero.

#### `riwo::websocket::retry_open_options::max_attempts` <a name="retry-options-max-attempts"></a>

<!-- signature:riwo.websocket.retry-options.max-attempts -->

Maximum number of opening attempts, including the first. Zero leaves the number of attempts to the retry policy and cancellation.

#### `riwo::websocket::retry_open_options::decide` <a name="retry-options-decide"></a>

<!-- signature:riwo.websocket.retry-options.decide -->

Optional custom decider called with a failure context and the suggested delay. An empty function uses the default decision.

#### `riwo::websocket::retry_open_options::observe` <a name="retry-options-observe"></a>

<!-- signature:riwo.websocket.retry-options.observe -->

Optional callback for opening and waiting events. The event context is borrowed for the duration of the call.

### `basic_retry_open_result` <a name="members-retry-basic-retry-open-result"></a>

#### `riwo::websocket::basic_retry_open_result::executor_type` <a name="retry-result-executor-type"></a>

<!-- signature:riwo.websocket.retry-result.executor-type -->

Names the executor template argument.

#### `riwo::websocket::basic_retry_open_result::executor_t` <a name="retry-result-executor-t"></a>

<!-- signature:riwo.websocket.retry-result.executor-t -->

Alias for executor_type.

#### `riwo::websocket::basic_retry_open_result::stream_t` <a name="retry-result-stream-t"></a>

<!-- signature:riwo.websocket.retry-result.stream-t -->

Specializes basic_stream with executor_t.

#### `riwo::websocket::basic_retry_open_result::diagnostics_t` <a name="retry-result-diagnostics-t"></a>

<!-- signature:riwo.websocket.retry-result.diagnostics-t -->

Specializes basic_open_diagnostics with executor_t.

#### `riwo::websocket::basic_retry_open_result::basic_retry_open_result` <a name="retry-result-basic-retry-open-result"></a>

<!-- signature:riwo.websocket.retry-result.basic-retry-open-result -->

Constructs an unopened result stream using exec. The attempt counter starts at zero.

#### `riwo::websocket::basic_retry_open_result::get_executor` <a name="retry-result-get-executor"></a>

<!-- signature:riwo.websocket.retry-result.get-executor -->

Returns the executor of the result's stream.

#### `riwo::websocket::basic_retry_open_result::stream` <a name="retry-result-stream"></a>

<!-- signature:riwo.websocket.retry-result.stream -->

Owns the opened stream on success. Check the completion error before using it.

#### `riwo::websocket::basic_retry_open_result::attempts` <a name="retry-result-attempts"></a>

<!-- signature:riwo.websocket.retry-result.attempts -->

Counts the handshakes started, including a successful final attempt. A failed request factory can leave this at zero.

#### `riwo::websocket::basic_retry_open_result::diagnostics` <a name="retry-result-diagnostics"></a>

<!-- signature:riwo.websocket.retry-result.diagnostics -->

Stores diagnostics from the most recent completed opening attempt.

#### `riwo::websocket::basic_retry_open_result::last_failure` <a name="retry-result-last-failure"></a>

<!-- signature:riwo.websocket.retry-result.last-failure -->

Stores the last failed attempt or associated terminal error. Inspect it even after success if earlier attempts may have failed.

### Free functions and constants <a name="members-retry-websocket"></a>

#### `riwo::websocket::retry_open_result` <a name="retry-result-alias"></a>

<!-- signature:riwo.websocket.retry-result.alias -->

Default-executor specialization of basic_retry_open_result.

### Concept constraints <a name="members-retry-concepts"></a>

#### `riwo::websocket::concepts::retry_open_request_factory` <a name="retry-open-request-factory"></a>

<!-- signature:riwo.websocket.retry-open.request-factory -->

A factory runs with a const reference to the previous failure context and returns connect_request directly or through an awaitable. Its first context is default-initialized.

#### `riwo::websocket::concepts::retry_open_token` <a name="retry-open-token"></a>

<!-- signature:riwo.websocket.retry-open.token -->

Constrains retry_open() to asynchronous completion tokens accepting an error_code and the retry result. Detached tokens, including wrapped detached tokens, are excluded.

## Related pages <a name="related"></a>

- [WebSocket client handshakes and messages](client-api.md)
- [WebSocket stream messages, frames and close](stream-api.md)
- [WebSocket echo example](echo-example.md)
