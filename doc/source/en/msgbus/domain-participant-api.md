## Declarations <a name="declarations"></a>

Include `<riwo/msgbus/domain.h>` for domains and process defaults, or `<riwo/msgbus/participant.h>` for endpoint factories.

#### `riwo::msgbus::message_handler_t` <a name="message-handler-t"></a>

<!-- signature:riwo.msgbus.message-handler-t -->

Type-erased handler for one received `message`. Supply a copy-constructible callable. A coroutine handler can suspend delivery of the next message on the same subscription until it completes.

#### `riwo::msgbus::basic_domain` <a name="basic-domain"></a>

<!-- signature:riwo.msgbus.basic-domain -->

Owns the backend and coordinates the lifetime of its bound endpoints. Open the domain before opening a publisher or registering a subscription.

### `riwo::msgbus::basic_domain` <a name="domain-participant-riwo.msgbus.basic-domain"></a>

#### `riwo::msgbus::basic_domain::executor_type` <a name="basic-domain.executor-type"></a>

<!-- signature:riwo.msgbus.basic-domain.executor-type -->

Names the executor template argument. For the default type-erased specialization, the stored executor represents the domain strand.

#### `riwo::msgbus::basic_domain::executor_t` <a name="basic-domain.executor-t"></a>

<!-- signature:riwo.msgbus.basic-domain.executor-t -->

Aliases `executor_type` for the domain's member signatures.

#### `riwo::msgbus::basic_domain::basic_domain` <a name="basic-domain.basic-domain"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain -->

Constructs an unopened named domain on a compatible executor or execution context. Supply `domain_options` to install a diagnostic callback.

#### `riwo::msgbus::basic_domain::basic_domain — overload 2` <a name="basic-domain.basic-domain.overload-2"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-2 -->

Constructs an unopened named domain using the current Riwo I/O executor.

#### `riwo::msgbus::basic_domain::basic_domain — overload 3` <a name="basic-domain.basic-domain.overload-3"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-3 -->

Constructs an unopened domain with the supplied compatible executor and the current `default_domain()` name.

#### `riwo::msgbus::basic_domain::basic_domain — overload 4` <a name="basic-domain.basic-domain.overload-4"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-4 -->

Constructs an unopened domain from the current Riwo I/O executor and the current process default name.

#### `riwo::msgbus::basic_domain::~basic_domain` <a name="basic-domain.-basic-domain"></a>

<!-- signature:riwo.msgbus.basic-domain.-basic-domain -->

Requests shutdown and releases this handle. Use `close()` before destruction when the application needs to observe cleanup completion.

#### `riwo::msgbus::basic_domain::basic_domain — overload 5` <a name="basic-domain.basic-domain.overload-5"></a>

<!-- signature:riwo.msgbus.basic-domain.basic-domain.overload-5 -->

Transfers ownership of the domain state, including its backend and endpoint bindings. A simple API registration follows the moved state.

#### `riwo::msgbus::basic_domain::operator =` <a name="basic-domain.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-domain.move-assignment -->

Requests shutdown of the destination's old state, then transfers the source domain state and returns `*this`.

#### `riwo::msgbus::basic_domain::open` <a name="basic-domain.open"></a>

<!-- signature:riwo.msgbus.basic-domain.open -->

Starts the configured backend and completes with its startup result. Once opening starts, `set_backend()` can no longer replace it.

#### `riwo::msgbus::basic_domain::close` <a name="basic-domain.close"></a>

<!-- signature:riwo.msgbus.basic-domain.close -->

Stops accepting work and completes after cancellation and backend cleanup. The completion error reports a recorded shutdown failure.

#### `riwo::msgbus::basic_domain::shutdown` <a name="basic-domain.shutdown"></a>

<!-- signature:riwo.msgbus.basic-domain.shutdown -->

Stops accepting new operations and schedules cancellation and cleanup without returning a completion result.

#### `riwo::msgbus::basic_domain::set_backend` <a name="basic-domain.set-backend"></a>

<!-- signature:riwo.msgbus.basic-domain.set-backend -->

Transfers ownership of a non-null backend into the domain. Call it before starting `open()`.

#### `riwo::msgbus::basic_domain::endpoint_binding` <a name="basic-domain.endpoint-binding"></a>

<!-- signature:riwo.msgbus.basic-domain.endpoint-binding -->

Captures the domain state and executor for endpoint binding, including opens using deferred initiation.

#### `riwo::msgbus::basic_domain::get_executor` <a name="basic-domain.get-executor"></a>

<!-- signature:riwo.msgbus.basic-domain.get-executor -->

Returns the domain's executor by value. The default type-erased specialization returns the domain strand through that executor.

#### `riwo::msgbus::domain` <a name="domain"></a>

<!-- signature:riwo.msgbus.domain -->

Default `basic_domain` specialization using `asio::any_io_executor`. The simple API registry accepts this specialization.

#### `riwo::msgbus::set_default_domain` <a name="set-default-domain"></a>

<!-- signature:riwo.msgbus.set-default-domain -->

Sets the process default for domain constructors that omit the name and simple addresses with an empty domain. Invalid names throw `riwo::invalid_argument`.

#### `riwo::msgbus::set_default_domain — overload 2` <a name="set-default-domain.overload-2"></a>

<!-- signature:riwo.msgbus.set-default-domain.overload-2 -->

Uses the character as a one-character default domain name and applies the same validation as the string-view overload.

#### `riwo::msgbus::default_domain` <a name="default-domain"></a>

<!-- signature:riwo.msgbus.default-domain -->

Returns a copy of the current process default domain name, initially `default`.

#### `riwo::msgbus::set_default_backend` <a name="set-default-backend"></a>

<!-- signature:riwo.msgbus.set-default-backend -->

Replaces the factory captured by subsequently constructed domains. An empty factory returns `errc::invalid_configuration`.

#### `riwo::msgbus::basic_participant` <a name="basic-participant"></a>

<!-- signature:riwo.msgbus.basic-participant -->

Owns one domain and can open publishers, subscriptions, and topic-state endpoints on that domain.

### `riwo::msgbus::basic_participant` <a name="domain-participant-riwo.msgbus.basic-participant"></a>

#### `riwo::msgbus::basic_participant::executor_type` <a name="basic-participant.executor-type"></a>

<!-- signature:riwo.msgbus.basic-participant.executor-type -->

Names the executor template argument shared by the participant's domain and its endpoint types.

#### `riwo::msgbus::basic_participant::executor_t` <a name="basic-participant.executor-t"></a>

<!-- signature:riwo.msgbus.basic-participant.executor-t -->

Aliases `executor_type` for the participant's public signatures.

#### `riwo::msgbus::basic_participant::domain_t` <a name="basic-participant.domain-t"></a>

<!-- signature:riwo.msgbus.basic-participant.domain-t -->

Names the executor-specific domain owned by this participant.

#### `riwo::msgbus::basic_participant::publisher_t` <a name="basic-participant.publisher-t"></a>

<!-- signature:riwo.msgbus.basic-participant.publisher-t -->

Names the publisher handle returned by `publisher()`.

#### `riwo::msgbus::basic_participant::subscription_t` <a name="basic-participant.subscription-t"></a>

<!-- signature:riwo.msgbus.basic-participant.subscription-t -->

Names the subscription handle created by `subscribe()`.

#### `riwo::msgbus::basic_participant::authority_t` <a name="basic-participant.authority-t"></a>

<!-- signature:riwo.msgbus.basic-participant.authority-t -->

Names the authority handle that owns the authoritative value for a topic-state binding.

#### `riwo::msgbus::basic_participant::replica_t` <a name="basic-participant.replica-t"></a>

<!-- signature:riwo.msgbus.basic-participant.replica-t -->

Names the replica handle that tracks synchronized state for a topic-state binding.

#### `riwo::msgbus::basic_participant::basic_participant` <a name="basic-participant.basic-participant"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant -->

Constructs a participant with an unopened named domain on the supplied executor or execution context.

#### `riwo::msgbus::basic_participant::basic_participant — overload 2` <a name="basic-participant.basic-participant.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-2 -->

Constructs a participant with the supplied domain name and the current Riwo I/O executor.

#### `riwo::msgbus::basic_participant::basic_participant — overload 3` <a name="basic-participant.basic-participant.overload-3"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-3 -->

Constructs a participant with the supplied compatible executor and the current process default domain name.

#### `riwo::msgbus::basic_participant::basic_participant — overload 4` <a name="basic-participant.basic-participant.overload-4"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-4 -->

Constructs a participant using the current Riwo I/O executor and default domain name. Call `open()` before creating endpoints.

#### `riwo::msgbus::basic_participant::~basic_participant` <a name="basic-participant.-basic-participant"></a>

<!-- signature:riwo.msgbus.basic-participant.-basic-participant -->

Destroys the owned domain and requests cleanup of its bound endpoints. Await `close()` first when the application needs the result.

#### `riwo::msgbus::basic_participant::basic_participant — overload 5` <a name="basic-participant.basic-participant.overload-5"></a>

<!-- signature:riwo.msgbus.basic-participant.basic-participant.overload-5 -->

Moves the owned domain into the new participant, preserving the state already used by its endpoints.

#### `riwo::msgbus::basic_participant::operator =` <a name="basic-participant.move-assignment"></a>

<!-- signature:riwo.msgbus.basic-participant.move-assignment -->

Replaces this participant's domain with the source domain and requests shutdown of the replaced state.

#### `riwo::msgbus::basic_participant::open` <a name="basic-participant.open"></a>

<!-- signature:riwo.msgbus.basic-participant.open -->

Opens the owned domain and reports completion through the selected token. Create active endpoints after startup succeeds.

#### `riwo::msgbus::basic_participant::close` <a name="basic-participant.close"></a>

<!-- signature:riwo.msgbus.basic-participant.close -->

Closes the owned domain and completes when backend and endpoint cleanup have finished.

#### `riwo::msgbus::basic_participant::shutdown` <a name="basic-participant.shutdown"></a>

<!-- signature:riwo.msgbus.basic-participant.shutdown -->

Requests shutdown of the owned domain immediately. Use `close()` to observe cleanup completion.

#### `riwo::msgbus::basic_participant::publisher` <a name="basic-participant.publisher"></a>

<!-- signature:riwo.msgbus.basic-participant.publisher -->

Opens a move-only publisher on the supplied topic using this domain's backend. Inspect the `sys_expected` before taking the handle.

#### `riwo::msgbus::basic_participant::subscribe` <a name="basic-participant.subscribe"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe -->

Subscribes to all topics in this domain using default subscription options. The default detached token returns a handle before registration completes.

#### `riwo::msgbus::basic_participant::subscribe — overload 2` <a name="basic-participant.subscribe.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe.overload-2 -->

Subscribes to all topics with explicit queue limits or a callback executor from `options`.

#### `riwo::msgbus::basic_participant::subscribe — overload 3` <a name="basic-participant.subscribe.overload-3"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe.overload-3 -->

Subscribes to the supplied topic using default options. Pass `*` or `#` to request all topics if the backend supports wildcards.

#### `riwo::msgbus::basic_participant::subscribe — overload 4` <a name="basic-participant.subscribe.overload-4"></a>

<!-- signature:riwo.msgbus.basic-participant.subscribe.overload-4 -->

Subscribes to the supplied topic with the chosen queue and callback-executor options. A non-detached token receives the handle after registration succeeds.

#### `riwo::msgbus::basic_participant::authority_state` <a name="basic-participant.authority-state"></a>

<!-- signature:riwo.msgbus.basic-participant.authority-state -->

Opens a topic-state authority using the supplied binding and options. The selected token receives the handle after the open completes successfully.

#### `riwo::msgbus::basic_participant::authority_state — overload 2` <a name="basic-participant.authority-state.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.authority-state.overload-2 -->

Opens an authority with default authority options on the supplied topic-state binding.

#### `riwo::msgbus::basic_participant::replica_state` <a name="basic-participant.replica-state"></a>

<!-- signature:riwo.msgbus.basic-participant.replica-state -->

Opens a replica on the binding using the supplied replica options. The completion result carries the opened handle on success.

#### `riwo::msgbus::basic_participant::replica_state — overload 2` <a name="basic-participant.replica-state.overload-2"></a>

<!-- signature:riwo.msgbus.basic-participant.replica-state.overload-2 -->

Opens a replica using the supplied identifier with the other replica options at their defaults.

#### `riwo::msgbus::basic_participant::set_backend` <a name="basic-participant.set-backend"></a>

<!-- signature:riwo.msgbus.basic-participant.set-backend -->

Installs a replacement backend in the owned domain before `open()` starts and returns its configuration result.

#### `riwo::msgbus::basic_participant::domain` <a name="basic-participant.domain"></a>

<!-- signature:riwo.msgbus.basic-participant.domain -->

Returns a read-only borrowed reference to the owned domain. Use it to bind another endpoint to the same backend and lifetime.

#### `riwo::msgbus::basic_participant::get_executor` <a name="basic-participant.get-executor"></a>

<!-- signature:riwo.msgbus.basic-participant.get-executor -->

Returns the executor of the participant's owned domain.

#### `riwo::msgbus::participant` <a name="participant"></a>

<!-- signature:riwo.msgbus.participant -->

Default `basic_participant` specialization using `asio::any_io_executor`, accepted by the simple API registry.

## Behavior <a name="behavior"></a>

Set the process defaults before constructing domains that rely on them. A domain captures its backend factory at construction and uses the local backend by default. To customize one domain, install a backend with `set_backend()` before `open()`.

Wait for `open()` to succeed before creating endpoints. A participant owns its domain and exposes it through a borrowed `domain()` reference. Use that reference to bind another endpoint to the same backend. Keep the owner and executor alive while operations are pending. During teardown, `close()` completes after cleanup, while `shutdown()` stops new work and schedules cleanup.

## Errors and cancellation <a name="errors"></a>

An invalid name or unusable executor can make domain construction throw `riwo::system_error` with `errc::invalid_configuration`. A factory that throws or returns a null backend during opening reports `errc::backend_unavailable`. Endpoint operations on a domain that has never opened report `not_connected`, and shutdown can make pending operations complete with `operation_aborted`. Use an asynchronous token from inside the domain strand. The synchronous path reports `operation_would_block` there.

## See also <a name="related"></a>
[Msgbus overview](../modules/msgbus-index.md), [publish and subscribe tutorial](publish-subscribe.md), [simple API example](simple.md), and [topic-state example](topic-state-example.md).
