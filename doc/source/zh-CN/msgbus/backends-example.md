Msgbus 的 `backends` 示例将二进制温度读数传给 gateway，再向本地 control domain 发布告警状态变化。

## 示例功能 <a name="what-it-does"></a>

默认的 `local` 模式在单个进程中路由遥测数据。可选的 `udp` 模式使用 IPv4 multicast group `239.255.71.83`，启动时选择一个可用本地 UDP 端口，并使用第二个 telemetry participant 接收数据。multicast loopback 设置允许 sensor 和 receiver 在同一主机交换数据。UDP 模式会打开 socket 并发送 multicast datagram。gateway 检查每个单字节读数，温度达到 30 C 时触发告警，低于阈值时清除告警。源码分布在 `examples/msgbus/backends.cpp` 和 `examples/msgbus/backends/`。

<!-- snippet:msgbus.backends.transport -->
[`examples/msgbus/backends.cpp`](../../../../examples/msgbus/backends.cpp)
<!-- /snippet -->

target 为 `riwo.example.msgbus.backends`，链接 `riwo.msgbus`，接受 `[local|udp]` 参数，默认值为 `local`。UDP 会通过主机所选接口发送 multicast 流量，需要可用的 IPv4 multicast 和多播回环支持，防火墙或网络策略也可能阻止流量。

## 构建和运行 <a name="build-and-run"></a>

配置 Msgbus 和示例，然后构建目标：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.backends --parallel
./build-msgbus/output/examples/msgbus/backends local
```

要测试多播路径，运行 `./build-msgbus/output/examples/msgbus/backends udp`。程序会打开 UDP socket，向本地 multicast group 发送 datagram，并在 panel 收到两次告警状态变化后以状态码 0 退出。预期输出包括 `[panel] control/alarm/state = raised`，随后是 `cleared`。

Windows 单配置构建使用 `build-msgbus/output/examples/msgbus/backends.exe local`，Visual Studio 的 Release 构建使用 `build-msgbus/output/examples/msgbus/Release/backends.exe local`。使用共享库时，将 `build-msgbus/output/bin` 或其 `Release` 子目录加入 `PATH`。只有在主机允许本地多播时才选择 `udp`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 检查传输参数并启动协程工作流。`configure_udp()` 绑定临时 UDP 端口，并将 multicast hops 设为 0。`run()` 打开 telemetry 和 control participant，安装 gateway 与 panel 订阅，然后并行运行周期 sensor 和 panel 等待任务。gateway 解码字节负载、检测阈值变化，并且只在告警状态切换时发布消息。关闭所有订阅和 participant 后，`verify()` 检查是否收到了全部预期读数。

[Msgbus 模块概览](../modules/msgbus-index.md) 介绍本地和 UDP 后端。[示例目录](../examples/catalog.md) 列出全部 Msgbus targets。
