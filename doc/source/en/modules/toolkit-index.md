Toolkit provides application utilities for logging, argument parsing, INI data, typed configuration, module lifecycle, observers, and signals and slots.

## Overview <a name="overview"></a>

Toolkit depends on [Core](core-index.md) and is disabled by default. Enable it with `RIWO_BUILD_TOOLKIT=ON`. It exports `Riwo::toolkit` and provides `<riwo/toolkit.h>`. The default build uses bundled spdlog. `RIWO_USE_BUNDLED_SPDLOG=OFF` selects an external package. The `config` example also requires [System](system-index.md).

## Using Toolkit <a name="behavior"></a>

The examples cover argument parsing, INI values, logging, structured logging, observers, signals and slots, module lifecycle, and typed configuration. See the [Toolkit example sources](../../../../examples/toolkit/). Configure with `RIWO_BUILD_TOOLKIT=ON`; enable `RIWO_BUILD_SYSTEM=ON` for the configuration example. See the [CMake options reference](../cmake/options-reference.md) for provider settings.

Configuration lookup precedence, module startup and shutdown order, callback execution, and observer lifetime are specific to their public types. Browse [Resolving typed configuration](../toolkit/configuration-api.md) for declarations and usage. Browse [Toolkit API index](../reference/api-index-toolkit.md) for public symbols and their reference pages.

The [argument-parser example walkthrough](../toolkit/args-parser.md) covers global options and a command-specific option. The [example catalog](../examples/catalog.md) lists all Toolkit targets and notes the additional [System](system-index.md) dependency of `config`.

## Related pages <a name="related"></a>

- [Core Module](core-index.md) describes the Core dependency.
- [Build and install Riwo](../getting-started/build-install.md) explains the general build and installation workflow.
- [CMake options and components](../cmake/options-reference.md) lists Toolkit's build switch and spdlog provider.
