Toolkit 的 `args_parser` 示例定义全局选项和 `convert` 子命令，然后报告解析得到的命令、选项及位置参数。它还演示帮助、版本和解析错误如何返回给应用程序处理。

## 示例功能 <a name="what-it-does"></a>

解析器声明全局输出选项、verbose 标志以及命令专属的 format 选项。`parse()` 结果区分成功输入、帮助、版本和错误。下面的代码摘自可运行示例：

<!-- snippet:toolkit.args-parser.parse -->
[`examples/toolkit/args_parser.cpp`](../../../../examples/toolkit/args_parser.cpp)
<!-- /snippet -->

该示例不会创建文件，也不需要 [System](../modules/system-index.md) 模块。它接受全局选项 `-o`/`--output` 和 `-v`/`--verbose`，并为 `convert` 提供 `-f`/`--format`。

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录配置一个干净的构建目录，启用 Toolkit 和示例，然后构建参数解析器 target：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.args_parser --parallel
```

Windows 使用 Visual Studio 生成器时，路径中要包含 `Release` 输出目录。若需要共享库，请将 Riwo 的输出目录加入 `PATH`：

```powershell
$env:PATH = ".\build-toolkit\output\bin\Release;.\build-toolkit\output\bin;$env:PATH"
.\build-toolkit\output\examples\toolkit\Release\args_parser.exe --help
.\build-toolkit\output\examples\toolkit\Release\args_parser.exe --version
.\build-toolkit\output\examples\toolkit\Release\args_parser.exe -v -o output.txt convert -f json input.dat
```

Windows 单配置构建路径中省略 `Release`。Linux 和 macOS 使用：

```sh
./build-toolkit/output/examples/toolkit/args_parser --help
./build-toolkit/output/examples/toolkit/args_parser --version
./build-toolkit/output/examples/toolkit/args_parser -v -o output.txt convert -f json input.dat
```

帮助和版本命令的退出码均为 0。最后一条命令也以退出码 0 结束，输出内容如下：

```text
command = convert
format = json
path = output.txt
verbose = true
positional = input.dat
```

要查看错误解析结果及示例返回的退出码 2，可以运行：

```sh
./build-toolkit/output/examples/toolkit/args_parser convert --unexpected
```

错误信息为 `Unknown option: --unexpected`。

## 控制流程 <a name="control-flow"></a>

解析器首先声明全局选项并启用版本和帮助响应。随后 `add_command()` 创建 `convert`，并为其添加独立的 `--format` 选项。返回的 `parse_result` 聚合类型包含解析状态、选项映射、位置参数、选中的命令和消息。示例遇到帮助或版本时打印消息并返回 0，遇到解析错误时向标准错误输出报告并返回 2，成功时打印解析值并返回 0。这样参数解析与具体应用操作保持分离。

可运行源码为 [`examples/toolkit/args_parser.cpp`](../../../../examples/toolkit/args_parser.cpp)。[Toolkit 模块概览](../modules/toolkit-index.md)介绍模块能力，[参数解析教程](parse-arguments.md)则提供逐步说明。
