# 应用工具

语言：[English](../en/toolkit.md) | 简体中文

| 属性 | 值 |
| --- | --- |
| 构建选项 | `RIWO_BUILD_TOOLKIT=ON`（默认 OFF） |
| 源码树 Target | `riwo.toolkit` |
| 安装 Target | `Riwo::toolkit` |
| 聚合头 | `<riwo/toolkit.h>` |
| 依赖 | Core 与 spdlog |

Toolkit 提供应用日志、配置、生命周期管理和事件分派能力。

## 头文件地图

| 区域 | 首选头文件 | 主要能力 |
| --- | --- | --- |
| 日志 | `<riwo/toolkit/logger.h>` | 命名控制台与轮转文件日志，可选结构化字段和 JSON Lines |
| Signal | `<riwo/toolkit/signal_slot.h>` | 同步、异步与背压交付 |
| Observer | `<riwo/toolkit/observer.h>` | 由 executor 分派、按 ID 寻址的回调 |
| Modules | `<riwo/toolkit/modules.h>` | 依赖排序、启动失败回滚与停机回调 |
| INI | `<riwo/toolkit/ini.h>` | 访问组和键，支持同步与基于 token 的文件 I/O |
| 配置校验 | `<riwo/toolkit/config.h>` | 合并配置来源、校验类型与范围、追踪值的来源 |
| 命令行 | `<riwo/toolkit/args_parser.h>` | 选项别名、组合标志、位置参数、子命令、帮助和版本 |

聚合头包含 logger、modules、INI、配置校验和命令行解析器。使用 signal/slot 或 observer 时
直接包含对应头文件。进程管理和动态库加载见 [System](system.md)。

使用 `riwo::toolkit::ini` 和 `riwo::toolkit::args_parser` 时，启用
`RIWO_BUILD_TOOLKIT` 并链接 `Riwo::toolkit`。

## 日志

`toolkit::logger` 管理命名控制台和文件 logger，支持配置路径、级别、轮转、时间戳
和格式。检查 `logger::set_config()` 返回的 `sys_expected<>` 可获知配置错误。
文件初始化失败时，logger 继续使用原有配置。文件 sink 异步写入，调用
`logger::flush()` 可等待待写入的日志。

将 `config_t::output_format` 设为 `logger::output_format_t::json_lines`，控制台和文件会为
每条记录输出一行 JSON。记录包含 UTC 时间、logger 名、级别、消息、可用的源码位置和
`fields` 对象。`write_fields()` 接收拥有自身数据的 `logger::fields_t`，可在把工作提交给另一个
executor 时按值捕获这些字段。在文本模式下，字段以 JSON 对象追加到消息末尾。

```cpp
using riwo::toolkit::logger;
auto &log = logger::instance("api");
logger::fields_t fields{{"request_id", "req-42"}, {"duration_ms", int64_t(8)}};
log.write_fields(logger::level_t::info, {__FILE__, __func__, __LINE__}, "request complete", fields);
```

## 命令行与配置校验

`args_parser::parse()` 接收含程序名的参数数组。返回结果包含 `status`、`options`、
`positional`、所选 `command` 和帮助、版本或错误文本 `message`。由应用决定输出位置和退出码。
`add_command()` 返回子命令自己的解析器。子命令之前可传全局选项，之后使用子命令的选项。
`--` 将后面的参数作为位置参数处理。`parse()` 将布尔标志记录为字符串 `true`。
原有 `parsing()` 继续提供打印帮助、版本或错误并退出的便捷入口。

`resolve_config()` 按命令行、环境变量、已加载的 INI、默认值的顺序，选择每个字段的值。
通过 `config_inputs::environment` 传入环境变量查询函数。链接 `Riwo::system` 的应用可以
直接使用 `riwo::system::environment::get`。只有全部字段验证通过才返回配置映射。
每个配置项记录类型化的 `value`、`source` 和 `source_key`。错误按字段声明的顺序汇总，
包含字段名、错误原因和可用的来源信息。未提供值的可选字段会从结果中省略。

```cpp
using namespace riwo::toolkit;
args_parser cli;
cli.add_command("serve", "Start the server").add_group("--port", "Listen port", "port");
const auto parsed = cli.parse(argc, argv);
// Handle help, version, and errors before resolving the application configuration.
const config_field schema[] = {{
    .key = "server/port", .type = config_type::integer, .default_value = "8080",
    .environment = "APP_PORT", .option = "port", .minimum = int64_t(1), .maximum = int64_t(65535),
}};
const auto config = resolve_config(schema, {
    .file = &loaded_ini, .options = &parsed.options, .environment = riwo::system::environment::get,
});
```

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
init 和 deinit 可独立注册。用 `reg_deinit()` 或 `RIWO_TOOLKIT_MODULE_DEINIT(name, callback)`
注册清理回调。只有 deinit 的节点可参与依赖排序，其回调在 `do_stop()` 时执行。
直接调用 `do_stop()` 也可执行独立的 deinit 回调并结束生命周期。
回调按依赖逆序执行，模块应在回调返回前完成清理。若启动失败，`do_init()` 会先清理
已成功执行 init 的模块，再交付结果。`failures`、`unregistered` 和 `children` 记录启动诊断，
`startup_exceptions` 保存初始化异常，`rollback_failures` 保存清理失败的模块名。
`do_stop()` 在启动、回滚或停机仍在进行时返回 `busy`。清理回调每个最多执行一次，
其中一个抛出异常时，其余回调会继续运行。

`toolkit::thread_pool()` 返回模块共享的 Asio thread pool。需要隔离或确定性关闭顺序
时，应使用应用持有的 executor。

共享所有权与并发契约见[执行与 I/O 模型](io-model.md)。日志、Signal、
Observer 与 Modules 示例见
[Toolkit 示例](../../examples/README.md#toolkit)。
