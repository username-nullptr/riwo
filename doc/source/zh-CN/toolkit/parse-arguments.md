本教程将构建并运行 Toolkit 的 `args_parser` 示例。你会定义全局选项和命令专属选项，然后检查解析器返回的命令、选项值和位置参数。

## 开始之前 <a name="before-you-start"></a>

准备支持 C++20 的工具链和 CMake 3.23 或更高版本，并在 Riwo 仓库根目录执行命令。[Toolkit](../modules/toolkit-index.md) 默认不参与构建，并依赖 [Core](../modules/core-index.md)。默认构建使用仓库自带的 spdlog，而此示例不需要 [System](../modules/system-index.md) 模块。

## 阅读示例流程 <a name="example-workflow"></a>

下面的代码摘自 `examples/toolkit/args_parser.cpp`。它声明全局选项和命令专属选项，然后处理解析器返回的帮助、版本、错误和成功状态。

<!-- snippet:toolkit.args-parser.parse -->
[`examples/toolkit/args_parser.cpp`](../../../../examples/toolkit/args_parser.cpp)
<!-- /snippet -->

## 步骤 <a name="steps"></a>

1. 使用 Toolkit 和示例选项配置一个干净的构建目录：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_TOOLKIT=ON
```

2. 构建 `examples/CMakeLists.txt` 中声明的示例 target：

```sh
cmake --build build-toolkit --config Release --target riwo.example.toolkit.args_parser --parallel
```

3. 运行帮助和版本选项，查看解析器内置响应：

```sh
.\build-toolkit\output\examples\toolkit\args_parser.exe --help
.\build-toolkit\output\examples\toolkit\args_parser.exe --version
```

在 Linux 和 macOS 上，将 Windows 可执行文件路径替换为 `./build-toolkit/output/examples/toolkit/args_parser`。

使用 Visual Studio 等多配置生成器时，请在 Windows 路径的 `toolkit` 和 `args_parser.exe` 之间加入 `Release`。

4. 尝试一个全局标志、一个全局取值选项、`convert` 命令、该命令的 `--format` 选项以及一个位置输入：

```sh
.\build-toolkit\output\examples\toolkit\args_parser.exe -v -o output.txt convert -f json input.dat
```

在 `examples/toolkit/args_parser.cpp` 中，`add_group()` 声明取值选项 `-o/--output`，`add_flag()` 声明 `-v/--verbose`，`add_command()` 创建带有自身 `-f/--format` 选项的 `convert` 命令。`parse()` 返回状态、选项映射、位置参数、选中的命令和消息。示例会打印解析出的数据并正常返回。帮助和版本信息作为数据返回，由示例打印，解析器本身不会终止进程。

## 验证结果 <a name="verify"></a>

帮助命令成功退出，并显示用法行和 `convert` 命令。版本命令打印 `Riwo example 1.0`。最后一条命令以状态码 0 退出，并打印等价于以下内容的结果：

```text
command = convert
format = json
path = output.txt
verbose = true
positional = input.dat
```

## 故障排除 <a name="troubleshooting"></a>

如果 CMake 找不到 `riwo.example.toolkit.args_parser`，请确认配置时同时启用了 `RIWO_BUILD_TOOLKIT=ON` 和 `RIWO_BUILD_EXAMPLES=ON`。`config` 示例额外依赖 [System](../modules/system-index.md)，但参数解析示例没有这个依赖。

如果显式设置 `RIWO_USE_BUNDLED_SPDLOG=OFF`，请提供 CMake 配置所支持的外部 spdlog 包。按照本教程构建时保留默认值即可使用自带依赖。Windows 上使用共享库构建时，启动可执行文件前可能需要将 Riwo 输出目录中的 `bin` 加入 `PATH`。
