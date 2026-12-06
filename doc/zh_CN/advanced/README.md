# Riwo V2 进阶手册

[入门手册](../README.md) · [English](../../en/advanced/README.md)

在服务中接入 Riwo 时，按模块查阅执行器、资源生命周期、容量限制、故障处理和关闭规则。

## 按接入场景查找

| 需要解决的问题 | 阅读入口 |
| --- | --- |
| 选择第三方依赖来源或要求 HTTP/2 | [构建组合与依赖来源](build.md) |
| 确定 I/O 归属、共用时限或等待取消完成 | [执行器、操作完成与关闭](io-model.md) |
| 调度工作、处理有界队列或编码数据记录 | [Core 接入](core.md) |
| 限制协程并发量并等待共享条件 | [谓词等待、许可和执行器切换](coroutines.md) |
| 协调子进程、处理共享文件或绑定插件符号 | [System 接入](system.md) |
| 验证载荷认证标签或复现稳定 ID | [编码、认证与标识](crypto.md) |
| 流式收发 HTTP 正文、设置时限和重试 | [HTTP 客户端与接入规则](http.md) |
| 组合路由和中间件、保留会话并处理文件 | [HTTP 服务端场景](http-server.md) |
| 接入拨号器、包装监听器或驱动离线协议 | [HTTP 传输与协议引擎](http-transport.md) |
| 共用监听器并管理长连接的收发与关闭 | [WebSocket 协商、队列和恢复](websocket.md) |
| 桥接本地与组播后端，或提交副本状态 | [Msgbus 投递与 Topic 状态](msgbus.md) |
| 传递日志上下文、热加载配置或回滚启动 | [Toolkit 接入](toolkit.md) |

[设计与实现](../detail/README.md) · [测试手册](../../../test/README.md)
