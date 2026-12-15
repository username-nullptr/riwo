本教程使用 `riwo.example.system.process_capture` 捕获子进程的标准输出和标准错误。示例让自身进入子进程模式，因此不依赖外部程序。

## 开始之前 <a name="before-you-start"></a>

使用支持 C++20 的编译器和 CMake 3.23 或更高版本。配置 Riwo 时启用 `RIWO_BUILD_SYSTEM=ON` 和 `RIWO_BUILD_EXAMPLES=ON`。示例使用 `<riwo/core/executable.h>` 定位自身可执行文件，并使用 `<riwo/system/process.h>` 捕获进程输出。将此模式改造成其他子进程前，请先阅读 [System 模块概览](../modules/system-index.md)。

## 操作步骤 <a name="steps"></a>

1. 在 `main()` 开头处理 `--child <message>`。子进程向 stdout 输出一行，向 stderr 输出一行，然后返回零。
2. 使用 [riwo::executable::path()](../core/executable-api.md#path) 获取当前可执行文件，让父进程能够启动相同的二进制文件。
3. 将 `process_capture_options.timeout` 设置为五秒，并将两个输出流限制为 1024 字节。
4. 调用 `riwo::system::process::capture(*executable, {"--child", "spaces & punctuation"}, options)`。
5. 检查结果并输出 `stdout_data`、`stderr_data`、`exit_code` 以及截断标志。

父子进程分支的完整实现摘自 [`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp)：

<!-- snippet:system.process_capture.parent -->
[`examples/system/process_capture.cpp`](../../../../examples/system/process_capture.cpp)
<!-- /snippet -->

捕获操作在一个结果对象中返回收集到的流和退出码。

## 验证结果 <a name="verify"></a>

配置并构建示例目标：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.system.process_capture
./build/output/examples/system/process_capture
```

Windows 单配置构建使用 `build/output/examples/system/process_capture.exe`，Visual Studio 的 Release 构建使用 `build/output/examples/system/Release/process_capture.exe`。使用共享库时，将 `build/output/bin` 或其 `Release` 子目录加入 `PATH`。输出会包含 `Child stdout: Received: spaces & punctuation`、`Child stderr: Message on stderr` 和 `Child exit code: 0`。

## 排查问题 <a name="troubleshooting"></a>

如果目标不可用，请启用 `RIWO_BUILD_SYSTEM` 和 `RIWO_BUILD_EXAMPLES` 后重新配置。如果操作报告超时，请确认可执行文件能从构建输出目录启动，并根据主机情况增加超时时间。如果 Windows 上运行失败并提示无法加载 Riwo DLL，请检查 `PATH` 是否包含当前配置的运行库目录。
