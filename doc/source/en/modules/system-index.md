The System module provides operating-system-facing services for paths, environment data, temporary resources, processes, file locks, directory notifications, and dynamic libraries.

## Overview <a name="overview"></a>

System depends on [Core](core-index.md) and is enabled by default with `RIWO_BUILD_SYSTEM=ON`. Its component is `system`, its exported target is `Riwo::system`, and its aggregate header is `<riwo/system.h>`. The target adds platform system libraries where needed.

## Using System <a name="behavior"></a>

Configure with `-DRIWO_BUILD_SYSTEM=ON` and link the `system` component. Existing examples cover environment variables, paths, temporary files and directories, file locking, directory watching, dynamic-library loading, and child processes with different input/output handling. See the [System example sources](../../../../examples/system/).

Temporary resources and child processes have observable lifetimes. Follow the owning type's destruction and shutdown contract, and handle platform command differences when launching external programs. [HTTP](http-index.md) requires System in addition to [Crypto](crypto-index.md). The [capture child-process output tutorial](../system/capture-child-process.md) demonstrates bounded stdout and stderr capture. Browse [Process environment functions](../system/environment-api.md) for declarations and usage. Browse [System API index](../reference/api-index-system.md) for public symbols and their reference pages.

The [process standard-I/O example](../system/process-stdio-example.md) demonstrates writing child stdin, signaling EOF, and reading redirected stdout. The [example catalog](../examples/catalog.md) lists all System targets, including the dynamic-library fixture dependency.

## Related pages <a name="related"></a>

- [Build and install Riwo](../getting-started/build-install.md) describes configuring and installing System.
- [CMake options and components](../cmake/options-reference.md) lists the `RIWO_BUILD_SYSTEM` option and module dependencies.
- [Core Module](core-index.md) describes the execution layer used by System operations.
