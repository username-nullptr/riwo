# Pick a module

[User guide](README.md) · [简体中文](../zh_CN/architecture.md)

| Module | Header | CMake | Enable |
| --- | --- | --- | --- |
| [Core](core.md) | `<riwo/core.h>` | `Riwo::core` | Default |
| [Coroutines](coroutines.md) | `<riwo/coro.h>` | `Riwo::coro` | Default |
| [System](system.md) | `<riwo/system.h>` | `Riwo::system` | Default |
| [Crypto](crypto.md) | `<riwo/crypto.h>` | `Riwo::crypto` | Default |
| [HTTP](http.md) | `<riwo/http.h>` | `Riwo::http` | `RIWO_BUILD_HTTP=ON` |
| [WebSocket](websocket.md) | `<riwo/websocket.h>` | `Riwo::websocket` | `RIWO_BUILD_WEBSOCKET=ON` |
| [Msgbus](msgbus.md) | `<riwo/msgbus.h>` | `Riwo::msgbus` | `RIWO_BUILD_MSGBUS=ON` |
| [Toolkit](toolkit.md) | `<riwo/toolkit.h>` | `Riwo::toolkit` | `RIWO_BUILD_TOOLKIT=ON` |

Core is always built. HTTP requires System and Crypto. WebSocket requires HTTP, and Toolkit uses spdlog. Link each module your own code uses directly. The `<riwo.h>` umbrella selects modules enabled in the current build.

[Build instructions](build.md) · [Architecture and internals](detail/architecture.md)
