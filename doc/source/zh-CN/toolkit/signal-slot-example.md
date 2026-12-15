`signal_slot` 示例将一个自由函数和一个 lambda 连接到同类型 signal，发送两次信号，并在两次发送之间只断开自由函数对应的 slot。

## 示例功能 <a name="what-it-does"></a>

signal 携带整数和标签。第一次发送会按连接顺序调用两个 slot。断开 `print_value` 后，第二次发送只调用 lambda：

<!-- snippet:toolkit.signal-slot.connect -->
[`examples/toolkit/signal_slot.cpp`](../../../../examples/toolkit/signal_slot.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.signal_slot`，源码为 `examples/toolkit/signal_slot.cpp`，依赖 `riwo.toolkit`。程序不接受参数，也没有文件或网络副作用。输出为：

```text
free function received 42
lambda received answer = 42
lambda received remaining slot = 7
```

## 构建和运行 <a name="build-and-run"></a>

配置 Toolkit 示例，构建 signal 目标并运行：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.signal_slot --parallel
./build-toolkit/output/examples/toolkit/signal_slot
```

程序输出上述三行后以状态码 0 退出。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/signal_slot.exe`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/signal_slot.exe`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 创建 `signal<void(int, std::string_view)>`，连接自由函数和 lambda，然后发送 `(42, "answer")`。两个 slot 会收到相同参数。`disconnect(print_value)` 移除匹配的自由函数 slot。下一次以 `(7, "remaining slot")` 调用 signal 时，只会调用仍连接的 lambda。这个局部 signal 在 `main()` 生命周期内持有这些连接。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍 Toolkit 工具。[示例目录](../examples/catalog.md) 列出相关可执行示例。
