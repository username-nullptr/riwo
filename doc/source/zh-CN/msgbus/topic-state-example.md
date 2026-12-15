`topic_state` 示例模拟一个管理风扇配置的权威端和两个编辑配置的面板。配置带有版本号，默认模式在同一进程内按固定顺序演示编辑冲突的处理过程。

## 示例功能 <a name="what-it-does"></a>

本地模式下，风扇初始转速为 30%。两个副本基于同一版本分别创建草稿。第一个副本提交后，第二个副本检测到冲突，保留本地草稿，改用最新版本作为基准后再次提交。稍后加入的副本刷新状态即可获取最新值。入口函数按角色和参数选择运行方式。

<!-- snippet:msgbus.topic-state.roles -->
[`examples/msgbus/topic_state.cpp`](../../../../examples/msgbus/topic_state.cpp)
<!-- /snippet -->

目标为 `riwo.example.msgbus.topic_state`，由 `examples/msgbus/topic_state.cpp` 和 `examples/msgbus/topic_state/` 中的源码构建，并链接 `riwo.msgbus`。程序默认使用本地后端。不带参数或指定 `local` 时运行本地模式。可选的 `[device|panel <id>]` 角色使用 UDP，并等待终端输入。`device` 等待按 Enter 退出，`panel <id>` 接受 `set <0-100>`、`commit`、`rebase`、`resolve` 和 `quit` 命令。

## 构建和运行 <a name="build-and-run"></a>

配置 Msgbus 和示例，然后构建并运行默认的确定性流程：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.topic_state --parallel
./build-msgbus/output/examples/msgbus/topic_state
```

本地运行以状态码 0 退出，并输出版本、冲突后保留的 60% 草稿，以及稍后加入的面板收到的当前值。本地模式使用进程内后端。

Windows 单配置构建使用 `build-msgbus/output/examples/msgbus/topic_state.exe`，Visual Studio 的 Release 构建使用 `build-msgbus/output/examples/msgbus/Release/topic_state.exe`。使用共享库时，将 `build-msgbus/output/bin` 或其 `Release` 子目录加入 `PATH`。

要使用交互模式，请在支持 IPv4 多播互通的主机上运行两个进程。它们使用多播组 `239.255.71.83`、UDP 端口 `57183` 和多播回环。先启动设备端，再用唯一的副本 ID 连接面板。

```sh
./build-msgbus/output/examples/msgbus/topic_state device
./build-msgbus/output/examples/msgbus/topic_state panel panel-a
```

在设备端按 Enter 停止程序，在面板中输入 `quit` 退出。两个进程都使用后端默认的多播设置。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 检查角色参数并启动 I/O 线程。所有角色都使用 `topic-state-example` 域，只有交互模式使用 UDP。程序打开参与者后运行本地演示或交互角色，最后关闭总线。本地模式下，`run_local_demo()` 创建权威端和两个副本，最多等待五秒以确认配置已应用，并检查冲突和更新草稿基准后的结果。设备模式下，`open_fan()` 验证取值为 0 到 100 的单字节转速，并立即报告应用结果。面板模式下，副本刷新快照，并根据终端命令编辑草稿、提交更改、更新草稿基准或查询结果。

[Msgbus 模块概览](../modules/msgbus-index.md) 介绍传输层。[发布订阅教程](publish-subscribe.md) 介绍参与者和主题。
