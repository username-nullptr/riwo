本教程将构建并运行 Msgbus 的 `simple` 示例。你会打开两个本地 participant，在两个 domain 中订阅 topic，发布消息并观察回调。

## 开始之前 <a name="before-you-start"></a>

准备支持 C++20 的工具链和 CMake 3.23 或更高版本，并在 Riwo 仓库根目录执行命令。`simple` 示例使用本地 backend，因此不需要 D-Bus 服务、支持组播的网络或第二个进程。Msgbus 默认不参与构建，需要显式启用。模块概览见 [Msgbus 模块](../modules/msgbus-index.md)。

## 阅读示例流程 <a name="example-workflow"></a>

每次发布都使用 [address](messaging-api.md#address) 指定域和主题。订阅回调收到 [message](messaging-api.md#message) 后，通过 `text()` 读取并打印文本。下面的代码摘自 `examples/msgbus/simple.cpp` 中的 `run()`。它展示 participant 打开后注册 domain、发布前先完成订阅，以及移除 domain 注册后关闭 participant 的顺序。

<!-- snippet:msgbus.publish-subscribe.flow -->
[`examples/msgbus/simple.cpp`](../../../../examples/msgbus/simple.cpp)
<!-- /snippet -->

## 步骤 <a name="steps"></a>

1. 使用 Msgbus 和示例选项配置一个干净的构建目录：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_MSGBUS=ON
```

2. 构建 `examples/CMakeLists.txt` 中声明的示例 target：

```sh
cmake --build build-msgbus --config Release --target riwo.example.msgbus.simple --parallel
```

3. 在仓库根目录运行可执行文件。Windows 使用下面带 `.exe` 的路径，Linux 和 macOS 则省略 `.exe`：

```sh
.\build-msgbus\output\examples\msgbus\simple.exe
```

```sh
./build-msgbus/output/examples/msgbus/simple
```

使用 Visual Studio 等多配置生成器时，请在 Windows 路径的 `msgbus` 和 `simple.exe` 之间加入 `Release`。

4. 按照 `examples/msgbus/simple.cpp` 中的调用顺序阅读流程。程序先打开默认 participant 和 `control` participant，再注册两个 domain，随后订阅默认 domain 的所有 topic 以及 `control/device/status`，最后向这两个地址各发布一条消息。订阅回调使用独立的 `io_context`，本地 backend 会将投递排入队列，`callbacks.poll()` 随后执行排队的回调。返回前，程序移除 domain 注册并关闭两个 participant。

## 验证结果 <a name="verify"></a>

程序以状态码 0 退出，并为两次发布各打印一行。回调的输出顺序可能变化：

```text
default/device/status = ready
control/device/status = enabled
```

如果需要跨进程 peer，请参考 [Msgbus 模块](../modules/msgbus-index.md) 中的 backend 示例。本教程的本地流程始终在同一进程内完成。

## 故障排除 <a name="troubleshooting"></a>

如果 CMake 找不到 `riwo.example.msgbus.simple`，请确认配置此构建目录时同时启用了 `RIWO_BUILD_MSGBUS` 和 `RIWO_BUILD_EXAMPLES`。如果目录缓存了之前的选项，请换用新的目录，例如 `build-msgbus`。

此示例不需要 D-Bus。D-Bus 是支持的 Unix 系统上的可选集成，可通过 `RIWO_MSGBUS_DBUS_SUPPORT` 单独选择。Windows 上使用共享库构建时，启动可执行文件前可能需要将 Riwo 输出目录中的 `bin` 加入 `PATH`。
