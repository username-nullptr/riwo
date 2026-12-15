Crypto 的 `algorithms` 示例会对字节序列计算摘要，对 Base64 数据进行编码和解码，验证 HMAC-SHA256 标签，并生成 UUID。

## 示例功能 <a name="what-it-does"></a>

程序会创建 SHA-1 和 SHA-256 摘要，执行 Base64 往返转换，计算并验证 HMAC-SHA256 标签，然后输出生成的 UUID。下面的代码展示了可运行源码中的摘要、编码和认证标签操作。

<!-- snippet:crypto.algorithms.hash-and-verify -->
[`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp)
<!-- /snippet -->

该 target 名为 `riwo.example.crypto.algorithms`，链接 `riwo.crypto`，不接受命令行参数，并将结果写入标准输出。HMAC 密钥是固定的演示值。[Crypto 教程](hash-encode-verify.md) 逐步说明操作和验证结果。

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录配置 Crypto 和示例，然后构建指定 target：

```sh
cmake -S . -B build-crypto-example -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-crypto-example --config Release --target riwo.example.crypto.algorithms --parallel
./build-crypto-example/output/examples/crypto/algorithms
```

Windows 上运行 `build-crypto-example/output/examples/crypto/algorithms.exe`。多配置生成器会将其放在 `build-crypto-example/output/examples/crypto/Release/`。使用共享库时，将对应的 `output/bin` 目录加入 `PATH`。

程序会输出 `SHA-1`、`SHA-256`、Base64 往返结果、HMAC 验证结果和 UUID，然后以状态码 0 退出。固定输入的摘要文本可重复，生成的 UUID 会随运行变化。

## 跟踪控制流程 <a name="control-flow"></a>

源码先使用消息字节更新 SHA-1 摘要，并输出其十六进制表示。随后分段计算 SHA-256，使用 Base64 编码和解码消息，并在使用解码结果前检查 optional 是否有值。接着计算 HMAC-SHA256 标签，使用 Base64URL 编解码，再验证完整的解码字节范围。最后生成并输出 UUID。

可运行源码是 [`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp)。[Crypto 模块概览](../modules/crypto-index.md) 介绍其依赖和功能。
