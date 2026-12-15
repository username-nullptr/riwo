`process_capture` 示例以 child 模式启动自身，用字节数上限捕获两个输出流，并报告子进程退出码。

## 示例功能 <a name="what-it-does"></a>

父进程解析自身可执行文件路径，并用字面参数 `--child` 和 `spaces & punctuation` 启动子进程。子进程分别向 stdout 和 stderr 输出一行。父进程设置五秒超时，并将两个流的上限都设为 1024 字节，然后输出捕获内容和退出码。整个流程不需要额外工具或服务。

target 为 `riwo.example.system.process_capture`，源码是 [`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp)，依赖 `riwo.system`。程序没有公开命令行参数。内部 `--child` 模式用于第二次进程调用。

<!-- snippet:system.process_capture.parent -->
[`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

启用 System 和示例，然后构建并运行该 target：

```sh
cmake -S . -B build-system-capture -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-capture --config Release --target riwo.example.system.process_capture --parallel
./build-system-capture/output/examples/system/process_capture
```

Windows 上使用 `process_capture.exe`。Visual Studio 多配置构建会将其放在 `output/examples/system/Release/`。共享库构建时，将对应的 `output/bin` 路径加入 `PATH`。

预期输出包含 `Child stdout: Received: spaces & punctuation`、`Child stderr: Message on stderr` 和 `Child exit code: 0`。捕获成功且子进程返回 0 时，示例以状态码 0 退出。

## 跟踪控制流程 <a name="control-flow"></a>

程序启动时先检查是否收到内部参数形式 `--child <message>`。child 模式会向 stdout 和 stderr 写入内容后退出。否则父进程解析自身可执行文件路径，配置超时和流长度限制，并使用参数数组调用 `process::capture()`。返回结果包含两个输出流、退出码和截断标志。子进程超时或捕获失败时，会进入错误处理路径并报告失败。

[子进程捕获教程](capture-child-process.md) 会逐步讲解同一个 target。[示例目录](../examples/catalog.md) 索引了 System 示例。
