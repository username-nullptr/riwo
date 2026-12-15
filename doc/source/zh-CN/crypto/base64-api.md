在二进制数据与标准 Base64 或 Base64URL 文本之间进行转换。先依据传输协议确定格式，再选用对应的一对编码、解码函数。

- [以 Base64 编码字符串](base64-api.md#encode-text)
- [解码 Base64](base64-api.md#decode)
- [解码 Base64URL](base64-api.md#url-decode)

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/crypto/base64.h>`，使用已安装的 Crypto 组件配置目标。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## 声明 <a name="declarations"></a>

以下声明位于 `riwo::crypto` 命名空间。

### `base64_encode(span)` <a name="encode-bytes"></a>

<!-- signature:riwo.crypto.base64-encode.bytes -->

使用标准字母表编码 `input` 中的字节。末组只有一个或两个字节时，使用 `=` 填充。

### `base64_encode(string_view)` <a name="encode-text"></a>

<!-- signature:riwo.crypto.base64-encode.text -->

编码 `input.size()` 个字节。显式指定长度的字符串视图也可以包含零字节。

### `base64_decode` <a name="decode"></a>

<!-- signature:riwo.crypto.base64-decode -->

解码使用标准字母表的输入，末尾不满一组时需要填充。结果字符串保存原始字节，可以包含 `\0`。

### `base64url_encode(span)` <a name="url-encode-bytes"></a>

<!-- signature:riwo.crypto.base64url-encode.bytes -->

使用 URL 安全字母表中的 `-` 和 `_`。默认省略末尾填充；将 `padded` 设为 `true` 即可输出填充。

### `base64url_encode(string_view)` <a name="url-encode-text"></a>

<!-- signature:riwo.crypto.base64url-encode.text -->

以 URL 安全字母表编码字符串视图中的字节。填充参数与字节区间重载含义相同。

### `base64url_decode` <a name="url-decode"></a>

<!-- signature:riwo.crypto.base64url-decode -->

接受带填充或省略填充的 URL 安全输入。例如 `Zg` 与 `Zg==` 均解码为 `f`。

## 行为 <a name="behavior"></a>

对于字节 `0xFF 0xEE`，标准编码结果为 `/+4=`；URL 安全编码默认结果为 `_-4`，启用填充后结果为 `_-4=`。解码时选择同一字母表。需要将解码后的二进制数据传给其他接口时，使用字符串的 `data()` 和 `size()`。

```cpp
const auto encoded = riwo::crypto::base64url_encode("f");
const auto decoded = riwo::crypto::base64url_decode(encoded);
if( decoded and *decoded == "f" )
{
	// 一个字节成功往返转换。
}
```

## 错误和边界情况 <a name="errors"></a>

先检查外层可选值，再读取字符串。空输入会成功解码为空字符串。包含不属于该字母表的字符、空白或错误填充时，结果为无值的 optional。例如，`base64_decode("Zg")` 会失败，因为标准 Base64 要求该末组写作 `Zg==`。

## 执行和生命周期 <a name="execution-and-lifetime"></a>

编码和解码均在调用期间完成。调用时借用输入视图，返回的字符串拥有独立的存储；输入缓冲区离开作用域后仍可使用结果。

## 相关文档 <a name="related"></a>

- [哈希、编码并验证数据](hash-encode-verify.md)
- [Crypto 算法示例](algorithms-example.md)
- [Crypto 模块](../modules/crypto-index.md)
