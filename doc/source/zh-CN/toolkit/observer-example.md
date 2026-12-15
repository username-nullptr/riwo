`observer` 示例为 observer ID 1001 注册回调，投递一个值为 42 的触发事件，并在回调中停止默认事件循环。

## 示例功能 <a name="what-it-does"></a>

receiver 订阅 trigger index 0。投递的任务会触发匹配的 observer 通知，通知回调输出收到的整数并调用 `riwo::exit()`：

<!-- snippet:toolkit.observer.trigger -->
[`examples/toolkit/observer.cpp`](../../../../examples/toolkit/observer.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.observer`，源码为 `examples/toolkit/observer.cpp`，依赖 `riwo.toolkit`。它不接受参数，也不会创建文件或网络连接。成功运行会输出 `Observer received 42` 并以状态码 0 退出。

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

`main()` 创建 ID 为 1001 的 `observer<void(int)>` receiver，并绑定回调 index 0。回调输出参数并请求事件循环退出。`riwo::post()` 在默认 execution context 上排入触发任务，`riwo::exec()` 运行该 context，直到回调调用 `riwo::exit()`。trigger 和 receiver 使用相同的编译期签名与 observer ID。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍事件和工具 API。[示例目录](../examples/catalog.md) 列出可运行示例。
