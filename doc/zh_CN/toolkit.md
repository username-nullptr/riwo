# 应用工具

语言：[English](../en/toolkit.md) | 简体中文

| 属性 | 值 |
| --- | --- |
| 构建选项 | `RIWO_BUILD_TOOLKIT=ON`（默认 OFF） |
| 源码树 Target | `riwo.toolkit` |
| 安装 Target | `Riwo::toolkit` |
| 聚合头 | `<riwo/toolkit.h>` |
| 依赖 | Core 与 spdlog |

Toolkit 提供应用日志、配置、启动和事件分派能力。

## 头文件地图

| 区域 | 首选头文件 | 主要能力 |
| --- | --- | --- |
| 日志 | `<riwo/toolkit/logger.h>` | 命名控制台与轮转文件日志 |
| Signal | `<riwo/toolkit/signal_slot.h>` | 同步、异步与背压交付 |
| Observer | `<riwo/toolkit/observer.h>` | 由 executor 分派、按 ID 寻址的回调 |
| Modules | `<riwo/toolkit/modules.h>` | 按依赖顺序初始化应用模块 |
| INI | `<riwo/toolkit/ini.h>` | 访问组和键，支持同步与基于 token 的文件 I/O |
| 命令行 | `<riwo/toolkit/args_parser.h>` | 处理选项别名、组合标志、位置参数、帮助和版本 |

聚合头包含 logger、modules、INI 和命令行解析器。使用 signal/slot 或 observer 时
直接包含对应头文件。进程管理和动态库加载见 [System](system.md)。

使用 `riwo::toolkit::ini` 和 `riwo::toolkit::args_parser` 时，启用
`RIWO_BUILD_TOOLKIT` 并链接 `Riwo::toolkit`。

## 日志

`toolkit::logger` 管理命名控制台和文件 logger，支持配置路径、级别、轮转、时间戳
和格式。检查 `logger::set_config()` 返回的 `sys_expected<>` 可获知配置错误。
文件初始化失败时，logger 继续使用原有配置。文件 sink 异步写入，调用
`logger::flush()` 可等待待写入的日志。

## Signal、Observer 与模块启动

`toolkit::signal<Signature>` 支持三种交付模式：

| 模式 | 交付方式 |
| --- | --- |
| `sync` | 在调用方执行 slot |
| `async` | 在 executor 上排队 |
| `backpressure` | 在 executor 上排队，并阻塞到交付完成 |

不要从负责执行 slot 的同一个 executor 线程发起 backpressure 交付。分派会持有值
参数，但 view、指针、引用与 slot 捕获对象仍由调用方负责。

`toolkit::observer` 按稳定对象 ID 路由索引回调，并在析构时注销。
`toolkit::modules` 注册命名初始化器，按声明的依赖排序，并支持同步或异步初始化。

`toolkit::thread_pool()` 返回模块共享的 Asio thread pool。需要隔离或确定性关闭顺序
时，应使用应用持有的 executor。

共享所有权与并发契约见[执行与 I/O 模型](io-model.md)。日志、Signal、
Observer 与 Modules 示例见
[Toolkit 示例](../../examples/README.md#toolkit)。
