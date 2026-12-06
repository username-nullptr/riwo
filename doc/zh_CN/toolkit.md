# 应用工具

[入门手册](README.md) · [English](../en/toolkit.md)

配置 `RIWO_BUILD_TOOLKIT=ON`，引入 `<riwo/toolkit.h>` 并链接 `Riwo::toolkit`。典型命令先处理参数与配置，在开始工作前报告错误或应用配置结果。

~~~mermaid
flowchart TB
    CLI["解析选项和子命令"] --> Select["解析类型化配置"]
    Select --> Validate{"配置值有效？"}
    Validate -->|是| Work["启动工作并记录日志"]
    Validate -->|否| Report["报告字段和来源"]
~~~

## 解析命令行

~~~sh
cmake --build build --config Release --target riwo.example.toolkit.args_parser
./build/output/examples/toolkit/args_parser -v convert --format json -- --input.json
~~~

输出包含 `command = convert`、`format = json`、`verbose = true` 和 `positional = --input.json`。全局选项在 `convert` 前，子命令选项在其后，`--` 结束选项解析。试试 `convert --help` 查看子命令帮助。应用调用 `args_parser::parse` 并检查 `status`、`options`、`positional` 和 `command`。帮助、版本与无效输入分别有自己的解析结果。 [参数解析示例](../../examples/toolkit/args_parser.cpp)

## 启动前解析配置

`config` 示例在参数解析之后合并类型化设置。它链接 System 来查询环境变量，构建时保留默认开启的 System 模块。

~~~sh
cmake --build build --config Release --target riwo.example.toolkit.config
./build/output/examples/toolkit/config --file examples/toolkit/config.ini --port 9000
~~~

示例 INI 将字符串写成 `host="localhost"`，数字直接写为 `port=8081`。带 `--port 9000` 运行时，结果显示端口 9000 来自 CLI。去掉 `--port 9000`，可以观察后续来源。解析的优先级从命令行到环境、INI、默认值。若高优先级值无效，例如 `--port 70000`，应先处理报告的字段错误。如果终端设置了 `RIWO_EXAMPLE_PORT`，该值可覆盖 INI。 [配置示例](../../examples/toolkit/config.cpp)

## 选择接下来用的工具

| 任务 | 接口 |
| --- | --- |
| 读取和更新 INI | `toolkit::ini`，通过 `load` 或 `load_or` 读取，再 `write`、`sync`。 |
| 写控制台或文件日志 | `toolkit::logger`，检查配置结果，并在退出前对文件日志调用 `flush`。 |
| 连接进程内组件 | 直接引入 `<riwo/toolkit/signal_slot.h>` 或 `<riwo/toolkit/observer.h>`。 |
| 按依赖启动组件 | `toolkit::modules`，检查启动和停机结果。 |

[Toolkit 示例目录](../../examples/README.md#toolkit) · [配置和生命周期进阶](advanced/toolkit.md)
