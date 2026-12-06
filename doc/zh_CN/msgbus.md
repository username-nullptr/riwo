# 消息总线

[入门手册](README.md) · [English](../en/msgbus.md)

配置 `RIWO_BUILD_MSGBUS=ON`，引入 `<riwo/msgbus.h>` 并链接 `Riwo::msgbus`。消息按域内的 Topic 寻址，传输内容是字节。Participant 持有域，每个域使用一个后端。

## 观察消息从发布到回调

~~~mermaid
sequenceDiagram
    participant P as 发布者
    participant D as 域
    participant S as 订阅者
    S->>D: 订阅 device/status
    D-->>S: 注册完成
    P->>D: 发布 ready
    D->>S: 消息进入回调队列
    S->>S: 读取来源和文本
~~~

先用 local 后端，收发双方使用同一个域对象。在[启用示例](build.md)的构建中执行：

~~~sh
cmake --build build --config Release --target riwo.example.msgbus.simple
./build/output/examples/msgbus/simple
~~~

输出 `default/device/status = ready` 和 `control/device/status = enabled`。两笔发布使用相同 Topic，由地址中的域名选择不同域。简化 API 通过 `set_domain` 建立进程内名称查找。 [示例源码](../../examples/msgbus/simple.cpp)

## 直接操作 participant

在运行中的上下文里，用协程依次打开、注册、发布、关闭。仓库中的完整示例分别驱动总线和回调执行器。

1. 创建 participant，等待 `bus.open(riwo::use_awaitable)`。
2. 向 `bus.subscribe` 传入 Topic、消息处理器和 `riwo::use_awaitable`。接收期间保留成功返回的订阅句柄。
3. 用 `bus.publisher(topic)` 获取发布者并检查 expected 结果，再等待 `publisher.publish("ready", riwo::use_awaitable)`。在处理器中从 `message::source` 取来源，用 `message::text()` 查看载荷。之后还要用数据时，保留消息或复制字节。
4. 业务依赖回调完成时，单独观察该回调。发布回执表示约定的投递进度。保持执行器运行，直到订阅和 participant 关闭。

| 现象 | 检查 |
| --- | --- |
| 回调始终没运行 | 是否使用同一个已打开的 local 域、匹配 Topic、等待了注册，以及回调执行器是否运转。 |
| 关闭一直等待 | 回调执行器能否收尾，同步等待方是否占用了收尾依赖的 strand。 |
| 新订阅者需要读取当前状态 | 用 Topic 状态层刷新已确认视图。普通发布向当前接收者发送事件。 |

需要体验状态同步时，构建 `riwo.example.msgbus.topic_state` 并运行 `topic_state local`。可观察两个副本基于同一版本编辑产生的冲突。 [Topic 状态示例](../../examples/README.md#msgbus) · [投递、UDP 与持久化进阶](advanced/msgbus.md)
