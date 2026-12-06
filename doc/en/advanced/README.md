# Riwo V2 Advanced User Guide

[User guide](../README.md) · [简体中文](../../zh_CN/advanced/README.md)

Use this guide when integrating Riwo into a service. The pages cover selection, lifetime, limits, failure handling, and shutdown.

## Find a workflow

| If you need to | Start here |
| --- | --- |
| Build against a specific dependency provider or require HTTP/2 | [Build profiles and dependency providers](build.md) |
| Assign I/O ownership, spend a shared deadline, or drain cancellation | [Executors, completion, and shutdown](io-model.md) |
| Schedule safely, handle bounded queues, or encode a record | [Core integration](core.md) |
| Control concurrent coroutines and wait on a condition | [Predicate waits, permits, and executor changes](coroutines.md) |
| Coordinate a child process, manage shared files, or bind a plugin symbol | [System integration](system.md) |
| Authenticate a payload or reproduce a stable ID | [Encoding, authentication, and identifiers](crypto.md) |
| Stream an HTTP reply or upload, set budgets, or handle retries | [HTTP client and integration rules](http.md) |
| Compose server routes and middleware, keep sessions, and serve files | [HTTP server workflows](http-server.md) |
| Inject a dialer, wrap a listener, or drive an offline protocol parser | [HTTP transport and protocol engines](http-transport.md) |
| Share a listener and operate a long-lived WebSocket stream | [WebSocket negotiation, queues, and recovery](websocket.md) |
| Bridge local and multicast backends or commit replicated state | [Msgbus delivery and topic state](msgbus.md) |
| Carry log context, reload configuration, or roll back startup | [Toolkit integration](toolkit.md) |

[Design and implementation](../detail/README.md) · [Verification guide](../../../test/README.md)
