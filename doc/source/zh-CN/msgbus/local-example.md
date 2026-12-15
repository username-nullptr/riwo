Msgbus 的 `local` 示例演示操作员、风扇、仪表盘和审计订阅者如何共用进程内消息总线和工作线程池。

## 示例功能 <a name="what-it-does"></a>

程序启动一个 I/O 线程和三个回调工作线程，打开 `workshop` 参与者，再启动四个角色。操作员每发出一条命令，都要等到风扇返回预期状态才会发出下一条。三轮命令和状态更新完成后，程序关闭总线。源码位于 `examples/msgbus/local.cpp` 和 `examples/msgbus/local/`。

<!-- snippet:msgbus.local.workflow -->
[`examples/msgbus/local.cpp`](../../../../examples/msgbus/local.cpp)
<!-- /snippet -->

目标为 `riwo.example.msgbus.local`，链接 `riwo.msgbus`，不接受参数。它使用本地后端，因此不需要外部服务或网络。

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录使用干净的构建目录启用 Msgbus 和示例，然后构建并运行目标：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.local --parallel
./build-msgbus/output/examples/msgbus/local
```

Windows 上运行 `build-msgbus/output/examples/msgbus/local.exe`。多配置生成器会在可执行文件路径中加入 `Release`。使用共享库时，将对应的 `output/bin` 目录加入 `PATH`。

程序在完成三次切换后以状态码 0 退出。输出包含 `[operator]`、`[fan]`、`[dashboard]` 和 `[audit]` 行。工作线程上的回调可能交错显示，但每条命令都会等待对应的风扇状态。

## 跟踪控制流程 <a name="control-flow"></a>

`local.cpp` 管理 I/O 上下文、工作线程池和参与者，并跟踪任务是否完成。`operator.cpp` 可靠地发布切换命令，收到对应状态后才继续。`fan.cpp` 处理命令并发布新状态。`dashboard.cpp` 订阅状态主题，`audit.cpp` 订阅所有主题。两个观察者都收到预期数量的更新后，主程序关闭参与者。

[Msgbus 模块概览](../modules/msgbus-index.md) 介绍后端选择。[发布订阅教程](publish-subscribe.md) 讲解单进程参与者工作流。
