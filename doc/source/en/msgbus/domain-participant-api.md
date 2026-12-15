## Declarations {#declarations}

Include `<riwo/msgbus/domain.h>` for domains and process defaults, or `<riwo/msgbus/participant.h>` for endpoint factories.

#### `riwo::msgbus::message_handler_t` {#message-handler-t}

{{signature:riwo.msgbus.message-handler-t}}

Type-erased handler for one received `message`. Supply a copy-constructible callable. A coroutine handler can suspend delivery of the next message on the same subscription until it completes.

#### `riwo::msgbus::basic_domain` {#basic-domain}

{{signature:riwo.msgbus.basic-domain}}

Owns the backend and coordinates the lifetime of its bound endpoints. Open the domain before opening a publisher or registering a subscription.

### `riwo::msgbus::basic_domain` {#domain-participant-riwo.msgbus.basic-domain}

#### `riwo::msgbus::basic_domain::executor_type` {#basic-domain.executor-type}

{{signature:riwo.msgbus.basic-domain.executor-type}}

Names the executor template argument. For the default type-erased specialization, the stored executor represents the domain strand.

#### `riwo::msgbus::basic_domain::executor_t` {#basic-domain.executor-t}

{{signature:riwo.msgbus.basic-domain.executor-t}}

Aliases `executor_type` for the domain's member signatures.

#### `riwo::msgbus::basic_domain::basic_domain` {#basic-domain.basic-domain}

{{signature:riwo.msgbus.basic-domain.basic-domain}}

Constructs an unopened named domain on a compatible executor or execution context. Supply `domain_options` to install a diagnostic callback.

#### `riwo::msgbus::basic_domain::basic_domain — overload 2` {#basic-domain.basic-domain.overload-2}

{{signature:riwo.msgbus.basic-domain.basic-domain.overload-2}}

Constructs an unopened named domain using the current Riwo I/O executor.

#### `riwo::msgbus::basic_domain::basic_domain — overload 3` {#basic-domain.basic-domain.overload-3}

{{signature:riwo.msgbus.basic-domain.basic-domain.overload-3}}

Constructs an unopened domain with the supplied compatible executor and the current `default_domain()` name.

#### `riwo::msgbus::basic_domain::basic_domain — overload 4` {#basic-domain.basic-domain.overload-4}

{{signature:riwo.msgbus.basic-domain.basic-domain.overload-4}}

Constructs an unopened domain from the current Riwo I/O executor and the current process default name.

#### `riwo::msgbus::basic_domain::~basic_domain` {#basic-domain.-basic-domain}

{{signature:riwo.msgbus.basic-domain.-basic-domain}}

Requests shutdown and releases this handle. Use `close()` before destruction when the application needs to observe cleanup completion.

#### `riwo::msgbus::basic_domain::basic_domain — overload 5` {#basic-domain.basic-domain.overload-5}

{{signature:riwo.msgbus.basic-domain.basic-domain.overload-5}}

Transfers ownership of the domain state, including its backend and endpoint bindings. A simple API registration follows the moved state.

#### `riwo::msgbus::basic_domain::operator =` {#basic-domain.move-assignment}

{{signature:riwo.msgbus.basic-domain.move-assignment}}

Requests shutdown of the destination's old state, then transfers the source domain state and returns `*this`.

#### `riwo::msgbus::basic_domain::open` {#basic-domain.open}

{{signature:riwo.msgbus.basic-domain.open}}

Starts the configured backend and completes with its startup result. Once opening starts, `set_backend()` can no longer replace it.

#### `riwo::msgbus::basic_domain::close` {#basic-domain.close}

{{signature:riwo.msgbus.basic-domain.close}}

Stops accepting work and completes after cancellation and backend cleanup. The completion error reports a recorded shutdown failure.

#### `riwo::msgbus::basic_domain::shutdown` {#basic-domain.shutdown}

{{signature:riwo.msgbus.basic-domain.shutdown}}

Stops accepting new operations and schedules cancellation and cleanup without returning a completion result.

#### `riwo::msgbus::basic_domain::set_backend` {#basic-domain.set-backend}

{{signature:riwo.msgbus.basic-domain.set-backend}}

Transfers ownership of a non-null backend into the domain. Call it before starting `open()`.

#### `riwo::msgbus::basic_domain::endpoint_binding` {#basic-domain.endpoint-binding}

{{signature:riwo.msgbus.basic-domain.endpoint-binding}}

Captures the domain state and executor for endpoint binding, including opens using deferred initiation.

#### `riwo::msgbus::basic_domain::get_executor` {#basic-domain.get-executor}

{{signature:riwo.msgbus.basic-domain.get-executor}}

Returns the domain's executor by value. The default type-erased specialization returns the domain strand through that executor.

#### `riwo::msgbus::domain` {#domain}

{{signature:riwo.msgbus.domain}}

Default `basic_domain` specialization using `asio::any_io_executor`. The simple API registry accepts this specialization.

#### `riwo::msgbus::set_default_domain` {#set-default-domain}

{{signature:riwo.msgbus.set-default-domain}}

Sets the process default for domain constructors that omit the name and simple addresses with an empty domain. Invalid names throw `riwo::invalid_argument`.

#### `riwo::msgbus::set_default_domain — overload 2` {#set-default-domain.overload-2}

{{signature:riwo.msgbus.set-default-domain.overload-2}}

Uses the character as a one-character default domain name and applies the same validation as the string-view overload.

#### `riwo::msgbus::default_domain` {#default-domain}

{{signature:riwo.msgbus.default-domain}}

Returns a copy of the current process default domain name, initially `default`.

#### `riwo::msgbus::set_default_backend` {#set-default-backend}

{{signature:riwo.msgbus.set-default-backend}}

Replaces the factory captured by subsequently constructed domains. An empty factory returns `errc::invalid_configuration`.

#### `riwo::msgbus::basic_participant` {#basic-participant}

{{signature:riwo.msgbus.basic-participant}}

Owns one domain and can open publishers, subscriptions, and topic-state endpoints on that domain.

### `riwo::msgbus::basic_participant` {#domain-participant-riwo.msgbus.basic-participant}

#### `riwo::msgbus::basic_participant::executor_type` {#basic-participant.executor-type}

{{signature:riwo.msgbus.basic-participant.executor-type}}

Names the executor template argument shared by the participant's domain and its endpoint types.

#### `riwo::msgbus::basic_participant::executor_t` {#basic-participant.executor-t}

{{signature:riwo.msgbus.basic-participant.executor-t}}

Aliases `executor_type` for the participant's public signatures.

#### `riwo::msgbus::basic_participant::domain_t` {#basic-participant.domain-t}

{{signature:riwo.msgbus.basic-participant.domain-t}}

Names the executor-specific domain owned by this participant.

#### `riwo::msgbus::basic_participant::publisher_t` {#basic-participant.publisher-t}

{{signature:riwo.msgbus.basic-participant.publisher-t}}

Names the publisher handle returned by `publisher()`.

#### `riwo::msgbus::basic_participant::subscription_t` {#basic-participant.subscription-t}

{{signature:riwo.msgbus.basic-participant.subscription-t}}

Names the subscription handle created by `subscribe()`.

#### `riwo::msgbus::basic_participant::authority_t` {#basic-participant.authority-t}

{{signature:riwo.msgbus.basic-participant.authority-t}}

Names the authority handle that owns the authoritative value for a topic-state binding.

#### `riwo::msgbus::basic_participant::replica_t` {#basic-participant.replica-t}

{{signature:riwo.msgbus.basic-participant.replica-t}}

Names the replica handle that tracks synchronized state for a topic-state binding.

#### `riwo::msgbus::basic_participant::basic_participant` {#basic-participant.basic-participant}

{{signature:riwo.msgbus.basic-participant.basic-participant}}

Constructs a participant with an unopened named domain on the supplied executor or execution context.

#### `riwo::msgbus::basic_participant::basic_participant — overload 2` {#basic-participant.basic-participant.overload-2}

{{signature:riwo.msgbus.basic-participant.basic-participant.overload-2}}

Constructs a participant with the supplied domain name and the current Riwo I/O executor.

#### `riwo::msgbus::basic_participant::basic_participant — overload 3` {#basic-participant.basic-participant.overload-3}

{{signature:riwo.msgbus.basic-participant.basic-participant.overload-3}}

Constructs a participant with the supplied compatible executor and the current process default domain name.

#### `riwo::msgbus::basic_participant::basic_participant — overload 4` {#basic-participant.basic-participant.overload-4}

{{signature:riwo.msgbus.basic-participant.basic-participant.overload-4}}

Constructs a participant using the current Riwo I/O executor and default domain name. Call `open()` before creating endpoints.

#### `riwo::msgbus::basic_participant::~basic_participant` {#basic-participant.-basic-participant}

{{signature:riwo.msgbus.basic-participant.-basic-participant}}

Destroys the owned domain and requests cleanup of its bound endpoints. Await `close()` first when the application needs the result.

#### `riwo::msgbus::basic_participant::basic_participant — overload 5` {#basic-participant.basic-participant.overload-5}

{{signature:riwo.msgbus.basic-participant.basic-participant.overload-5}}

Moves the owned domain into the new participant, preserving the state already used by its endpoints.

#### `riwo::msgbus::basic_participant::operator =` {#basic-participant.move-assignment}

{{signature:riwo.msgbus.basic-participant.move-assignment}}

Replaces this participant's domain with the source domain and requests shutdown of the replaced state.

#### `riwo::msgbus::basic_participant::open` {#basic-participant.open}

{{signature:riwo.msgbus.basic-participant.open}}

Opens the owned domain and reports completion through the selected token. Create active endpoints after startup succeeds.

#### `riwo::msgbus::basic_participant::close` {#basic-participant.close}

{{signature:riwo.msgbus.basic-participant.close}}

Closes the owned domain and completes when backend and endpoint cleanup have finished.

#### `riwo::msgbus::basic_participant::shutdown` {#basic-participant.shutdown}

{{signature:riwo.msgbus.basic-participant.shutdown}}

Requests shutdown of the owned domain immediately. Use `close()` to observe cleanup completion.

#### `riwo::msgbus::basic_participant::publisher` {#basic-participant.publisher}

{{signature:riwo.msgbus.basic-participant.publisher}}

Opens a move-only publisher on the supplied topic using this domain's backend. Inspect the `sys_expected` before taking the handle.

#### `riwo::msgbus::basic_participant::subscribe` {#basic-participant.subscribe}

{{signature:riwo.msgbus.basic-participant.subscribe}}

Subscribes to all topics in this domain using default subscription options. The default detached token returns a handle before registration completes.

#### `riwo::msgbus::basic_participant::subscribe — overload 2` {#basic-participant.subscribe.overload-2}

{{signature:riwo.msgbus.basic-participant.subscribe.overload-2}}

Subscribes to all topics with explicit queue limits or a callback executor from `options`.

#### `riwo::msgbus::basic_participant::subscribe — overload 3` {#basic-participant.subscribe.overload-3}

{{signature:riwo.msgbus.basic-participant.subscribe.overload-3}}

Subscribes to the supplied topic using default options. Pass `*` or `#` to request all topics if the backend supports wildcards.

#### `riwo::msgbus::basic_participant::subscribe — overload 4` {#basic-participant.subscribe.overload-4}

{{signature:riwo.msgbus.basic-participant.subscribe.overload-4}}

Subscribes to the supplied topic with the chosen queue and callback-executor options. A non-detached token receives the handle after registration succeeds.

#### `riwo::msgbus::basic_participant::authority_state` {#basic-participant.authority-state}

{{signature:riwo.msgbus.basic-participant.authority-state}}

Opens a topic-state authority using the supplied binding and options. The selected token receives the handle after the open completes successfully.

#### `riwo::msgbus::basic_participant::authority_state — overload 2` {#basic-participant.authority-state.overload-2}

{{signature:riwo.msgbus.basic-participant.authority-state.overload-2}}

Opens an authority with default authority options on the supplied topic-state binding.

#### `riwo::msgbus::basic_participant::replica_state` {#basic-participant.replica-state}

{{signature:riwo.msgbus.basic-participant.replica-state}}

Opens a replica on the binding using the supplied replica options. The completion result carries the opened handle on success.

#### `riwo::msgbus::basic_participant::replica_state — overload 2` {#basic-participant.replica-state.overload-2}

{{signature:riwo.msgbus.basic-participant.replica-state.overload-2}}

Opens a replica using the supplied identifier with the other replica options at their defaults.

#### `riwo::msgbus::basic_participant::set_backend` {#basic-participant.set-backend}

{{signature:riwo.msgbus.basic-participant.set-backend}}

Installs a replacement backend in the owned domain before `open()` starts and returns its configuration result.

#### `riwo::msgbus::basic_participant::domain` {#basic-participant.domain}

{{signature:riwo.msgbus.basic-participant.domain}}

Returns a read-only borrowed reference to the owned domain. Use it to bind another endpoint to the same backend and lifetime.

#### `riwo::msgbus::basic_participant::get_executor` {#basic-participant.get-executor}

{{signature:riwo.msgbus.basic-participant.get-executor}}

Returns the executor of the participant's owned domain.

#### `riwo::msgbus::participant` {#participant}

{{signature:riwo.msgbus.participant}}

Default `basic_participant` specialization using `asio::any_io_executor`, accepted by the simple API registry.

## Behavior {#behavior}

Set the process defaults before constructing domains that rely on them. A domain captures its backend factory at construction and uses the local backend by default. To customize one domain, install a backend with `set_backend()` before `open()`.

Wait for `open()` to succeed before creating endpoints. A participant owns its domain and exposes it through a borrowed `domain()` reference. Use that reference to bind another endpoint to the same backend. Keep the owner and executor alive while operations are pending. During teardown, `close()` completes after cleanup, while `shutdown()` stops new work and schedules cleanup.

## Errors and cancellation {#errors}

An invalid name or unusable executor can make domain construction throw `riwo::system_error` with `errc::invalid_configuration`. A factory that throws or returns a null backend during opening reports `errc::backend_unavailable`. Endpoint operations on a domain that has never opened report `not_connected`, and shutdown can make pending operations complete with `operation_aborted`. Use an asynchronous token from inside the domain strand. The synchronous path reports `operation_would_block` there.

## See also {#related}
[Msgbus overview]({{page:module.msgbus}}), [publish and subscribe tutorial]({{page:msgbus.publish-subscribe}}), [simple API example]({{page:msgbus.simple}}), and [topic-state example]({{page:msgbus.topic-state}}).
