Toolkit provides application utilities for logging, argument parsing, INI data, typed configuration, module lifecycle, observers, and signals and slots.

## Overview {#overview}

Toolkit depends on [Core]({{page:module.core}}) and is disabled by default. Enable it with `RIWO_BUILD_TOOLKIT=ON`. It exports `Riwo::toolkit` and provides `<riwo/toolkit.h>`. The default build uses bundled spdlog. `RIWO_USE_BUNDLED_SPDLOG=OFF` selects an external package. The `config` example also requires [System]({{page:module.system}}).

## Using Toolkit {#behavior}

The examples cover argument parsing, INI values, logging, structured logging, observers, signals and slots, module lifecycle, and typed configuration. See the [Toolkit example sources]({{repo:examples/toolkit/}}). Configure with `RIWO_BUILD_TOOLKIT=ON`; enable `RIWO_BUILD_SYSTEM=ON` for the configuration example. See the [CMake options reference]({{page:cmake.options}}) for provider settings.

Configuration lookup precedence, module startup and shutdown order, callback execution, and observer lifetime are specific to their public types. Browse {{page:api.toolkit.configuration}} for declarations and usage. Browse {{page:api.index.toolkit}} for public symbols and their reference pages.

The [argument-parser example walkthrough]({{page:toolkit.example.args-parser}}) covers global options and a command-specific option. The [example catalog]({{page:examples.catalog}}) lists all Toolkit targets and notes the additional [System]({{page:module.system}}) dependency of `config`.

## Related pages {#related}

- {{page:module.core}} describes the Core dependency.
- {{page:getting-started.build-install}} explains the general build and installation workflow.
- {{page:cmake.options}} lists Toolkit's build switch and spdlog provider.
