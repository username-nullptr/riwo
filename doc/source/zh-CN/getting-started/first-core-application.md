本教程构建并运行 `riwo.example.core.execution`。程序会安排立即执行、队列、延迟和周期任务，然后在回调中停止事件循环。

## 开始之前 <a name="before-you-start"></a>

使用 Riwo 支持的 C++20 编译器和 CMake 3.23 或更新版本，并从仓库根目录开始操作。[构建指南](build-install.md)介绍安装流程，[CMake 包发现指南](package-discovery.md)介绍应用程序如何使用已安装的包。

## 操作步骤 <a name="steps"></a>

### 1. 配置示例构建 <a name="configure-build"></a>

创建新的构建目录，启用示例，并在本次专注构建中关闭测试。

```sh
cmake -S . -B build-core -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON
```

### 2. 构建示例 <a name="build-example"></a>

目标名采用 `riwo.example.<module>.<name>` 格式。

```sh
cmake --build build-core --config Release --target riwo.example.core.execution --parallel
```

### 3. 运行程序 <a name="run-example"></a>

在 Linux 或 macOS 上使用单配置生成器时，运行下面的命令。

```sh
./build-core/output/examples/core/execution
```

使用 Visual Studio 构建 Release 配置后，在 PowerShell 中运行以下命令。第一行用于加载共享库。Windows 单配置构建请去掉两处 `\Release`。

```powershell
$env:PATH = ".\build-core\output\bin\Release;$env:PATH"
.\build-core\output\examples\core\Release\execution.exe
```

## 验证结果 <a name="verify"></a>

程序会输出来自 `dispatch()`、`post()`、延迟回调和周期定时器的消息。随后它会取消定时器并调用 [riwo::exit()](../core/exit.md#exit)，使 [riwo::exec()](../core/exec.md#exec) 返回。队列消息的顺序和定时器触发次数可能因调度而变化。

实际运行代码来自[`examples/core/execution.cpp`](../../../../examples/core/execution.cpp)。阅读[执行模型](../core/execution-model.md)了解 `dispatch()` 和 `post()` 的区别，再查看[事件循环 API 参考](../core/execution-api.md)了解签名和错误行为。

## 排查问题 <a name="troubleshooting"></a>

如果 CMake 找不到 C++ 编译器，请安装或选择支持的工具链，并使用新的构建目录重新配置。如果找不到目标，请确认配置时包含了 `RIWO_BUILD_EXAMPLES=ON`。Windows 报告找不到 Riwo DLL 时，通常是构建目录的 `output/bin` 没有加入 `PATH`。如果程序一直运行，请检查延迟回调是否最终调用了 `riwo::exit()`。
