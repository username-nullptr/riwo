Toolkit 提供应用程序常用工具，包括日志、参数解析、INI 数据、类型化配置、模块生命周期、observer 以及信号和槽。

## 概览 {#overview}

Toolkit 依赖 [Core]({{page:module.core}})，默认关闭。设置 `RIWO_BUILD_TOOLKIT=ON` 启用。它导出 `Riwo::toolkit` 并提供 `<riwo/toolkit.h>`。默认构建使用仓库内的 spdlog。设置 `RIWO_USE_BUNDLED_SPDLOG=OFF` 可选择外部包。`config` 示例还需要 [System]({{page:module.system}})。

## 使用 Toolkit {#behavior}

现有示例涵盖参数解析、INI 值、日志、结构化日志、observer、信号与槽、模块生命周期和类型化配置。请查看[Toolkit 示例源码]({{repo:examples/toolkit/}})。配置时设置 `RIWO_BUILD_TOOLKIT=ON`；构建配置示例时还需启用 `RIWO_BUILD_SYSTEM=ON`。提供方设置见[CMake 选项参考]({{page:cmake.options}})。

配置查找优先级、模块启动与停止顺序、回调执行和 observer 生命周期均由具体公共类型规定。可查阅{{page:api.toolkit.configuration}}了解声明及用法。在{{page:api.index.toolkit}}中可查找公开符号及其参考页。

[参数解析示例 walkthrough]({{page:toolkit.example.args-parser}}) 讲解全局选项和命令专属选项。[示例目录]({{page:examples.catalog}}) 列出所有 Toolkit targets，并标明 `config` 还依赖 [System]({{page:module.system}})。

## 相关页面 {#related}

- {{page:module.core}} 介绍 Core 依赖。
- {{page:getting-started.build-install}} 介绍通用构建和安装流程。
- {{page:cmake.options}} 列出 Toolkit 构建开关和 spdlog 提供方。
