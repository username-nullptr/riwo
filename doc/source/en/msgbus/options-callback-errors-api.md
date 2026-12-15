## Declarations <a name="declarations"></a>

Use these types to set delivery guarantees, size subscription queues, and distinguish operation failures from diagnostics.

#### `riwo::msgbus::concepts::callback_for` <a name="concepts.callback-for"></a>

<!-- signature:riwo.msgbus.concepts.callback-for -->

Constrains a callback to a copy-constructible callable that can be invoked as an lvalue with the supplied argument types. Result compatibility is checked separately by `callback_handler::is_handler_v`.

#### `riwo::msgbus::callback_type` <a name="callback-type"></a>

<!-- signature:riwo.msgbus.callback-type -->

Distinguishes a direct-return callable from one that returns an awaitable. Use `type()` to read the kind stored by a handler.

### `riwo::msgbus::callback_type` <a name="options-callback-errors-riwo.msgbus.callback-type"></a>

#### `riwo::msgbus::callback_type::sync` <a name="callback-type.sync"></a>

<!-- signature:riwo.msgbus.callback-type.sync -->

The stored callable returns directly. For a void signature the handler invokes it inline and returns an empty awaitable.

#### `riwo::msgbus::callback_type::async` <a name="callback-type.async"></a>

<!-- signature:riwo.msgbus.callback-type.async -->

The stored callable returns an awaitable. Run the resulting awaitable on the appropriate executor and keep the handler alive until it completes.

#### `riwo::msgbus::callback_handler` <a name="callback-handler"></a>

<!-- signature:riwo.msgbus.callback-handler -->

Declares the callback wrapper. Use `callback_handler<Result(Args...)>` for an explicit function signature or `callback_handler<Args...>` for the void shorthand.

#### `riwo::msgbus::callback_handler` (function-signature specialization) <a name="callback-handler.overload-2"></a>

<!-- signature:riwo.msgbus.callback-handler.overload-2 -->

Owns a synchronous or awaitable-returning callable for an explicit function signature. Value arguments used by an awaitable live in the coroutine frame. Keep the wrapper and any state it borrows alive through completion.

#### `riwo::msgbus::callback_handler<Result(Args...)>::sync_t` <a name="callback-handler-result-args-variadic-.sync-t"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.sync-t -->

Type-erases a callable taking `Args...` and returning `Result` directly.

#### `riwo::msgbus::callback_handler<Result(Args...)>::async_t` <a name="callback-handler-result-args-variadic-.async-t"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.async-t -->

Type-erases a callable taking `Args...` and returning `awaitable<Result>`.

#### `riwo::msgbus::callback_handler<Result(Args...)>::call_arg_t` <a name="callback-handler-result-args-variadic-.call-arg-t"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.call-arg-t -->

Invocation accepts value parameters by const reference when `Result` is void. Other signatures retain the argument type. Reference arguments still refer to caller-owned state.

#### `riwo::msgbus::callback_handler<Result(Args...)>::is_handler_v` <a name="callback-handler-result-args-variadic-.is-handler-v"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.is-handler-v -->

Tests whether the argument is a copyable callable accepted by this signature. For non-void results, the direct return value or awaited value must be convertible to `Result`. The wrapper's own type is excluded from its converting constructor.

#### `riwo::msgbus::callback_handler<Result(Args...)>::callback_handler` <a name="callback-handler-result-args-variadic-.callback-handler"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.callback-handler -->

Creates an empty wrapper. Check `operator bool()` before invoking it.

#### `riwo::msgbus::callback_handler<Result(Args...)>::callback_handler` (null constructor) <a name="callback-handler-result-args-variadic-.callback-handler.overload-2"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.callback-handler.overload-2 -->

Constructs an empty wrapper from `nullptr` without throwing.

#### `riwo::msgbus::callback_handler<Result(Args...)>::callback_handler` (construct from callable) <a name="callback-handler-result-args-variadic-.callback-handler.overload-3"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.callback-handler.overload-3 -->

Stores the supplied callable by copying or moving it. Chooses the async alternative when the callable returns an awaitable. Passing an empty `std::function` leaves the wrapper empty.

#### `riwo::msgbus::callback_handler<Result(Args...)>::operator()` <a name="callback-handler-result-args-variadic-.call-operator"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.call-operator -->

Invokes the stored callable. For a non-void signature, await the returned `awaitable<Result>` even for a synchronous callable. A synchronous void callable runs immediately and returns an empty awaitable. Check that the wrapper is nonempty before calling.

#### `riwo::msgbus::callback_handler<Result(Args...)>::operator bool` <a name="callback-handler-result-args-variadic-.bool-conversion"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.bool-conversion -->

Returns true when either stored callable alternative contains a target.

#### `riwo::msgbus::callback_handler<Result(Args...)>::type` <a name="callback-handler-result-args-variadic-.type"></a>

<!-- signature:riwo.msgbus.callback-handler-result-args-variadic-.type -->

Returns `async` for the awaitable-returning alternative, otherwise `sync`. An empty wrapper also reports `sync`. Use the Boolean conversion to check whether it can be invoked.

#### `riwo::msgbus::callback_handler` (void shorthand) <a name="callback-handler.overload-3"></a>

<!-- signature:riwo.msgbus.callback-handler.overload-3 -->

Shorthand for `callback_handler<void(Args...)>`. Inherits the invocation, state and kind queries from that wrapper.

### `riwo::msgbus::callback_handler` <a name="options-callback-errors-riwo.msgbus.callback-handler"></a>

#### `riwo::msgbus::callback_handler::is_handler_v` <a name="callback-handler.is-handler-v"></a>

<!-- signature:riwo.msgbus.callback-handler.is-handler-v -->

Uses the void-signature wrapper's constraint to test callback compatibility. Excludes the shorthand wrapper itself so ordinary copy or move operations can be used.

#### `riwo::msgbus::callback_handler::callback_handler` <a name="callback-handler.callback-handler"></a>

<!-- signature:riwo.msgbus.callback-handler.callback-handler -->

Default-constructs the void-signature wrapper with no callable.

#### `riwo::msgbus::callback_handler::callback_handler` (null constructor) <a name="callback-handler.callback-handler.overload-2"></a>

<!-- signature:riwo.msgbus.callback-handler.callback-handler.overload-2 -->

Forwards `nullptr` to the void-signature wrapper to create an empty handler.

#### `riwo::msgbus::callback_handler::callback_handler` (construct from callable) <a name="callback-handler.callback-handler.overload-3"></a>

<!-- signature:riwo.msgbus.callback-handler.callback-handler.overload-3 -->

Forwards a compatible callable to the void-signature wrapper for storage. It can return directly or return an awaitable, and its result is discarded.

#### `riwo::msgbus::errc` <a name="errc"></a>

<!-- signature:riwo.msgbus.errc -->

Identifies Msgbus-specific errors from endpoint setup, delivery, backend diagnostics and topic-state operations. Compare the operation's error code against these values in the Msgbus category.

### `riwo::msgbus::errc` <a name="options-callback-errors-riwo.msgbus.errc"></a>

#### `riwo::msgbus::errc::invalid_configuration` <a name="errc.invalid-configuration"></a>

<!-- signature:riwo.msgbus.errc.invalid-configuration -->

An option or endpoint configuration is invalid, such as a zero subscription queue limit, an unrecognized delivery mode, or an attempt to replace a backend after the domain is frozen.

#### `riwo::msgbus::errc::invalid_topic` <a name="errc.invalid-topic"></a>

<!-- signature:riwo.msgbus.errc.invalid-topic -->

Publisher creation or subscription registration rejected the topic name. A normal topic uses slash-separated nonempty components and has no leading or trailing slash.

#### `riwo::msgbus::errc::message_too_large` <a name="errc.message-too-large"></a>

<!-- signature:riwo.msgbus.errc.message-too-large -->

The payload exceeds the backend's advertised byte limit. The domain can reject the message before handing it to the backend.

#### `riwo::msgbus::errc::qos_not_supported` <a name="errc.qos-not-supported"></a>

<!-- signature:riwo.msgbus.errc.qos-not-supported -->

The selected backend does not advertise the requested delivery reliability. Choose `best_effort` or a backend that supports reliable delivery.

#### `riwo::msgbus::errc::queue_full` <a name="errc.queue-full"></a>

<!-- signature:riwo.msgbus.errc.queue-full -->

A backend queue or subscription queue could not admit the message. A full local queue can cause a reliable publish to fail, or a best-effort delivery to be dropped and reported as a diagnostic.

#### `riwo::msgbus::errc::no_subscribers` <a name="errc.no-subscribers"></a>

<!-- signature:riwo.msgbus.errc.no-subscribers -->

A local reliable publication found no matching subscription that was accepting messages.

#### `riwo::msgbus::errc::backend_unavailable` <a name="errc.backend-unavailable"></a>

<!-- signature:riwo.msgbus.errc.backend-unavailable -->

The domain could not obtain a backend during startup, such as when the configured factory returns null or throws.

#### `riwo::msgbus::errc::invalid_message` <a name="errc.invalid-message"></a>

<!-- signature:riwo.msgbus.errc.invalid-message -->

A backend rejected incoming message structure or addressing, for example when the decoded topic did not meet its validation rules.

#### `riwo::msgbus::errc::callback_failed` <a name="errc.callback-failed"></a>

<!-- signature:riwo.msgbus.errc.callback-failed -->

A user callback threw or completed its awaitable with an exception. Subscription delivery reports a diagnostic, and topic-state operations can report it as an operation error.

#### `riwo::msgbus::errc::rate_limited` <a name="errc.rate-limited"></a>

<!-- signature:riwo.msgbus.errc.rate-limited -->

The UDP receive path exceeded its configured rate for a sender and reported a rate-limit diagnostic.

#### `riwo::msgbus::errc::reassembly_limit` <a name="errc.reassembly-limit"></a>

<!-- signature:riwo.msgbus.errc.reassembly-limit -->

The UDP receiver could not reserve more capacity to reassemble an incomplete message from fragments.

#### `riwo::msgbus::errc::state_no_draft` <a name="errc.state-no-draft"></a>

<!-- signature:riwo.msgbus.errc.state-no-draft -->

A replica tried to commit before creating a local topic-state draft.

#### `riwo::msgbus::errc::state_needs_rebase` <a name="errc.state-needs-rebase"></a>

<!-- signature:riwo.msgbus.errc.state-needs-rebase -->

The draft has no explicit base version or requires review against a new base. Rebase it before retrying the commit.

#### `riwo::msgbus::errc::state_commit_in_progress` <a name="errc.state-commit-in-progress"></a>

<!-- signature:riwo.msgbus.errc.state-commit-in-progress -->

The replica already has a pending topic-state commit. Resolve that commit before opening another.

#### `riwo::msgbus::errc::state_no_pending_commit` <a name="errc.state-no-pending-commit"></a>

<!-- signature:riwo.msgbus.errc.state-no-pending-commit -->

A request to resolve the previous commit found no pending commit record.

#### `riwo::msgbus::errc::state_generation_mismatch` <a name="errc.state-generation-mismatch"></a>

<!-- signature:riwo.msgbus.errc.state-generation-mismatch -->

The authority generation differs from the one expected by the operation. Refresh the replica before using generation-specific state.

#### `riwo::msgbus::errc::state_superseded` <a name="errc.state-superseded"></a>

<!-- signature:riwo.msgbus.errc.state-superseded -->

The version being observed was replaced by a newer confirmed revision before the requested apply state was reached.

#### `riwo::msgbus::errc::state_apply_failed` <a name="errc.state-apply-failed"></a>

<!-- signature:riwo.msgbus.errc.state-apply-failed -->

The requested topic-state revision reached a failed device apply status. Inspect the returned state snapshot for the failure state.

#### `riwo::msgbus::errc::state_version_unavailable` <a name="errc.state-version-unavailable"></a>

<!-- signature:riwo.msgbus.errc.state-version-unavailable -->

The requested authority version is no longer active, or the replica has exhausted its commit sequence numbers.

#### `riwo::msgbus::errc::state_storage_failed` <a name="errc.state-storage-failed"></a>

<!-- signature:riwo.msgbus.errc.state-storage-failed -->

Loading or saving the topic-state record failed. The stored state can require recovery before further operations succeed.

#### `riwo::msgbus::errc::state_protocol_error` <a name="errc.state-protocol-error"></a>

<!-- signature:riwo.msgbus.errc.state-protocol-error -->

A topic-state wire record or restored record did not match the expected protocol format or binding.

#### `riwo::msgbus::error_category` <a name="error-category"></a>

<!-- signature:riwo.msgbus.error-category -->

Returns the process-wide Msgbus error category.

#### `riwo::msgbus::make_error_code` <a name="make-error-code"></a>

<!-- signature:riwo.msgbus.make-error-code -->

Converts the enumerator to the Msgbus error category so callers can use ordinary error-code comparisons.

#### `std::is_error_code_enum` (std::is_error_code_enum) <a name="std.is-error-code-enum"></a>

<!-- signature:riwo.msgbus.std.is-error-code-enum -->

Marks `riwo::msgbus::errc` as an error-code enum for standard-library conversions through `make_error_code`.

#### `boost::system::is_error_code_enum` (boost::system::is_error_code_enum) <a name="boost.system.is-error-code-enum"></a>

<!-- signature:riwo.msgbus.boost.system.is-error-code-enum -->

Provides the corresponding implicit error-code conversion when Riwo is built with Boost.Asio and uses Boost.System errors.

#### `riwo::msgbus::reliability` <a name="reliability"></a>

<!-- signature:riwo.msgbus.reliability -->

Selects the delivery policy for one publisher. Check the backend's `reliable_delivery` capability before requesting `reliable`.

### `riwo::msgbus::reliability` <a name="options-callback-errors-riwo.msgbus.reliability"></a>

#### `riwo::msgbus::reliability::best_effort` <a name="reliability.best-effort"></a>

<!-- signature:riwo.msgbus.reliability.best-effort -->

Default mode. The backend can accept a publish without confirming a matching subscriber, and a full subscription queue can drop a delivery.

#### `riwo::msgbus::reliability::reliable` <a name="reliability.reliable"></a>

<!-- signature:riwo.msgbus.reliability.reliable -->

Requests the backend's reliable delivery contract. The local backend reserves space on matching queues before enqueueing and reports `subscribers_enqueued` on success. It does not wait for callbacks to finish.

#### `riwo::msgbus::diagnostic_event` <a name="diagnostic-event"></a>

<!-- signature:riwo.msgbus.diagnostic-event -->

Carries the error code and an optional address and message ID. Treat the optional fields independently: a backend or domain failure can occur outside an individual message delivery.

#### `riwo::msgbus::backend_factory` <a name="backend-factory"></a>

<!-- signature:riwo.msgbus.backend-factory -->

Copyable factory invoked when opening a domain that does not yet own a backend. Return a new `std::unique_ptr<backend>`. A null result or a thrown exception becomes `backend_unavailable`.

#### `riwo::msgbus::domain_options` <a name="domain-options"></a>

<!-- signature:riwo.msgbus.domain-options -->

Sets the optional diagnostic handler for the domain. Msgbus posts events onto the domain's serialized executor, so keep the handler short and move lengthy work to another executor if needed.

#### `riwo::msgbus::publisher_options` <a name="publisher-options"></a>

<!-- signature:riwo.msgbus.publisher-options -->

Sets the publisher's delivery policy when it is created. The default is `reliability::best_effort`. Publisher creation rejects unsupported reliable delivery.

#### `riwo::msgbus::publish_options` <a name="publish-options"></a>

<!-- signature:riwo.msgbus.publish-options -->

Sets an optional absolute `steady_clock` deadline for one publish. If no deadline is supplied, reliable publication uses five seconds from submission.

#### `riwo::msgbus::subscribe_options` <a name="subscribe-options"></a>

<!-- signature:riwo.msgbus.subscribe-options -->

Selects the callback executor and per-subscription limits. Defaults are the domain's serialized executor, 256 queued messages and 4 MiB of queued payload. Registration requires positive queue limits.

## Behavior <a name="behavior"></a>

Set the delivery policy when creating the publisher and the deadline when submitting each message. Check the returned receipt’s acknowledgment before deciding what the backend has confirmed. On the receiving side, pick a callback executor and size the subscription queue independently of the domain’s serialized backend operations.

A subscription keeps a message alive until its asynchronous callback completes. If a callback hands borrowed message data to another task, copy it before the callback finishes. Use the domain’s diagnostic handler to observe dropped best-effort deliveries, backend errors and callback failures.

## Errors and cancellation <a name="errors"></a>

Publisher creation can return `qos_not_supported` when the backend cannot provide the requested reliability. Publication can fail before producing a valid receipt if its deadline expires, the payload exceeds the backend’s limit, or a reliable local delivery cannot enqueue. Inspect diagnostics for dropped best-effort deliveries and exceptions in subscription callbacks. An endpoint or domain that is closing can complete pending operations with `asio::error::operation_aborted`.

## See also <a name="related"></a>
[Msgbus overview](../modules/msgbus-index.md), [publish and subscribe tutorial](publish-subscribe.md), [simple API example](simple.md), and [topic-state example](topic-state-example.md).
