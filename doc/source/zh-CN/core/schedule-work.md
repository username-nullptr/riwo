本教程将安排一个回调、启动默认事件循环，并从延迟任务中停止循环。相同的调用顺序也出现在 [Core execution 示例](execution.md) 中。

## 开始之前 <a name="before-you-start"></a>

你需要 C++20 编译器和 CMake，并按照对应平台的构建说明启用 Riwo 示例。本教程重点说明 `post()`、`exec()` 和 `exit()` 之间的关系，概念介绍见 [Core execution 如何调度任务](execution-model.md)。

## 操作步骤 <a name="steps"></a>

1. 在进入事件循环前调用 `riwo::post()`。它会将回调加入默认上下文的队列。
2. 调用 `riwo::post(100ms, ...)` 安排第二个延迟回调。如果任务可能在运行前被取消，请保存定时任务返回的取消函数。
3. 在延迟回调中调用 `riwo::exit()`，停止全局事件循环。
4. 调用 `riwo::exec()`。它会在调用线程上运行队列中的任务，并在延迟回调停止循环后返回。

以下代码摘自可构建的 [Core execution 示例](execution.md)。相关公开声明为 [`riwo::exec`](exec.md#exec) 和 [`riwo::exit`](exit.md#exit)。

<!-- snippet:core.execution.main -->
[`examples/core/execution.cpp`](../../../../examples/core/execution.cpp)
<!-- /snippet -->

## 验证结果 <a name="verify"></a>

启用示例、构建 `riwo.example.core.execution` 目标，然后运行生成的可执行文件：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.core.execution
./build/output/examples/core/execution
```

Windows 单配置构建使用 `build/output/examples/core/execution.exe`，Visual Studio 的 Release 构建使用 `build/output/examples/core/Release/execution.exe`。使用共享库时，将 `build/output/bin` 或其 `Release` 子目录加入 `PATH`。你应能看到立即执行、队列任务、延迟任务和周期任务的输出。各回调独立调度，因此输出顺序可能变化。

## 排查问题 <a name="troubleshooting"></a>

如果程序一直等待，请确认最终有回调调用 `riwo::exit()`。如果延迟任务尚未运行程序就已返回，请检查是否在安排任务后调用了 `riwo::exec()`。在 Windows 上启动程序前，需要将 Riwo 库的输出目录加入 `PATH`。
