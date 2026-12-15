## Declarations <a name="declarations"></a>

Include `<riwo/msgbus/publisher.h>` for publishing and `<riwo/msgbus/subscription.h>` for registration and delivery.

#### `riwo::msgbus::concepts::publish_payload` <a name="concepts.publish-payload"></a>

<!-- signature:riwo.msgbus.concepts.publish-payload -->

Accepts Riwo string-like inputs and values convertible to `std::span<const std::byte>`. The publish operation takes ownership of their bytes before returning.

#### `riwo::msgbus::basic_publisher` <a name="basic-publisher"></a>

<!-- signature:riwo.msgbus.basic-publisher -->

Move-only handle bound to one topic on an open domain. A publisher can send repeated messages with the same delivery policy.

### `riwo::msgbus::basic_publisher` <a name="publisher-subscription-riwo.msgbus.basic-publisher"></a>

#### `riwo::msgbus::basic_publisher::executor_type` <a name="basic-publisher.executor-type"></a>

<!-- signature:riwo.msgbus.basic-publisher.executor-type -->

Names the executor template argument of this publisher and its bound domain.

#### `riwo::msgbus::basic_publisher::executor_t` <a name="basic-publisher.executor-t"></a>

<!-- signature:riwo.msgbus.basic-publisher.executor-t -->

Aliases `executor_type` for the publisher's executor accessor.

#### `riwo::msgbus::basic_publisher::domain_t` <a name="basic-publisher.domain-t"></a>

<!-- signature:riwo.msgbus.basic-publisher.domain-t -->

Names the domain specialization that can own this publisher's topic binding.

#### `riwo::msgbus::basic_publisher::basic_publisher` <a name="basic-publisher.basic-publisher"></a>

<!-- signature:riwo.msgbus.basic-publisher.basic-publisher -->

Creates an unbound publisher. Bind it to an open domain and a topic with `open()`.

#### `riwo::msgbus::basic_publisher::~basic_publisher` <a name="basic-publisher.-basic-publisher"></a>

<!-- signature:riwo.msgbus.basic-publisher.-basic-publisher -->

Requests shutdown of the bound publisher on destruction. Use `close()` to observe completion explicitly.

#### `riwo::msgbus::basic_publisher::basic_publisher — overload 2` <a name="basic-publisher.basic-publisher.overload-2"></a>

<!-- signature:riwo.msgbus.basic-publisher.basic-publisher.overload-2 -->

Transfers the topic binding and pending publish state to the new handle.

#### `riwo::msgbus::basic_publisher::operator =` <a name="basic-publisher.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-publisher.move-assignment -->

Requests shutdown of this publisher's previous binding before taking the source binding.

#### `riwo::msgbus::basic_publisher::open` <a name="basic-publisher.open"></a>

<!-- signature:riwo.msgbus.basic-publisher.open -->

Binds an unused or closed publisher to a topic in the open domain and returns a `sys_expected<void>`. The delivery policy must be supported by the backend.

#### `riwo::msgbus::basic_publisher::close` <a name="basic-publisher.close"></a>

<!-- signature:riwo.msgbus.basic-publisher.close -->

Stops accepting publishes and completes through the token after pending sends have been cancelled and the endpoint has closed.

#### `riwo::msgbus::basic_publisher::shutdown` <a name="basic-publisher.shutdown"></a>

<!-- signature:riwo.msgbus.basic-publisher.shutdown -->

Stops accepting sends and schedules cancellation of pending publishes without waiting for cleanup.

#### `riwo::msgbus::basic_publisher::publish` <a name="basic-publisher.publish"></a>

<!-- signature:riwo.msgbus.basic-publisher.publish -->

Owns the supplied bytes and sends them on the bound topic with default per-message options. The completion value is a `publish_receipt`.

#### `riwo::msgbus::basic_publisher::publish — overload 2` <a name="basic-publisher.publish.overload-2"></a>

<!-- signature:riwo.msgbus.basic-publisher.publish.overload-2 -->

Sends the owned payload with explicit options, such as an absolute `steady_clock` deadline. The publisher's delivery policy still applies.

#### `riwo::msgbus::basic_publisher::get_executor` <a name="basic-publisher.get-executor"></a>

<!-- signature:riwo.msgbus.basic-publisher.get-executor -->

Returns the executor captured from the domain when `open()` bound this publisher. For an unbound publisher using `asio::any_io_executor`, it returns an empty executor.

#### `riwo::msgbus::publisher` <a name="publisher"></a>

<!-- signature:riwo.msgbus.publisher -->

Default `basic_publisher` specialization using `asio::any_io_executor`.

#### `riwo::msgbus::basic_subscription` <a name="basic-subscription"></a>

<!-- signature:riwo.msgbus.basic-subscription -->

Move-only handle for registration and delivery on one topic or a domain-wide wildcard. Keep it alive while receiving messages.

### `riwo::msgbus::basic_subscription` <a name="publisher-subscription-riwo.msgbus.basic-subscription"></a>

#### `riwo::msgbus::basic_subscription::executor_type` <a name="basic-subscription.executor-type"></a>

<!-- signature:riwo.msgbus.basic-subscription.executor-type -->

Names the executor template argument of this subscription and its bound domain.

#### `riwo::msgbus::basic_subscription::executor_t` <a name="basic-subscription.executor-t"></a>

<!-- signature:riwo.msgbus.basic-subscription.executor-t -->

Aliases `executor_type` for the subscription's executor accessor.

#### `riwo::msgbus::basic_subscription::domain_t` <a name="basic-subscription.domain-t"></a>

<!-- signature:riwo.msgbus.basic-subscription.domain-t -->

Names the domain specialization that can register this subscription.

#### `riwo::msgbus::basic_subscription::basic_subscription` <a name="basic-subscription.basic-subscription"></a>

<!-- signature:riwo.msgbus.basic-subscription.basic-subscription -->

Creates an unregistered subscription handle. Call `open()` with an open domain and a message handler to start registration.

#### `riwo::msgbus::basic_subscription::~basic_subscription` <a name="basic-subscription.-basic-subscription"></a>

<!-- signature:riwo.msgbus.basic-subscription.-basic-subscription -->

Cancels the subscription on destruction unless the handle has been detached.

#### `riwo::msgbus::basic_subscription::basic_subscription — overload 2` <a name="basic-subscription.basic-subscription.overload-2"></a>

<!-- signature:riwo.msgbus.basic-subscription.basic-subscription.overload-2 -->

Transfers the registration and the handle's detached state to the destination.

#### `riwo::msgbus::basic_subscription::operator =` <a name="basic-subscription.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-subscription.move-assignment -->

Cancels the destination's previous subscription unless it was detached, then takes the source registration and detach state.

#### `riwo::msgbus::basic_subscription::open` <a name="basic-subscription.open"></a>

<!-- signature:riwo.msgbus.basic-subscription.open -->

Starts registration for the supplied topic with default queue and executor options. With the default detached token, use `wait_registered()` to check the result.

#### `riwo::msgbus::basic_subscription::open — overload 2` <a name="basic-subscription.open.overload-2"></a>

<!-- signature:riwo.msgbus.basic-subscription.open.overload-2 -->

Starts registration with the supplied queue limits and callback executor. The operation owns the converted topic and moved handler. Keep the handle alive until opening completes.

#### `riwo::msgbus::basic_subscription::close` <a name="basic-subscription.close"></a>

<!-- signature:riwo.msgbus.basic-subscription.close -->

Stops delivery and completes after unregistering and waiting for any active callback to finish.

#### `riwo::msgbus::basic_subscription::cancel` <a name="basic-subscription.cancel"></a>

<!-- signature:riwo.msgbus.basic-subscription.cancel -->

Stops delivery and requests asynchronous cleanup without waiting for unregistration or an active callback.

#### `riwo::msgbus::basic_subscription::detach` <a name="basic-subscription.detach"></a>

<!-- signature:riwo.msgbus.basic-subscription.detach -->

Suppresses cancellation by this handle's destructor. Delivery can continue until the subscription is explicitly cancelled or its domain closes.

#### `riwo::msgbus::basic_subscription::wait_registered` <a name="basic-subscription.wait-registered"></a>

<!-- signature:riwo.msgbus.basic-subscription.wait-registered -->

Reports the result of the registration started by `open()`. The result can be queried repeatedly. Calling it before an open creates registration state reports `operation_aborted`.

#### `riwo::msgbus::basic_subscription::dropped_messages` <a name="basic-subscription.dropped-messages"></a>

<!-- signature:riwo.msgbus.basic-subscription.dropped-messages -->

Returns the number of messages this subscription dropped because its queue was full. An unbound handle returns zero.

#### `riwo::msgbus::basic_subscription::get_executor` <a name="basic-subscription.get-executor"></a>

<!-- signature:riwo.msgbus.basic-subscription.get-executor -->

Returns the executor captured from the domain. To run message callbacks elsewhere, set `subscribe_options::executor` when opening.

#### `riwo::msgbus::subscription` <a name="subscription"></a>

<!-- signature:riwo.msgbus.subscription -->

Default `basic_subscription` specialization using `asio::any_io_executor`. This is the handle returned by the simple API.

## Behavior <a name="behavior"></a>

Open a publisher against an active domain or obtain one from `participant::publisher()`. Its delivery policy is set when binding the topic. Each publish owns its payload before returning, including when it uses deferred initiation. Read the receipt's acknowledgment to distinguish acceptance by the backend from enqueuing for subscribers.

Use `wait_registered()` before sending messages that depend on a subscription opened with a detached token. The callback runs on the domain executor by default. `subscribe_options::executor` selects a different executor for delivery, while callbacks for a single subscription remain serialized. Tune `queue_messages` and `queue_bytes` for the consumer and monitor `dropped_messages()`. Use `close()` to wait for unregistration and the active callback to finish.

## Errors and cancellation <a name="errors"></a>

Opening a publisher can fail with `errc::invalid_topic` or `errc::qos_not_supported`. A send can fail with `errc::message_too_large`, `timed_out`, or `operation_aborted`. Subscription registration rejects missing callbacks or zero queue limits with `errc::invalid_configuration`, and a wildcard on a backend that lacks wildcard support reports `operation_not_supported`. The default `use_sync_t` throws `riwo::system_error` for completion errors. An explicit error-code token or an asynchronous token can expose the error to the caller.

## See also <a name="related"></a>
[Msgbus overview](../modules/msgbus-index.md), [publish and subscribe tutorial](publish-subscribe.md), [simple API example](simple.md), and [topic-state example](topic-state-example.md).
