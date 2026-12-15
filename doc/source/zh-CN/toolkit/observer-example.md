`observer` 示例为编号为 1001 的观察者注册回调，投递一个值为 42 的事件，并在回调中停止默认事件循环。

## 示例功能 <a name="what-it-does"></a>

接收端订阅索引为 0 的事件。投递的任务触发通知后，回调打印收到的整数并调用 `riwo::exit()`。

<!-- snippet:toolkit.observer.trigger -->
[`examples/toolkit/observer.cpp`](../../../../examples/toolkit/observer.cpp)
<!-- /snippet -->

目标为 `riwo.example.toolkit.observer`，源码为 `examples/toolkit/observer.cpp`，依赖 `riwo.toolkit`。它不接受参数，也不会创建文件或网络连接。成功运行会输出 `Observer received 42` 并以状态码 0 退出。

## 构建和运行 <a name="build-and-run"></a>

构建并运行 Toolkit 示例：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.observer --parallel
./build-toolkit/output/examples/toolkit/observer
```

输出为 `Observer received 42`。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/observer.exe`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/observer.exe`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 创建 ID 为 1001 的 `observer<void(int)>` 接收端，并将回调绑定到索引 0。`riwo::post()` 将触发通知的任务放入默认执行上下文的队列。`riwo::exec()` 运行事件循环，直到回调调用 `riwo::exit()`。触发端和接收端使用相同的编译期签名与观察者 ID。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍事件和工具 API。[示例目录](../examples/catalog.md) 列出可运行示例。
