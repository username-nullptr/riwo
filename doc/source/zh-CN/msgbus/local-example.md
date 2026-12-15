Msgbus 的 `local` 示例在同一个进程内总线和工作线程池上组合 operator、fan、dashboard 和 audit subscriber。

## 示例功能 <a name="what-it-does"></a>

入口启动一个 I/O 线程和三个回调工作线程，打开 `workshop` participant，启动四个协作角色，等待三轮命令和状态更新，最后关闭总线。operator 只有收到预期状态后才会进入下一轮。实现分布在 `examples/msgbus/local.cpp` 和 `examples/msgbus/local/`。

<!-- snippet:msgbus.local.workflow -->
[`examples/msgbus/local.cpp`](../../../../examples/msgbus/local.cpp)
<!-- /snippet -->

target 为 `riwo.example.msgbus.local`，链接 `riwo.msgbus`，不接受参数。它使用本地后端，因此不需要外部服务或网络。

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录使用干净的构建目录启用 Msgbus 和示例，然后构建并运行目标：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.local --parallel
./build-msgbus/output/examples/msgbus/local
```

Windows 上运行 `build-msgbus/output/examples/msgbus/local.exe`。多配置生成器会在可执行文件路径中加入 `Release`。使用共享库时，将对应的 `output/bin` 目录加入 `PATH`。

程序在完成三次切换后以状态码 0 退出。输出包含 `[operator]`、`[fan]`、`[dashboard]` 和 `[audit]` 行。工作线程上的回调可能交错显示，但每条命令都会等待对应的 fan 状态。

## 跟踪控制流程 <a name="control-flow"></a>

`local.cpp` 管理 I/O context、工作线程池、participant 和任务完成 future。`operator.cpp` 发布可靠的 toggle 命令，并等待对应状态后再继续。`fan.cpp` 处理命令并发布新状态。`dashboard.cpp` 订阅状态 topic，`audit.cpp` 订阅所有 topic。两个观察者收到预期数量的更新后完成，入口随后关闭 participant。

[Msgbus 模块概览](../modules/msgbus-index.md) 介绍后端选择。[发布订阅教程](publish-subscribe.md) 讲解单进程 participant 工作流。
