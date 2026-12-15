Crypto 模块提供面向字节数据的哈希、消息认证、编码、随机数和 UUID 工具。

## 概览 {#overview}

Crypto 提供 SHA-1、SHA-256、HMAC-SHA256、Base64 与 Base64URL 操作、安全随机字节和 UUID 类型。它依赖 [Core]({{page:module.core}})，默认通过 `RIWO_BUILD_CRYPTO=ON` 启用，并导出 `Riwo::crypto` 目标。可包含聚合头文件 `<riwo/crypto.h>`，也可以选择 `<riwo/crypto/...>` 下的具体头文件。

## 使用 Crypto {#behavior}

配置时设置 `-DRIWO_BUILD_CRYPTO=ON` 并链接 `crypto` 组件。`riwo.example.crypto.algorithms` 示例展示哈希、增量 SHA-256、Base64 往返、HMAC 生成与验证以及 UUID 生成。可查看[Crypto 示例源码]({{repo:examples/crypto/algorithms.cpp}})。

密码学函数处理的是字节，因此应用程序应明确哈希或认证前的文本编码方式。密钥应由应用程序妥善管理，比较认证标签时应使用相应 API 提供的恒定时间验证方式。[哈希、编码并验证数据教程]({{page:crypto.hash-encode-verify}})会带你运行 algorithms 示例。可查阅{{page:api.crypto.base64}}了解声明及用法。在{{page:api.index.crypto}}中可查找公开符号及其参考页。

[算法示例 walkthrough]({{page:crypto.example.algorithms}}) 讲解可运行 target。[示例目录]({{page:examples.catalog}}) 将当前示例 target 映射到源文件。

## 相关页面 {#related}

- {{page:getting-started.build-install}} 介绍如何构建和安装 Crypto。
- {{page:cmake.options}} 列出 `RIWO_BUILD_CRYPTO` 选项和默认值。
- {{page:module.core}} 介绍共享的 Core 依赖。
