System 模块提供面向操作系统的服务，包括路径、环境信息、临时资源、进程、文件锁、目录通知和动态库。

## 概览 {#overview}

System 依赖 [Core]({{page:module.core}})，默认通过 `RIWO_BUILD_SYSTEM=ON` 启用。组件名为 `system`，导出目标为 `Riwo::system`，聚合头文件为 `<riwo/system.h>`。该目标会在需要时添加平台系统库依赖。

## 使用 System {#behavior}

配置时设置 `-DRIWO_BUILD_SYSTEM=ON` 并链接 `system` 组件。现有示例涵盖环境变量、路径、临时文件和目录、文件锁、目录监视、动态库加载，以及不同输入输出方式的子进程。请参阅[System 示例源码]({{repo:examples/system/}})。

临时资源和子进程都有明确的生命周期。应遵循所属类型的析构和停止契约，并在启动外部程序时处理不同平台的命令差异。[HTTP]({{page:module.http}}) 除 [Crypto]({{page:module.crypto}}) 外还依赖 System。[捕获子进程输出教程]({{page:system.capture-child-process}})演示了受限 stdout 和 stderr 捕获。可查阅{{page:api.system.environment}}了解声明及用法。在{{page:api.index.system}}中可查找公开符号及其参考页。

[子进程标准输入输出示例]({{page:system.example.process-stdio}}) 演示向子进程写入 stdin、发送 EOF 并读取重定向的 stdout。[示例目录]({{page:examples.catalog}}) 列出所有 System targets，包括动态库 fixture 依赖项。

## 相关页面 {#related}

- {{page:getting-started.build-install}} 介绍如何配置和安装 System。
- {{page:cmake.options}} 列出 `RIWO_BUILD_SYSTEM` 选项和模块依赖。
- {{page:module.core}} 介绍 System 操作使用的执行层。
