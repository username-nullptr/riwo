`directory_watcher` 示例先通过同步扫描观察临时目录，然后在 Asio 执行上下文中异步等待目录变化。

## 示例功能 <a name="what-it-does"></a>

程序创建临时目录和 watcher，再创建临时文件并等待 watcher 报告文件创建。随后程序启动异步等待，删除文件，运行 `io_context` 并报告删除事件。临时目录和文件由临时资源对象持有，程序退出时会清理。

target 为 `riwo.example.system.directory_watcher`，源码是 [`examples/system/directory_watcher.cpp`](../../../../examples/system/directory_watcher.cpp)，依赖 `riwo.system`。程序不接受参数，输出包含临时文件路径的 `Created:` 和 `Removed:` 行。

<!-- snippet:system.directory-watcher.waits -->
[`examples/system/directory_watcher.cpp`](../../../../examples/system/directory_watcher.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录启用 System 和示例，然后构建并运行该 target：

```sh
cmake -S . -B build-system-watcher -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-watcher --config Release --target riwo.example.system.directory_watcher --parallel
./build-system-watcher/output/examples/system/directory_watcher
```

Windows 上使用 `directory_watcher.exe`。Visual Studio 多配置构建的程序位于 `output/examples/system/Release/`。如果使用共享库，请将对应的 `output/bin` 目录加入 `PATH`。

示例会报告两个变化并以状态码 0 退出。每次运行都会生成不同的路径。如果文件系统未能在两秒等待期内报告预期变化，示例会报告操作错误并以非零状态退出。

## 跟踪控制流程 <a name="control-flow"></a>

`directory_watcher<>::open()` 将 watcher 绑定到临时目录。第一次 `wait(2s)` 进行同步扫描，不需要运行 I/O context，因此会在启动异步操作前观察到文件创建。随后程序以 future 形式启动带两秒期限的 `wait()`，删除文件并调用 `context.run()` 投递通知。future 返回已删除文件的路径后，临时资源随作用域结束释放。

[System 模块概览](../modules/system-index.md) 介绍模块能力，[示例目录](../examples/catalog.md) 列出所有 System targets。
