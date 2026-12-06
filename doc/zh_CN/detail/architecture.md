# V2 模块和安装包架构

[设计与实现](README.md) · [English](../../en/detail/architecture.md)

## 链接关系

~~~mermaid
flowchart LR
    Core["riwo.core"] --> Asio
    Coro["riwo.coro"] --> Core
    System["riwo.system"] --> Core
    Crypto["riwo.crypto"] --> Core
    Msgbus["riwo.msgbus"] --> Core
    Toolkit["riwo.toolkit"] --> Core
    Toolkit --> spdlog
    HTTP["riwo.http"] --> Crypto
    HTTP --> System
    WebSocket["riwo.websocket"] --> HTTP
    WebSocket --> Crypto
~~~

箭头指向依赖。Core 提供通用 Asio 类型和 I/O 发起规则。协程在其上实现挂起式同步。System 提供操作系统服务，Crypto 提供基础算法。HTTP 在基础层之上组织引擎、传输和会话。WebSocket 复用 HTTP 协商和双工通道。Msgbus 与 Toolkit 均依赖 Core，可脱离这两个网络协议模块构建。

## 配置、构建和导出

1. 顶层项目声明版本 2.0.0 和 C++20。平台配置检查工具链，确定源文件平台后缀以及静态或共享库默认值，再处理模块开关。
2. 第三方 CMake 解析 Asio 和 spdlog 的来源。Core 编译所选 Asio 实现。OpenSSL 和 liburing 能力通过对应的链接及编译接口传播。HTTP 探测 nghttp2 的现代和兼容 API，启用后导出相容的引擎。
3. 添加模块前先生成 Core 能力头文件。HTTP 和 WebSocket 为各自的可选能力生成头文件。通过模块目标获取匹配的公开编译定义和头文件。
4. `add_project` 定义 `riwo.<module>`，设置导出名，并创建源码树别名 `Riwo::<module>`。各模块声明依赖、安装公开接口和所需模板实现。HTTP 在配置期检查协议层的 include 方向。
5. 确定目标及依赖来源后生成安装包配置。`RiwoConfig.cmake` 检查请求的组件，恢复导出目标所需的外部依赖。版本文件要求主版本和次版本一致。消费项目应使用同一次安装的导出目标和头文件。

[顶层构建](../../../CMakeLists.txt) · [选项](../../../cmake/options.cmake) · [依赖探测](../../../cmake/dependencies.cmake) · [目标创建](../../../cmake/project.cmake) · [导出](../../../cmake/provider.cmake) · [包配置模板](../../../cmake/RiwoConfig.cmake.in)

## 依赖来源与安装后的链接闭包

| 配置输入 | 源码树及安装结果 |
| --- | --- |
| 随库 standalone Asio | Riwo 的 Asio 目标公开随库头文件和相关定义，由 Core 编译 Asio 实现。安装提供匹配的头文件和目标。 |
| 外部 standalone Asio 或 Boost.Asio | 配置期解析包目标或头文件位置，并按需探测 standalone 版本的 token 接口。安装包重建选定来源，使消费方声明与 Core 一致。 |
| Toolkit 与 spdlog | Toolkit 编译实现适配层。头文件和编译接口跟随已配置的 spdlog 来源。消费方需要 Toolkit 时，安装包解析外部 spdlog。 |
| HTTP/2 | HTTP 模块探测 nghttp2 API 并发布实际能力。静态 HTTP 需要下游链接 nghttp2，安装包按配置时记录的来源恢复。 |
| 压缩与 TLS | 开启压缩时解析 zlib，静态消费项目需要相关私有链接依赖。OpenSSL 有独立的链接闭包，探测可以为元数据不完整的静态 OpenSSL 添加所需的 zlib 依赖。 |

包配置先处理必需组件是否存在，再查找外部依赖，使缺失模块的错误保持明确。版本文件及能力头由配置生成，导出目标携带编译接口和传递链接依赖。复现构建或排查消费项目时，这些生成结果一起使用。

[依赖目标](../../../3rd_party/CMakeLists.txt) · [能力探测](../../../cmake/dependencies.cmake) · [安装包选项](../../../cmake/provider.cmake) · [消费项目依赖重建](../../../cmake/RiwoConfig.cmake.in)

## 源码边界

从 `riwo/` 下的模块公开头文件或按构建选项汇总的 `<riwo.h>` 进入。模块内 `detail/` 保存适配器、状态对象和模板实现。模板依赖的内部头文件也可能被安装。应用从对应的公开声明接入。

## 验证

| 场景 | 预期行为 |
| --- | --- |
| 模块组合缺少必需依赖 | 在选择能力阶段报告错误。 |
| HTTP/2 能力不可用或被禁用 | 按 AUTO、ON 或 OFF 策略处理，生成头文件反映实际结果。 |
| 消费项目请求安装组件 | 优先报告缺失的必需组件，可用目标使用选定来源完成链接。 |
| 静态安装包带外部私有链接依赖 | 消费项目根据记录的来源和能力恢复实际链接依赖。 |

功能、压力、模糊及性能配置分别验证不同运行时行为。构建和安装测试覆盖上述配置及消费边界。 [CMake 测试](../../../test/cmake/CMakeLists.txt) · [安装包消费项目](../../../test/cmake/consumer/) · [测试手册](../../../test/README.md)

[用户构建配置](../advanced/build.md)
