本教程使用 `riwo.example.crypto.algorithms` 目标对消息进行哈希、Base64 往返编码，并验证 HMAC-SHA256 标签。

## 开始之前 <a name="before-you-start"></a>

使用支持 C++20 的编译器和 CMake 3.23 或更高版本。配置 Riwo 时启用 `RIWO_BUILD_CRYPTO=ON` 和 `RIWO_BUILD_EXAMPLES=ON`。聚合头文件为 `<riwo/crypto.h>`。[Crypto 模块概览](../modules/crypto-index.md)介绍了组件及其 [Core](../modules/core-index.md) 依赖。

## 操作步骤 <a name="steps"></a>

1. 创建 `riwo::crypto::sha1` 对象并追加消息字节，调用 `finalize().hex()` 输出十六进制摘要。
2. 使用两次 `append()` 增量构建 SHA-256 摘要，然后完成计算。
3. 使用 [base64_encode()](base64-api.md#encode-text) 编码消息，用 [base64_decode()](base64-api.md#decode) 解码，并在使用解码值前检查 optional 结果。
4. 使用 `hmac_sha256()` 生成 HMAC-SHA256 标签，用 [base64url_encode()](base64-api.md#url-encode-bytes) 编码，用 [base64url_decode()](base64-api.md#url-decode) 解码，再将完整字节范围传给 `hmac_sha256_verify()`。
5. 使用 `uuid::generate()` 生成 UUID，并输出其字符串表示。

[`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp) 中完整的 `main()` 实现如下：

<!-- snippet:crypto.algorithms.hash-and-verify -->
[`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp)
<!-- /snippet -->

对文本进行哈希时应明确消息编码，并由应用程序负责密钥的控制。

## 验证结果 <a name="verify"></a>

配置并构建示例目标：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.crypto.algorithms
./build/output/examples/crypto/algorithms
```

Windows 单配置构建使用 `build/output/examples/crypto/algorithms.exe`，Visual Studio 的 Release 构建使用 `build/output/examples/crypto/Release/algorithms.exe`。使用共享库时，将 `build/output/bin` 或其 `Release` 子目录加入 `PATH`。输出会包含 `SHA-1:`、`SHA-256:`、Base64 往返结果、`Verified HMAC-SHA256 tag (Base64URL):` 和生成的 `UUID:`。

## 排查问题 <a name="troubleshooting"></a>

如果 CMake 没有定义该目标，请启用 `RIWO_BUILD_CRYPTO` 和 `RIWO_BUILD_EXAMPLES` 后重新配置。如果解码没有返回值，请在解引用 optional 结果前检查编码输入。如果 HMAC 验证失败，请确认使用了相同的密钥、消息和完整的解码标签字节。Windows 共享库构建无法找到 Riwo DLL 时，请检查 `PATH` 是否包含当前配置的运行库目录。
