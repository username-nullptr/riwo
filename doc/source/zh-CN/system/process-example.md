`process` 示例启动平台上的 echo 工具，读取其标准输出，等待进程结束，并报告退出码。

## 示例功能 <a name="what-it-does"></a>

程序在 Windows 上启动 `cmd.exe /C echo`，在 Android 上启动 `/system/bin/echo`，在其他受支持平台上启动 `/bin/echo`。它将 `Hello from Riwo` 作为独立参数传入，将子进程输出读取为字符串，调用 `join()`，然后返回子进程退出码。

target 为 `riwo.example.system.process`，源码是 [`examples/system/process.cpp`](../../../../examples/system/process.cpp)，依赖 `riwo.system`。程序不接受参数，只会启动平台上的 echo 命令。

<!-- snippet:system.process.start-read-join -->
[`examples/system/process.cpp`](../../../../examples/system/process.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

启用 System 和示例，然后构建并运行该 target：

```sh
cmake -S . -B build-system-process -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-process --config Release --target riwo.example.system.process --parallel
./build-system-process/output/examples/system/process
```

Windows 上使用 `process.exe`。Visual Studio 多配置构建会将其放在 `output/examples/system/Release/`。若使用共享库，请将对应的 `output/bin` 目录加入 `PATH`。

输出包含 `Child output: Hello from Riwo`，随后是 `Child exit code: 0`。程序会返回子进程退出码。平台 echo 程序无法启动时，会输出错误并返回 1。

## 跟踪控制流程 <a name="control-flow"></a>

`process` 对象使用平台特定的可执行程序启动子进程，并将各参数与命令路径分开传递。`start()` 失败时会先报告错误，不再尝试 I/O。成功后，`read<std::string>()` 读取子进程输出，`join()` 等待其终止。示例输出这两个结果，然后将退出码返回给调用者。

若要了解显式参数处理以及不依赖外部程序的有界 stdout/stderr 捕获，请阅读[子进程捕获教程](capture-child-process.md)。[示例目录](../examples/catalog.md) 列出其他 System targets。
