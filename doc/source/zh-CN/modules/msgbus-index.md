Msgbus 提供基于主题的消息传递，并支持本地参与者和可用后端之间的主题状态副本。

## 概览 <a name="overview"></a>

Msgbus 依赖 [Core](core-index.md)，通过 `RIWO_BUILD_MSGBUS=ON` 显式启用。组件名为 `msgbus`，导出目标为 `Riwo::msgbus`，聚合头文件为 `<riwo/msgbus.h>`。实现提供本地和 UDP 后端。受支持的 Unix 系统上存在相应开发包时，可自动检测可选的 D-Bus 集成。

## 使用 Msgbus <a name="behavior"></a>

`simple` 示例注册 domain 和 participant，并演示发布与订阅。`local` 在进程内总线上组合协作模块。`backends` 演示本地或 UDP 传递方式下的遥测与网关流程。`topic_state` 演示权威状态、独立副本、编辑冲突、rebase 和后加入的参与者。可浏览[Msgbus 示例源码](../../../../examples/msgbus/)，并通过[CMake 选项参考](../cmake/options-reference.md)配置后端支持。

应根据进程边界和部署需求选择后端。UDP 示例使用 IPv4 multicast，需要多播回环或网络支持。显式启用 D-Bus 时，需要受支持的 Unix 平台、pkg-config 和 D-Bus 1.10 或更新版本。消息顺序、投递保证、对象生命周期和主题状态冲突规则应查阅具体 API 契约。可查阅[消息值与发布回执](../msgbus/messaging-api.md)了解声明及用法。在[Msgbus API 索引](../reference/api-index-msgbus.md)中可查找公开符号及其参考页。

[simple 示例 walkthrough](../msgbus/simple.md) 讲解本地发布订阅流程。[示例目录](../examples/catalog.md) 列出全部 Msgbus targets 和源文件。

## 相关页面 <a name="related"></a>

- [Core 模块](core-index.md) 介绍 Msgbus 使用的执行功能。
- [构建并安装 Riwo](../getting-started/build-install.md) 介绍通用构建和安装流程。
- [CMake 选项和组件](../cmake/options-reference.md) 记录 Msgbus 开关和 D-Bus 检测行为。
