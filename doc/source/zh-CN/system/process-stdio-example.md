此示例使用 `riwo.example.system.process_stdio` 向子进程发送文本、关闭其标准输入以便子进程结束，并从临时文件读取排序后的输出。

## 示例的行为 <a name="what-it-does"></a>

程序创建一个临时输出文件，并将子进程的 stdout 配置为写入该文件，同时继承 stderr。它启动平台的 `sort` 工具，将两行文本写入子进程 stdin，关闭 stdin 以发送文件结束信号，并等待子进程退出。随后程序读取并输出文件内容。临时文件对象会在生命周期结束时删除文件。

示例实现位于 [`examples/system/process_stdio.cpp`](../../../../examples/system/process_stdio.cpp)。目标链接 `riwo.system`，不接受命令行参数。运行需要系统中存在 `sort` 工具。将此模式用于应用自己的子进程时，输入和输出的生命周期处理方式相同。

下面的代码片段展示子进程流配置、关闭 stdin、等待退出以及临时输出文件的生命周期：

<!-- snippet:system.process-stdio.sort-input -->
[`examples/system/process_stdio.cpp`](../../../../examples/system/process_stdio.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

配置 System 和示例，然后构建目标：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.system.process_stdio
./build/output/examples/system/process_stdio
```

Windows 上运行 `build/output/examples/system/process_stdio.exe`。使用多配置生成器时，可执行文件位于 `build/output/examples/system/Release/`。共享库构建请将对应的 `build/output/bin` 目录加入 `PATH`。

程序会先输出标题，再输出 `apple` 和 `banana`，然后以状态码 0 退出。`sort` 的排序顺序可能受主机区域设置影响。如果子进程无法启动，请确认平台工具已安装且当前进程能够找到它。

## 跟踪控制流 <a name="control-flow"></a>

1. `temp_file::create()` 创建有作用域生命周期的临时文件。`process_stdio` 将子进程 stdout 重定向到该路径，并让子进程 stderr 继承父进程的 stderr。
2. 示例在 Windows 上启动 `sort.exe`，在其他平台上启动 `sort`。
3. `process::write()` 将两行输入发送到子进程 stdin。必须调用 `close_stdin()`，让 `sort` 收到 EOF 后完成工作。
4. `join()` 等待子进程终止并返回退出码。确认退出成功后，示例打开输出文件并打印内容。
5. 临时文件对象离开作用域时会清理该文件。

## 相关页面 <a name="related"></a>

- [System 模块](../modules/system-index.md) 介绍 System 模块及其进程设施。
- [捕获子进程输出](capture-child-process.md) 演示如何直接在内存中捕获子进程的 stdout 和 stderr。
- [按模块浏览示例](../examples/catalog.md) 列出 System 示例 target。
