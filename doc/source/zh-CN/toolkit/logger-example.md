`logger` 示例将 default 和 `network` 两个 logger 实例配置为在指定目录下写日志文件，然后通过这两个实例各输出一条记录。

## 示例功能 <a name="what-it-does"></a>

可选参数用于选择日志目录，默认值为 `./logs`。两个 logger 实例使用相同配置，最后的消息分别演示默认实例和命名实例的接口：

<!-- snippet:toolkit.logger.configure -->
[`examples/toolkit/logger.cpp`](../../../../examples/toolkit/logger.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.logger`，源码为 `examples/toolkit/logger.cpp`，依赖 `riwo.toolkit`。调用形式为 `logger [directory]`。启用文件输出后，相对目录会以可执行文件所在目录为基准解析，程序创建该目录及其 `daily` 子目录，并打开 `daily/daily.log`、`warning.log`、`error.log` 和 `critical.log` sink。默认 daily 级别为 info，因此两条 info 记录既会显示在控制台，也会写入 daily 日志。更高严重级别的记录会写入对应的轮转文件。

## 构建和运行 <a name="build-and-run"></a>

构建 Toolkit 示例并使用可丢弃的输出目录运行：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.logger --parallel
./build-toolkit/output/examples/toolkit/logger demo-logs
```

程序输出 `Logs are written below demo-logs`，并为 `default` 和 `network` 输出带时间戳的 info 消息。配置 logger 时会在可执行文件旁创建日志目录和 `daily` 子目录，两条 info 记录会写入 daily 日志。配置失败时，程序向 stderr 输出错误并返回状态码 1。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/logger.exe demo-logs`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/logger.exe demo-logs`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 选择输出路径并赋给 `logger::config_t::path`。`set_config()` 会以可执行文件所在目录为基准解析相对路径，创建目录树，然后配置两个命名实例。配置失败时返回错误，且该 logger 保持原配置。配置后的实例会将 info 级记录路由到控制台和 daily 文件 sink。`riwo_toolkit_log_info` 宏使用默认实例，`riwo_toolkit_clog_info` 则指定 `network`。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍 Toolkit 工具中的日志功能。[结构化日志示例](structured-logger-example.md) 展示带字段的 JSON Lines 记录。
