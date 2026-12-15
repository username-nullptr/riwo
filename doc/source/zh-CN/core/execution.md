本指南以仓库中的 `examples/core/execution.cpp` 为例，演示如何安排立即执行、进入队列和延迟执行的任务，并让事件循环运行到工作完成。

## 示例的行为 <a name="what-it-does"></a>

当当前执行上下文兼容时，`riwo::dispatch()` 会立即运行任务。`riwo::post()` 将任务放入事件循环队列，带有时长参数的重载会延迟安排任务。`riwo::start_timer()` 返回一个用于取消周期定时器的函数。

下面展示完整程序。代码块直接从示例源码提取，因此会与实际构建的代码保持一致。

<!-- snippet:core.execution.main -->
[`examples/core/execution.cpp`](../../../../examples/core/execution.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

启用示例并配置项目，然后构建 Core execution 目标：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.core.execution
```

在 Windows 上使用 Visual Studio 构建 Release 配置时，按以下 PowerShell 示例设置共享库路径并运行程序。单配置构建请去掉两处 `\Release`。程序会输出立即执行、队列任务、延迟任务和周期任务的消息。消息交错顺序和定时器触发次数会随调度时机变化。

```powershell
$env:PATH = ".\build\output\bin\Release;$env:PATH"
.\build\output\examples\core\Release\execution.exe
```

在 Linux 和 macOS 上，单配置构建的启动命令如下。

```sh
./build/output/examples/core/execution
```

## 跟踪控制流 <a name="control-flow"></a>

1. 事件循环启动前，`dispatch()` 运行第一个回调。
2. `post()` 及其定时重载会把回调加入事件队列。
3. `start_timer()` 安排周期回调，并返回一个用于停止定时器的函数。
4. 最后的延迟回调会取消定时器并调用 `riwo::exit()`。事件循环处理完成后，`riwo::exec()` 返回。

