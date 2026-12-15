Msgbus provides topic-based message delivery and replicated topic state across local participants and supported backends.

## Overview <a name="overview"></a>

Msgbus depends on [Core](core-index.md) and is opt-in through `RIWO_BUILD_MSGBUS=ON`. The component is `msgbus`, the exported target is `Riwo::msgbus`, and the aggregate header is `<riwo/msgbus.h>`. The implementation provides local and UDP backends. D-Bus integration is optional and detected automatically on supported Unix systems when the development package is available.

## Using Msgbus <a name="behavior"></a>

The `simple` example registers domains and participants and demonstrates publication and subscription. `local` composes cooperating modules on an in-process bus. `backends` demonstrates telemetry and gateway behavior with local or UDP delivery. `topic_state` demonstrates authoritative state, independent replicas, conflicting edits, rebasing, and late joins. Browse the [Msgbus example sources](../../../../examples/msgbus/) and configure backend support through the [CMake options reference](../cmake/options-reference.md).

Choose a backend based on process boundaries and deployment requirements. UDP examples use IPv4 multicast and require multicast loopback or network support. D-Bus requires a supported Unix platform, pkg-config, and D-Bus 1.10 or newer when explicitly enabled. Message ordering, delivery guarantees, object lifetimes, and topic-state conflict rules must be checked in the specific API contract. Browse [Message values and publish receipts](../msgbus/messaging-api.md) for declarations and usage. Browse [Msgbus API index](../reference/api-index-msgbus.md) for public symbols and their reference pages.

The [simple example walkthrough](../msgbus/simple.md) covers the local publish/subscribe pair. The [example catalog](../examples/catalog.md) links all Msgbus targets and their sources.

## Related pages <a name="related"></a>

- [Core Module](core-index.md) describes the execution facilities used by Msgbus.
- [Build and install Riwo](../getting-started/build-install.md) explains the general build and install workflow.
- [CMake options and components](../cmake/options-reference.md) records the Msgbus switch and D-Bus detection behavior.
