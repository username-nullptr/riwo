## Declarations <a name="declarations"></a>

Include `<riwo/msgbus/simple.h>` for the process-wide registry and address-based operations.

#### `riwo::msgbus::set_domain` <a name="set-domain"></a>

<!-- signature:riwo.msgbus.set-domain -->

Registers a weak reference under the domain's name, replacing a previous registration for that name. Keep the domain alive and open while using it.

#### `riwo::msgbus::set_domain — overload 2` <a name="set-domain.overload-2"></a>

<!-- signature:riwo.msgbus.set-domain.overload-2 -->

Registers the domain owned by the supplied participant. Keep the participant alive and open while simple operations use its domain.

#### `riwo::msgbus::unset_domain` <a name="unset-domain"></a>

<!-- signature:riwo.msgbus.unset-domain -->

Removes the registration only if it still refers to this exact domain. A later registration under the same name is preserved.

#### `riwo::msgbus::unset_domain — overload 2` <a name="unset-domain.overload-2"></a>

<!-- signature:riwo.msgbus.unset-domain.overload-2 -->

Removes the registration under the supplied name. An empty name selects the current `default_domain()`.

#### `riwo::msgbus::publish` <a name="publish"></a>

<!-- signature:riwo.msgbus.publish -->

Looks up the address domain, then publishes to the address topic with default options. The operation retains ownership of the payload while it sends.

#### `riwo::msgbus::publish — overload 2` <a name="publish.overload-2"></a>

<!-- signature:riwo.msgbus.publish.overload-2 -->

Publishes to the registered address with explicit `publish_options`, such as a deadline. Completion returns the receipt or reports a lookup or send error.

#### `riwo::msgbus::subscribe` <a name="subscribe"></a>

<!-- signature:riwo.msgbus.subscribe -->

Subscribes to all topics on the registered default domain with default queue settings. The default detached token returns the handle before registration finishes.

#### `riwo::msgbus::subscribe — overload 2` <a name="subscribe.overload-2"></a>

<!-- signature:riwo.msgbus.subscribe.overload-2 -->

Subscribes to all topics on the registered default domain with the supplied queue limits and optional callback executor.

#### `riwo::msgbus::subscribe — overload 3` <a name="subscribe.overload-3"></a>

<!-- signature:riwo.msgbus.subscribe.overload-3 -->

Subscribes to the topic in the supplied address with default options. An empty address domain selects the current default domain.

#### `riwo::msgbus::subscribe — overload 4` <a name="subscribe.overload-4"></a>

<!-- signature:riwo.msgbus.subscribe.overload-4 -->

Subscribes by address with explicit queue and executor options. Use the returned handle's `wait_registered()` to observe registration after detached initiation.

## Behavior <a name="behavior"></a>

Open a domain or participant, register it with `set_domain()`, and keep it alive while sending or subscribing by address. Registering another domain under the same name replaces the lookup target. An empty address domain selects `default_domain()`. To subscribe to all topics, omit the address or choose `*` or `#` as the topic when the backend permits wildcards. An address with an explicitly empty topic is invalid.

The default detached subscribe token returns before registration finishes. Wait for `wait_registered()` and retain the subscription for the whole receiving period. When finished, close dependent subscriptions, remove the registration, and close the owner. Removing the registry entry affects future lookups. Domain closure governs the lifetime of existing endpoints.

## Errors and cancellation <a name="errors"></a>

If no live registration matches the address domain, the operation reports `operation_aborted`. A registered domain that has yet to open reports `not_connected`. Send failures can also report an invalid topic, a payload limit, or `timed_out` at the publish deadline. With a detached subscription, call `wait_registered()` to surface lookup or backend registration failures. The returned handle alone does not indicate success.

## See also <a name="related"></a>
[Msgbus overview](../modules/msgbus-index.md), [publish and subscribe tutorial](publish-subscribe.md), [simple API example](simple.md), and [topic-state example](topic-state-example.md).
