Msgbus 的 `backends` 示例把二进制温度读数发送给网关。网关在告警状态变化时向本地控制域发布消息。

## 示例功能 <a name="what-it-does"></a>

默认的 `local` 模式在一个进程内传递遥测数据。`udp` 模式使用 IPv4 多播组 `239.255.71.83`，启动时选择可用的本地 UDP 端口，并通过第二个遥测参与者接收数据。程序打开套接字并发送多播数据报。多播回环允许传感器和接收端在同一主机上交换数据。网关逐个检查单字节读数，温度达到 30 °C 时触发告警，低于阈值时清除告警。源码位于 `examples/msgbus/backends.cpp` 和 `examples/msgbus/backends/`。

<!-- snippet:msgbus.backends.transport -->
[`examples/msgbus/backends.cpp`](../../../../examples/msgbus/backends.cpp)
<!-- /snippet -->

目标为 `riwo.example.msgbus.backends`，链接 `riwo.msgbus`，接受 `[local|udp]` 参数，默认值为 `local`。UDP 会通过主机所选接口发送多播流量，需要可用的 IPv4 多播和多播回环支持，防火墙或网络策略也可能阻止流量。

## 构建和运行 <a name="build-and-run"></a>

配置 Msgbus 和示例，然后构建目标：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.backends --parallel
./build-msgbus/output/examples/msgbus/backends local
```

要测试多播路径，请运行 `./build-msgbus/output/examples/msgbus/backends udp`。程序打开 UDP 套接字，向本地多播组发送数据报。面板收到两次告警状态变化后，程序以状态码 0 退出。预期输出先显示 `[panel] control/alarm/state = raised`，随后显示 `cleared`。

Windows 单配置构建使用 `build-msgbus/output/examples/msgbus/backends.exe local`，Visual Studio 的 Release 构建使用 `build-msgbus/output/examples/msgbus/Release/backends.exe local`。使用共享库时，将 `build-msgbus/output/bin` 或其 `Release` 子目录加入 `PATH`。只有在主机允许本地多播时才选择 `udp`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 检查传输参数并启动协程。`configure_udp()` 绑定临时 UDP 端口，将多播跳数设为 0。`run()` 打开遥测域和控制域的参与者，为网关和面板注册订阅，然后并行启动传感器的周期采样任务和面板的等待任务。网关解码字节载荷，检查温度是否越过阈值，仅在告警状态变化时发布消息。关闭所有订阅和参与者后，`verify()` 检查是否收到了全部预期读数。

[Msgbus 模块概览](../modules/msgbus-index.md) 介绍本地和 UDP 后端。[示例目录](../examples/catalog.md) 列出全部 Msgbus 目标。
