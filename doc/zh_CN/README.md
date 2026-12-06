# Riwo V2 入门手册

简体中文 · [English](../en/README.md)

第一次构建时，先编译 Core 调度示例，观察任务和定时器输出。已有 CMake 工程时，可直接在构建页查看如何链接所需模块。

1. [构建与接入](build.md)
2. [选择模块](architecture.md)
3. [执行与 I/O](io-model.md)

## 运行模块示例

各模块首页给出构建目标、运行命令和预期结果。

| 模块 | 入门 |
| --- | --- |
| 核心 | [调度任务和处理值](core.md) |
| 协程 | [启动协程并挂起等待](coroutines.md) |
| 系统 | [运行子进程和操作文件](system.md) |
| 密码学 | [计算摘要、编码字节和生成 ID](crypto.md) |
| HTTP | [运行本地服务并发出请求](http.md) |
| WebSocket | [打开 Echo 连接](websocket.md) |
| 消息总线 | [在本地域发布和订阅](msgbus.md) |
| 应用工具 | [记录日志、解析参数和加载配置](toolkit.md) |

[进阶使用](advanced/README.md) · [设计与实现](detail/README.md) · [可运行示例](../../examples/README.md)
