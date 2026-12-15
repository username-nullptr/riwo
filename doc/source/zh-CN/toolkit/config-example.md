`config` 示例从命令行选项、环境变量、可选 INI 文件和内置默认值中解析三项有类型的设置。每个输出项都会指出实际值的来源。

## 示例功能 <a name="what-it-does"></a>

配置 schema 定义 host、有范围限制的整数 port，以及 verbose flag。值按命令行、环境变量、INI 文件、默认值的优先级解析。程序会输出每个字段的值和来源：

<!-- snippet:toolkit.config.resolve -->
[`examples/toolkit/config.cpp`](../../../../examples/toolkit/config.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.config`，源码为 `examples/toolkit/config.cpp`，依赖 `riwo.toolkit` 和 `riwo.system`。调用形式为 `config [--file settings.ini] [--host address] [--port number] [--verbose]`，并支持 `-h`/`--help`。没有选项或环境变量覆盖时，默认 host 为 `127.0.0.1`、port 为 `8080`、verbose 为 `false`。`examples/toolkit/config.ini` 会作为示例输入安装，包含 `[server]` 下的 `localhost` 和端口 `8081`。

程序只在提供 `--file` 时读取 INI 文件，该路径相对于当前工作目录解析。host 和 port 的环境变量名称分别为 `RIWO_EXAMPLE_HOST` 和 `RIWO_EXAMPLE_PORT`。port 必须是 1 到 65535 范围内的整数。

## 构建和运行 <a name="build-and-run"></a>

启用 [Toolkit](../modules/toolkit-index.md)、[System](../modules/system-index.md) 和示例。先使用默认值运行，再使用仓库中的示例 INI 文件运行：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.config --parallel
./build-toolkit/output/examples/toolkit/config
./build-toolkit/output/examples/toolkit/config --file examples/toolkit/config.ini
```

第一次运行中三个值的来源都会显示为 `default`。第二次运行会显示 host `localhost` 和 port `8081` 来自 `INI`，verbose `false` 来自 `default`。`--file` 路径相对于进程工作目录解析，上述命令从仓库根目录运行。添加 `--host dev.example --port 9000 --verbose` 会覆盖这些 INI 或默认值。无效端口会返回状态码 1，并输出字段级诊断。参数语法错误返回状态码 2。`--help` 输出用法并返回 0。无法加载指定文件时返回状态码 1。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/config.exe`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/config.exe`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

`args_parser` 首先处理帮助和语法错误，并拒绝位置参数。若指定了 `--file`，`main()` 会解析其路径并加载到 `riwo::toolkit::ini`。随后 `resolve_config()` 对每个字段按命令行选项、环境变量、INI 值和默认值的顺序查找。它会转换布尔值和整数、检查端口范围，并在全部字段校验成功后发布 snapshot。成功后，输出循环打印每个类型化值及其来源标签，snapshot 保留在内存中。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍配置和 INI 辅助功能。[参数解析教程](parse-arguments.md) 讲解此示例使用的命令行解析器。
