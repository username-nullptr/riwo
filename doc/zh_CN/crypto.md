# 密码学

[入门手册](README.md) · [English](../en/crypto.md)

链接 `Riwo::crypto` 并引入 `<riwo/crypto.h>`。模块默认开启。多数操作接收字符串或字节缓冲区。

## 按所需结果选接口

| 需求 | 使用 | 得到 |
| --- | --- | --- |
| 用文本显示或传输二进制 | Base64 或 Base64URL | 编码字符串，解码时检查 optional 再使用字节。 |
| 计算内容摘要 | SHA-256 | 32 字节摘要，可格式化为十六进制或 Base64。 |
| 通过共享密钥认证一组字节 | HMAC-SHA256 | 32 字节标签，校验时用相同密钥和原始字节。 |
| 为记录分配标识 | UUID | 可解析的版本化标识，例如随机 v4。 |
| 填充机密数据或 nonce 缓冲区 | `secure_random_bytes` | 写入的字节和需要检查的 expected 结果。 |

## 编码字节并读取摘要

~~~mermaid
flowchart TB
    Input["原始字节 abc"] --> Text["Base64 文本 YWJj"]
    Text --> Decode{"解码成功？"}
    Decode -->|成功| Digest["对恢复的字节计算摘要"]
    Decode -->|失败| Error["报告无效输入"]
~~~

以下程序打印 `YWJj`，再打印 `abc` 的 SHA-256 摘要，开头是 `ba7816bf`。读取摘要后仍可以追加输入。

~~~cpp
#include <riwo/crypto.h>
#include <iostream>

int main()
{
    using namespace riwo::crypto;
    const auto wire = base64_encode("abc");
    const auto decoded = base64_decode(wire);
    if (!decoded)
        return 1;

    sha256 digest;
    digest.append(*decoded);
    std::cout << wire << '\n' << digest.hex(false) << '\n';
}
~~~

文本边界使用 Base64。参与摘要和标签计算的是原始字节，标签还使用共享密钥。先处理 Base64 解码错误再解释标签，UUID 也应解析成功后再用。

## 运行算法示例

~~~sh
cmake --build build --config Release --target riwo.example.crypto.algorithms
./build/output/examples/crypto/algorithms
~~~

在[启用示例](build.md)的构建中，程序打印摘要、Base64 编码往返、`Verified HMAC-SHA256 tag (Base64URL)` 和生成的 UUID。 [算法示例源码](../../examples/crypto/algorithms.cpp) · [编码、认证与标识符进阶](advanced/crypto.md)
