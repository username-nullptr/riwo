Msgbus provides topic-based message delivery and replicated topic state across local participants and supported backends.

## Overview {#overview}

Msgbus depends on [Core]({{page:module.core}}) and is opt-in through `RIWO_BUILD_MSGBUS=ON`. The component is `msgbus`, the exported target is `Riwo::msgbus`, and the aggregate header is `<riwo/msgbus.h>`. The implementation provides local and UDP backends. D-Bus integration is optional and detected automatically on supported Unix systems when the development package is available.

## Using Msgbus {#behavior}

The `simple` example registers domains and participants and demonstrates publication and subscription. `local` composes cooperating modules on an in-process bus. `backends` demonstrates telemetry and gateway behavior with local or UDP delivery. `topic_state` demonstrates authoritative state, independent replicas, conflicting edits, rebasing, and late joins. Browse the [Msgbus example sources]({{repo:examples/msgbus/}}) and configure backend support through the [CMake options reference]({{page:cmake.options}}).

Choose a backend based on process boundaries and deployment requirements. UDP examples use IPv4 multicast and require multicast loopback or network support. D-Bus requires a supported Unix platform, pkg-config, and D-Bus 1.10 or newer when explicitly enabled. Message ordering, delivery guarantees, object lifetimes, and topic-state conflict rules must be checked in the specific API contract. Browse {{page:api.msgbus.messaging}} for declarations and usage. Browse {{page:api.index.msgbus}} for public symbols and their reference pages.

The [simple example walkthrough]({{page:msgbus.simple}}) covers the local publish/subscribe pair. The [example catalog]({{page:examples.catalog}}) links all Msgbus targets and their sources.

## Related pages {#related}

- {{page:module.core}} describes the execution facilities used by Msgbus.
- {{page:getting-started.build-install}} explains the general build and install workflow.
- {{page:cmake.options}} records the Msgbus switch and D-Bus detection behavior.
