`topic_state` 示例模拟一个风扇配置 authority，以及两个编辑版本化配置的 panel。默认模式会运行确定性的进程内流程。

## 示例功能 <a name="what-it-does"></a>

本地模式从 30% 的风扇配置开始，让两个 replica 基于同一版本分别创建草稿。第一个草稿提交后，第二个 replica 会观察到冲突并保留本地草稿，然后 rebase 并提交。随后加入的 replica 会刷新并获得最新值。入口中的角色和参数分派如下：

<!-- snippet:msgbus.topic-state.roles -->
[`examples/msgbus/topic_state.cpp`](../../../../examples/msgbus/topic_state.cpp)
<!-- /snippet -->

target 为 `riwo.example.msgbus.topic_state`，由 `examples/msgbus/topic_state.cpp` 和 `examples/msgbus/topic_state/` 中的源码构建，并链接 `riwo.msgbus`。程序默认使用本地 backend。不带参数或指定 `local` 时运行本地模式。可选的 `[device|panel <id>]` 角色使用 UDP，并等待终端输入。`device` 等待按 Enter 退出，`panel <id>` 接受 `set <0-100>`、`commit`、`rebase`、`resolve` 和 `quit` 命令。

## 构建和运行 <a name="build-and-run"></a>

配置 Msgbus 和示例，然后构建并运行默认的确定性流程：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.topic_state --parallel
./build-msgbus/output/examples/msgbus/topic_state
```

本地运行以状态码 0 退出，并输出版本、冲突后保留的 60% 草稿，以及迟加入 panel 的当前值。它通过进程内 backend 运行。

Windows 单配置构建使用 `build-msgbus/output/examples/msgbus/topic_state.exe`，Visual Studio 的 Release 构建使用 `build-msgbus/output/examples/msgbus/Release/topic_state.exe`。使用共享库时，将 `build-msgbus/output/bin` 或其 `Release` 子目录加入 `PATH`。

交互角色需要在可互通 IPv4 multicast 的主机上运行两个进程。它们使用 multicast group `239.255.71.83`、UDP 端口 `57183` 和 multicast loopback。先启动 device，再使用唯一 replica ID 连接 panel：

```sh
./build-msgbus/output/examples/msgbus/topic_state device
./build-msgbus/output/examples/msgbus/topic_state panel panel-a
```

按 Enter 停止 device，输入 `quit` 退出 panel。两个进程都使用 backend 默认的 multicast 设置。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 检查角色参数并启动一个 I/O runner。所有角色都使用 `topic-state-example` domain。只有非本地模式才选择 UDP。程序打开 participant 后分派到脚本化示例或交互角色，最后关闭总线。本地模式下，`run_local_demo()` 创建 authority 和两个 replica，通过五秒超时检查应用确认，并断言预期的冲突和 rebase 结果。device 模式下，`open_fan()` 验证 0 到 100 的单字节速度值，并立即报告应用结果。panel 模式下，replica 刷新快照，并将每个终端命令映射为草稿、提交、rebase 或结果查询操作。

[Msgbus 模块概览](../modules/msgbus-index.md) 介绍传输层。[发布订阅教程](publish-subscribe.md) 介绍 participant 和 topic。
