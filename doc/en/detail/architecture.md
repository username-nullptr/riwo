# V2 module and package architecture

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/architecture.md)

## Link graph

~~~mermaid
flowchart LR
    Core["riwo.core"] --> Asio
    Coro["riwo.coro"] --> Core
    System["riwo.system"] --> Core
    Crypto["riwo.crypto"] --> Core
    Msgbus["riwo.msgbus"] --> Core
    Toolkit["riwo.toolkit"] --> Core
    Toolkit --> spdlog
    HTTP["riwo.http"] --> Crypto
    HTTP --> System
    WebSocket["riwo.websocket"] --> HTTP
    WebSocket --> Crypto
~~~

Arrows point to dependencies. Core owns the common Asio vocabulary and I/O initiation rules. Coroutines builds suspending synchronization on that foundation. System owns OS services and Crypto owns primitive algorithms. HTTP builds protocol engines, transports, and sessions on the foundation. WebSocket uses HTTP negotiation and duplex channels. Msgbus and Toolkit each consume Core without a dependency on either network protocol.

## Configure, build, and export

1. The top-level project declares version 2.0.0 and C++20. Platform selection checks the toolchain, determines the source suffixes and the static/shared default, then processes module switches.
2. Third-party CMake code resolves Asio and spdlog. The Core target compiles the chosen Asio implementation. OpenSSL and liburing capabilities flow through the relevant link and compile interfaces. The HTTP module probes nghttp2's modern and legacy APIs, then exposes the compatible engine when enabled.
3. The build generates Core feature headers before modules are added. HTTP and WebSocket generate their own headers for optional capabilities. Link a module target so consumers receive matching public definitions and generated headers.
4. `add_project` defines `riwo.<module>`, gives it an export name, and creates the matching `Riwo::<module>` in-tree alias. Each module declares dependencies and installs its public surface and supporting template definitions. HTTP also checks protocol-layer includes at configure time.
5. Package generation runs after target/provider resolution. `RiwoConfig.cmake` checks requested components and restores the external packages needed by the exported targets. The version file uses same-minor compatibility. Consumers of an installed package should use its exported targets with the headers from the same installation.

[Root build](../../../CMakeLists.txt) · [Options](../../../cmake/options.cmake) · [Dependency probes](../../../cmake/dependencies.cmake) · [Target creation](../../../cmake/project.cmake) · [Package export](../../../cmake/provider.cmake) · [Package template](../../../cmake/RiwoConfig.cmake.in)

## Provider choice and installed link closure

| Configured input | Build tree and installed result |
| --- | --- |
| Bundled standalone Asio | The Riwo Asio target publishes bundled headers and provider definitions. Core compiles the Asio implementation. The install supplies the matching headers and target. |
| External standalone Asio or Boost.Asio | Configuration resolves the package target or header location and probes the standalone token interfaces where applicable. The install configuration reconstitutes the selected provider so consumer declarations match Core. |
| Toolkit and spdlog | Toolkit compiles the implementation bridge. The selected include and compile interfaces follow the configured spdlog provider. The installed package resolves external spdlog when the consumer needs Toolkit. |
| HTTP/2 | The HTTP module probes the nghttp2 API and publishes its resolved capability. Static HTTP carries a link dependency on nghttp2, restored by the installed package using the configured provider path. |
| Compression and TLS | zlib is resolved for enabled compression paths. Static consumers need the private compression link dependencies. OpenSSL has a separate link closure. A probe can add a required zlib edge for incomplete static OpenSSL metadata. |

Package configuration checks required component availability before external dependency lookup. This preserves the cause of a missing module. The generated package version and feature headers come from configuration, and the exported targets carry the compile interface and transitive links. Keep that set together when reproducing a build or diagnosing a consumer.

[Provider targets](../../../3rd_party/CMakeLists.txt) · [Capability probes](../../../cmake/dependencies.cmake) · [Resolved package options](../../../cmake/provider.cmake) · [Consumer reconstruction](../../../cmake/RiwoConfig.cmake.in)

## Source boundary

Start with the public module headers under `riwo/` or the build-selected umbrella `<riwo.h>`. Module-level `detail/` directories hold adapters, state objects, and template definitions. Their headers can be installed when templates need them. Use the corresponding public declaration as the application entry point.

## Verification

| Case | Expected behavior |
| --- | --- |
| Unsupported module combination | Configuration rejects it near the feature decision. |
| HTTP/2 capability unavailable or disabled | The result follows the configured AUTO, ON, or OFF policy, and the generated header matches it. |
| Installed consumer selects components | Required missing components are reported before unrelated dependencies, and available targets link with the selected providers. |
| Static package with an external private link dependency | The package resolves the dependency needed by the consumer, using the recorded provider and capabilities. |

The functional, stress, fuzz, and performance profiles serve distinct runtime checks. Build and package tests cover the configure-time and install-time boundaries above. [CMake suite](../../../test/cmake/CMakeLists.txt) · [Installed consumer](../../../test/cmake/consumer/) · [Test guide](../../../test/README.md)

[Build profiles for users](../advanced/build.md)
