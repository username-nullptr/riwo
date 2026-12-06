# 应用工具进阶使用

[进阶手册](README.md) · [English](../../en/advanced/toolkit.md)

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

运行 `structured_logger guide-logs`，两条 JSON 记录的 `request_id` 都应为 `req-42`。第二条来自异步回调，包含数值 `duration_ms` 和布尔值 `cache_hit`。`guide-logs` 是文件日志目录。服务中可将持有字段的 map 和请求任务一起传递，所有日志生产者完成后再调用 flush。

[结构化日志示例](../../../examples/toolkit/structured_logger.cpp) · [日志选项](../../../riwo/toolkit/logger.h)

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

## 重新加载与保存 INI

~~~mermaid
flowchart TB
    Load["读取候选 INI 文件"] --> Resolve["解析各项并记录来源"]
    Resolve --> Pass{"校验通过？"}
    Pass -->|通过| Publish["应用新配置"]
    Pass -->|有错误| Keep["继续使用当前配置"]
~~~

热加载时先读入临时 `ini` 对象。将候选数据和现有命令行、环境变量一起交给 `resolve_config`，校验通过后一次性更新应用配置。加载或校验失败时继续使用当前配置。涉及执行器绑定资源的变更应在所属执行器上应用。

将下列程序链接 `Riwo::toolkit`，传入一个供试验的 INI 路径。程序读取已有配置，将 `server/port` 设为 9090，等保存完成后打印结果。加载成功时其他已有键会保留。`load_or` 将文件不存在视为可使用空数据。要求文件已存在时用 `load`。可先写入下列内容，再观察更新后 `host` 是否保留。INI 中字符串用引号包住，数字可以直接写。

~~~ini
[server]
host="localhost"
port=8080
~~~

~~~cpp
#include <riwo/toolkit/ini.h>
#include <filesystem>
#include <iostream>

riwo::awaitable<void> update(riwo::toolkit::ini &config)
{
    co_await config.load_or(riwo::use_awaitable);
    config.write("server/port", 9090);
    co_await config.sync(riwo::use_awaitable);
}

int main(int argc, const char *argv[])
try {
    asio::io_context io;
    const auto path = std::filesystem::path(argc > 1 ? argv[1] : "guide-settings.ini");
    riwo::toolkit::ini config(io.get_executor(), path);
    config.set_sync_on_delete(false);
    auto done = asio::co_spawn(io, update(config), riwo::use_future);
    io.run();
    done.get();
    std::cout << "Saved server/port = 9090\n";
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
~~~

异步 `sync` 为本次写入捕获 INI 数据快照。将修改和发起操作串行化到所属执行器，并等待完成。可以通过 token 上的取消槽取消单次读写，也可用 `ini.cancel()` 取消在途的异步操作。写入目标文件可能与取消竞争。需要确认实际保存的内容时，检查结果并重新加载文件。

[INI 示例](../../../examples/toolkit/ini.cpp) · [INI API](../../../riwo/toolkit/ini.h) · [配置解析](../../../riwo/toolkit/config.h)

## Signal、Observer 与模块启动

`toolkit::signal<Signature>` 支持三种交付模式：

| 模式 | 交付方式 |
| --- | --- |
| `sync` | 在调用方执行 slot |
| `async` | 在 executor 上排队 |
| `backpressure` | 在 executor 上排队，并阻塞到交付完成 |

不要从负责执行 slot 的同一个 executor 线程发起 backpressure 交付。分派会持有值
参数，但 view、指针、引用与 slot 捕获对象仍由调用方负责。

### 在指定执行器投递 signal

将下列程序链接 `Riwo::toolkit`。它把投递排入 `io`，上下文运行时打印 `updated to active`。需要在异步投递期间保存数据时，给 signal 使用持有数据的参数类型。

~~~cpp
#include <riwo/toolkit/signal_slot.h>
#include <iostream>
#include <string>

int main()
{
    asio::io_context io;
    using riwo::toolkit::slot_mode;
    riwo::toolkit::signal<void(std::string)> changed;

    changed.connect<slot_mode::async>(io.get_executor(), [](std::string value) {
        std::cout << "updated to " << value << '\n';
    });
    changed(std::string{"active"});
    io.run();
}
~~~

允许阻塞的生产者可用 `slot_mode::backpressure`，并指定在另一线程运行的执行器。生产者若已在投递所需的执行器上，可选异步投递，或在允许回调就地执行时选用同步槽。

### 启停有依赖的模块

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
[Toolkit 示例](../../../examples/README.md#toolkit)。

## 运行启动回滚场景

启用 Toolkit 和示例后，在仓库根目录构建并运行。以下为单配置生成器路径。Visual Studio 下使用对应的配置子目录和 `.exe`。

~~~sh
cmake --build build --config Release --target riwo.example.toolkit.modules
./build/output/examples/toolkit/modules
./build/output/examples/toolkit/modules --fail-api
~~~

第一次按依赖顺序初始化 foundation、cache 和 API。停机按 API、cache、foundation 的顺序清理，最后刷新日志。第二次退出码为 1，报告 `Startup failed in api`。已经初始化的 foundation 和 cache 会在错误返回前回滚，失败的 API 和仅有清理回调的日志模块不在这次回滚集合内。

应用可以在初始化成功时再登记已拥有的资源。初始化中途失败时，在该初始化路径释放已经取得的部分资源。常规清理回调对应成功启动的状态。分别检查启动与回滚诊断，区分最初故障和清理期间的错误。

[示例入口](../../../examples/toolkit/modules/main.cpp) · [设计与实现](../detail/toolkit.md)
