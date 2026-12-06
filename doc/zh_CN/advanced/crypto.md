# 编码、认证与标识符

[进阶手册](README.md) · [English](../../en/advanced/crypto.md)

## 选择字节或文本表示

| 需求 | 接口 | 处理规则 |
| --- | --- | --- |
| 用标准 Base64 传输字节 | `base64_encode`、`base64_decode` | 保留不完整分组的填充，检查 optional 再使用解码结果。 |
| 用 Base64URL 传输字节 | `base64url_encode`、`base64url_decode` | 默认编码时省略填充，解码可接受两种形式。协议要求唯一文本表示时约定其中一种。 |
| 多次追加输入计算摘要 | `sha256::append` 和 `digest` | 读取接口计算当前快照。`finalize` 可重复调用，之后追加会抛异常。 |
| 用共享密钥认证字节 | `hmac_sha256`、`hmac_sha256_verify` | 校验完整 32 字节的标签，双方约定参与认证的字节及字段边界。 |
| 填充密钥或 nonce 缓冲区 | `secure_random_bytes` | 检查返回值，底层出错时丢弃该次输出。 |

两个 Base64 解码器都拒绝空白，忽略最后一个编码字符的未使用位。合法空输入成功解码为空字符串。文本表示本身参与身份比较时，可解码后按约定重编码并比较。校验二进制标签时使用解码后的字节。

## 编码并校验认证标签

以下程序链接 `Riwo::crypto`。认证标签经过 Base64URL 往返后应能校验原消息，修改消息后原标签校验失败。

~~~cpp
#include <riwo/crypto.h>
#include <iostream>
#include <span>
#include <string_view>

int main()
{
    using namespace riwo::crypto;
    constexpr std::string_view key = "example-only shared key";
    constexpr std::string_view message = "command=read";

    const auto encoded = base64url_encode(hmac_sha256(key, message));
    const auto decoded = base64url_decode(encoded);
    if (!decoded)
        return 1;

    const auto tag = std::as_bytes(std::span(decoded->data(), decoded->size()));
    if (!hmac_sha256_verify(key, message, tag))
        return 2;
    if (hmac_sha256_verify(key, "command=write", tag))
        return 3;

    std::cout << "Original verified; modified message rejected\n";
}
~~~

生成和校验标签时使用相同的原始字节。对结构化输入做认证时，先定义其编码及字段边界。密钥和重放策略由外层协议管理。SHA-1 留给 WebSocket 握手和 UUID v5 等兼容场景，格式化前调用一次 `finalize`。 [可运行算法示例](../../../examples/crypto/algorithms.cpp)

## 选择 UUID 并处理无效值

- v4 生成随机标识。v5 将命名空间及名称映射成稳定标识，各端独立生成前先约定两者的字节表示。
- v6 和 v7 的字节布局含时间。同一时间单位内的多个值及系统时钟变化，均需另加序列才能满足严格的业务排序。
- 解析外部输入后检查 `is_valid()`。合法 nil UUID 的所有字节为零。业务排除 nil 时再单独检查 `is_nil()`。机密材料使用 `secure_random_bytes`。

[Crypto 实现](../detail/crypto.md) · [验证向量](../../../test/functional/crypto/basic.cpp)

## 统一文本编码和稳定标识

~~~mermaid
flowchart TB
    Enc["Base64URL 文本"] --> Raw["解码为字节"]
    Raw --> Form["按选定形式重新编码"]
    Form --> Check["与原始文本比较"]
~~~

这里选用无填充 Base64URL。`Zg` 是字节 `f` 的规范形式。解码器也接受尾部未用位不同的 `Zh` 和带填充的 `Zg==`。需要按文本比较 ID 的协议，可以要求输入与重新编码的结果逐字节相同。程序先打印 `true false false`，再打印给定命名空间及名称对应的已知 UUID。

~~~cpp
#include <riwo/crypto.h>
#include <iostream>
#include <string_view>

int main()
{
    using namespace riwo::crypto;
    auto canonical = [](std::string_view text) {
        const auto bytes = base64url_decode(text);
        return bytes && base64url_encode(*bytes) == text;
    };
    std::cout << std::boolalpha << canonical("Zg") << ' '
              << canonical("Zh") << ' ' << canonical("Zg==") << '\n';

    const uuid dns("6ba7b810-9dad-11d1-80b4-00c04fd430c8");
    const auto stable = uuid::generate_v5(dns, "www.widgets.com");
    std::cout << stable.to_string() << '\n';
    return !stable.is_valid();
}
~~~

持久化 UUID v5 的协议应先约定命名空间和确切的名称字节。如果输入需要统一大小写、Unicode 归一化或加业务限定符，各生产者必须遵循同一规则。接收端解析后用 `is_valid()` 检查。协议若选择固定的大写形式，可使用 `to_string()`。

SHA-256 的 `digest()` 或 `hex()` 可以查看当前前缀的结果，随后继续追加数据。多个变体共有前缀时，可复制阶段中的哈希对象，为每个副本独立追加后缀。确定该对象不再接收输入时调用 `finalize()`。哈希的对象是确定的字节序列，字符串的编码由调用方统一决定。

[Base64 API](../../../riwo/crypto/base64.h) · [SHA-256 API](../../../riwo/crypto/sha256.h) · [UUID 已知向量](../../../test/functional/crypto/basic.cpp)
