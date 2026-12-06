# 选择模块

[入门手册](README.md) · [English](../en/architecture.md)

| 模块 | 入口头文件 | CMake | 启用方式 |
| --- | --- | --- | --- |
| [核心](core.md) | `<riwo/core.h>` | `Riwo::core` | 默认构建 |
| [协程](coroutines.md) | `<riwo/coro.h>` | `Riwo::coro` | 默认构建 |
| [系统](system.md) | `<riwo/system.h>` | `Riwo::system` | 默认构建 |
| [密码学](crypto.md) | `<riwo/crypto.h>` | `Riwo::crypto` | 默认构建 |
| [HTTP](http.md) | `<riwo/http.h>` | `Riwo::http` | `RIWO_BUILD_HTTP=ON` |
| [WebSocket](websocket.md) | `<riwo/websocket.h>` | `Riwo::websocket` | `RIWO_BUILD_WEBSOCKET=ON` |
| [消息总线](msgbus.md) | `<riwo/msgbus.h>` | `Riwo::msgbus` | `RIWO_BUILD_MSGBUS=ON` |
| [应用工具](toolkit.md) | `<riwo/toolkit.h>` | `Riwo::toolkit` | `RIWO_BUILD_TOOLKIT=ON` |

Core 始终构建。HTTP 依赖 System 和 Crypto，WebSocket 依赖 HTTP，Toolkit 使用 spdlog。应用分别链接自身直接使用的模块。`<riwo.h>` 汇总当前构建已启用的模块。

[构建说明](build.md) · [架构与内部实现](detail/architecture.md)
