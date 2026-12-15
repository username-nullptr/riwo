The System module provides operating-system-facing services for paths, environment data, temporary resources, processes, file locks, directory notifications, and dynamic libraries.

## Overview {#overview}

System depends on [Core]({{page:module.core}}) and is enabled by default with `RIWO_BUILD_SYSTEM=ON`. Its component is `system`, its exported target is `Riwo::system`, and its aggregate header is `<riwo/system.h>`. The target adds platform system libraries where needed.

## Using System {#behavior}

Configure with `-DRIWO_BUILD_SYSTEM=ON` and link the `system` component. Existing examples cover environment variables, paths, temporary files and directories, file locking, directory watching, dynamic-library loading, and child processes with different input/output handling. See the [System example sources]({{repo:examples/system/}}).

Temporary resources and child processes have observable lifetimes. Follow the owning type's destruction and shutdown contract, and handle platform command differences when launching external programs. [HTTP]({{page:module.http}}) requires System in addition to [Crypto]({{page:module.crypto}}). The [capture child-process output tutorial]({{page:system.capture-child-process}}) demonstrates bounded stdout and stderr capture. Browse {{page:api.system.environment}} for declarations and usage. Browse {{page:api.index.system}} for public symbols and their reference pages.

The [process standard-I/O example]({{page:system.example.process-stdio}}) demonstrates writing child stdin, signaling EOF, and reading redirected stdout. The [example catalog]({{page:examples.catalog}}) lists all System targets, including the dynamic-library fixture dependency.

## Related pages {#related}

- {{page:getting-started.build-install}} describes configuring and installing System.
- {{page:cmake.options}} lists the `RIWO_BUILD_SYSTEM` option and module dependencies.
- {{page:module.core}} describes the execution layer used by System operations.
