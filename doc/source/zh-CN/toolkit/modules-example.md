`modules` 示例注册三个有依赖关系的启动模块和清理回调，输出依赖图，按依赖顺序初始化模块，随后执行关闭流程。

## 示例功能 <a name="what-it-does"></a>

`foundation` 依赖一个只有清理回调的 `logs` 模块，`cache` 依赖 `foundation`，`api` 依赖 `cache`。默认运行会初始化所有模块并执行停止流程。传入 `--fail-api` 会让最后一个 initializer 失败，模块管理器随后报告启动失败并回滚已初始化模块：

<!-- snippet:toolkit.modules.lifecycle -->
[`examples/toolkit/modules/main.cpp`](../../../../examples/toolkit/modules/main.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.modules`。源码包括 `examples/toolkit/modules/main.cpp`、`foundation.cpp`、`cache.cpp` 和 `api.cpp`。它链接 `riwo.toolkit`，接受不带参数或 `--fail-api`。程序不会创建文件或网络连接。正常运行返回 0，失败演示会在回滚后返回 1。传入其他参数会显示用法并返回 2。

## 构建和运行 <a name="build-and-run"></a>

构建 Toolkit 示例并运行正常的启动和关闭流程：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.modules --parallel
./build-toolkit/output/examples/toolkit/modules
```

输出以 `Registered module graph:` 开始，并包含 `All modules initialized` 和 `All modules stopped`。注册的回调按 `foundation`、`cache`、`api` 顺序报告初始化，清理时按反向依赖顺序执行。即使没有为 `logs` 注册 initializer，其清理回调仍会刷新 `Riwo.Toolkit` logger。

运行 `./build-toolkit/output/examples/toolkit/modules --fail-api` 可查看回滚路径。程序会向 stderr 输出启动失败并返回状态码 1。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/modules.exe --fail-api`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/modules.exe --fail-api`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

注册宏会在 `main()` 前执行，根据声明的 parent 依赖构建图并注册可选的反初始化回调。`main()` 检查唯一可选 flag 并输出 `modules::sprint()`。`do_init(argc, argv)` 将进程参数传递给 initializer，并返回失败、未注册模块、被阻塞子项和回滚信息。初始化成功后，`do_stop()` 执行清理并报告清理失败或 busy 状态。`--fail-api` 让 initializer 返回 false，触发回滚并跳过正常关闭流程。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍模块生命周期工具。[示例目录](../examples/catalog.md) 列出其他 Toolkit targets。
