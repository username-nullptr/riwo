输入分段到达时使用增量哈希类，需要使用密钥认证消息时使用一次性 HMAC 函数。哈希对象接受字节范围和文本视图，应选择能准确表示待处理字节的重载。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/crypto/sha1.h>`、`<riwo/crypto/sha256.h>` 或 `<riwo/crypto/hmac_sha256.h>` 并链接 Crypto。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## 声明 <a name="declarations"></a>

### 字节范围类型 <a name="byte-span"></a>

#### `span_t<Size>` <a name="span-type"></a>

<!-- signature:riwo.crypto.span-t -->

这是二进制重载使用的只读字节范围。该范围不拥有底层存储，因此调用期间缓冲区必须保持有效。默认范围大小为动态长度，可接收不同大小的缓冲区。

### SHA-1 <a name="sha1"></a>

#### `sha1` <a name="sha1-class"></a>

<!-- signature:riwo.crypto.sha1 -->

维护增量 SHA-1 计算。该类拥有内部状态，并支持复制状态，从同一消息前缀继续执行两份独立计算。

#### `sha1(text)` <a name="sha1-text-constructor"></a>

<!-- signature:riwo.crypto.sha1.construct-text -->

创建哈希并追加 `text` 表示的字节。使用视图长度，因此嵌入的空字节也会参与计算。

#### `sha1()` <a name="sha1-constructor"></a>

<!-- signature:riwo.crypto.sha1.construct -->

创建空的增量哈希。追加全部消息字节后调用 `finalize()`。

#### 复制构造函数 <a name="sha1-copy-constructor"></a>

<!-- signature:riwo.crypto.sha1.copy-construct -->

复制当前内部状态，使目标对象可以独立地继续计算。

#### 移动构造函数 <a name="sha1-move-constructor"></a>

<!-- signature:riwo.crypto.sha1.move-construct -->

将当前哈希状态转移到目标对象。

#### 析构函数 <a name="sha1-destructor"></a>

<!-- signature:riwo.crypto.sha1.destroy -->

释放对象拥有的哈希状态。

#### 复制赋值 <a name="sha1-copy-assign"></a>

<!-- signature:riwo.crypto.sha1.copy-assign -->

将 `other` 的状态复制到此对象。

#### 移动赋值 <a name="sha1-move-assign"></a>

<!-- signature:riwo.crypto.sha1.move-assign -->

从 `other` 转移状态，并返回此对象的引用。

#### 追加单字节 <a name="sha1-append-byte"></a>

<!-- signature:riwo.crypto.sha1.append-byte -->

追加该字节值本身。输入已经是单个 `uint8_t` 时使用此重载。

#### 追加单字符 <a name="sha1-append-char"></a>

<!-- signature:riwo.crypto.sha1.append-char -->

将字符转换为 `uint8_t` 后追加这一个字节。此操作不会对 Unicode 码点进行编码。

#### 追加指针与长度 <a name="sha1-append-pointer"></a>

<!-- signature:riwo.crypto.sha1.append-pointer -->

在调用期间从 `data` 读取 `size` 个字节。指针必须至少指向这么多可读字节。实现会拒绝空指针。

#### 追加字节范围 <a name="sha1-append-span"></a>

<!-- signature:riwo.crypto.sha1.append-span -->

二进制数据使用此重载。范围只在调用期间借用。

#### 追加文本 <a name="sha1-append-text"></a>

<!-- signature:riwo.crypto.sha1.append-text -->

对视图中的确切字节计算哈希，不会解释或规范化文本编码。

#### `operator+=(uint8_t)` <a name="sha1-append-operators"></a>

<!-- signature:riwo.crypto.sha1.plus-byte -->

向哈希状态追加一个字节。该运算符返回 `void`。

#### `operator+=(char)` <a name="sha1-plus-char"></a>

<!-- signature:riwo.crypto.sha1.plus-char -->

将字符转换为 `uint8_t` 后追加。

#### `operator+=(span_t<>)` <a name="sha1-plus-span"></a>

<!-- signature:riwo.crypto.sha1.plus-span -->

追加借用范围中的字节。调用期间须保持范围所指向的缓冲区有效。

#### `operator+=(std::string_view)` <a name="sha1-plus-text"></a>

<!-- signature:riwo.crypto.sha1.plus-text -->

追加文本视图中的确切字节。空视图不追加数据。

这些运算符追加与 `append()` 相同形式的输入。需要链式调用返回的 `sha1&` 时，可以使用 `append()`。

#### `finalize()` <a name="sha1-finalize"></a>

<!-- signature:riwo.crypto.sha1.finalize -->

完成当前消息的填充和长度编码。所有输入完成后调用一次，然后使用 `hex()` 或 `base64()` 读取编码结果。

#### `hex(upper_case)` <a name="sha1-hex"></a>

<!-- signature:riwo.crypto.sha1.hex -->

以 40 个十六进制字符返回 20 字节摘要。默认使用大写字母，传入 `false` 使用小写。

#### `base64()` <a name="sha1-base64"></a>

<!-- signature:riwo.crypto.sha1.base64 -->

将摘要字节编码为标准 Base64 并返回。

### SHA-256 <a name="sha256"></a>

#### `sha256` <a name="sha256-class"></a>

<!-- signature:riwo.crypto.sha256 -->

维护增量 SHA-256 计算。`digest()`、`hex()` 和 `base64()` 从快照计算，因此查询摘要不会完成或修改原对象。

#### `sha256::block_size` <a name="sha256-constants"></a>

<!-- signature:riwo.crypto.sha256.block-size -->

SHA-256 的处理块长度，为 64 字节。

#### `sha256::digest_size` <a name="sha256-digest-size"></a>

<!-- signature:riwo.crypto.sha256.digest-size -->

SHA-256 的输出长度，为 32 字节。

#### `sha256::digest_t` <a name="sha256-digest-type"></a>

<!-- signature:riwo.crypto.sha256.digest-type -->

保存原始 SHA-256 摘要字节的自有定长数组。

#### `sha256(span_t<>)` <a name="sha256-constructors"></a>

<!-- signature:riwo.crypto.sha256.construct-span -->

创建增量哈希并立即追加借用的输入字节。

#### `sha256(std::string_view)` <a name="sha256-text-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-text -->

创建增量哈希并立即追加视图所表示的编码字节。

#### `sha256()` <a name="sha256-default-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-default -->

创建空消息的增量哈希状态。

#### 复制构造函数 <a name="sha256-copy-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-copy -->

创建当前哈希状态的独立副本。

#### 移动构造函数 <a name="sha256-move-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-move -->

将当前哈希状态转移到目标对象。

#### 析构函数 <a name="sha256-destructor"></a>

<!-- signature:riwo.crypto.sha256.destroy -->

释放对象拥有的哈希状态。

#### 复制赋值 <a name="sha256-copy-assign"></a>

<!-- signature:riwo.crypto.sha256.copy-assign -->

将 `other` 的状态复制到此对象。

#### 移动赋值 <a name="sha256-move-assign"></a>

<!-- signature:riwo.crypto.sha256.move-assign -->

从 `other` 转移状态，并返回此对象的引用。

#### `append(uint8_t)` <a name="sha256-append"></a>

<!-- signature:riwo.crypto.sha256.append-byte -->

声明单字节追加操作。由于缺少定义，调用时会发生链接错误。

#### `append(char)` <a name="sha256-append-char"></a>

<!-- signature:riwo.crypto.sha256.append-char -->

声明单字符追加操作。由于缺少定义，调用时会发生链接错误。

#### `append(const void*, size_t)` <a name="sha256-append-pointer"></a>

<!-- signature:riwo.crypto.sha256.append-pointer -->

声明从指针和字节数追加。由于缺少定义，调用时会发生链接错误。

#### `append(span_t<>)` <a name="sha256-append-span"></a>

<!-- signature:riwo.crypto.sha256.append-span -->

从传入范围追加字节，并返回哈希对象的引用。

#### `append(std::string_view)` <a name="sha256-append-text"></a>

<!-- signature:riwo.crypto.sha256.append-text -->

追加文本视图中的确切编码字节，并返回哈希对象的引用。

头文件还声明了上述单字节、字符和指针加长度重载，但当前的 `sha256.cpp` 只定义了字节范围和文本形式的 `append()`。调用其余已声明的 `append()` 重载会在链接时失败。在补齐定义前，请使用字节范围或文本重载。

#### `operator+=(uint8_t)` <a name="sha256-append-operators"></a>

<!-- signature:riwo.crypto.sha256.plus-byte -->

声明返回 `void` 的单字节追加。由于缺少定义，调用时会发生链接错误。

#### `operator+=(char)` <a name="sha256-plus-char"></a>

<!-- signature:riwo.crypto.sha256.plus-char -->

声明返回 `void` 的单字符追加。由于缺少定义，调用时会发生链接错误。

#### `operator+=(span_t<>)` <a name="sha256-plus-span"></a>

<!-- signature:riwo.crypto.sha256.plus-span -->

声明返回 `sha256&` 的字节范围追加。由于缺少定义，调用时会发生链接错误。

#### `operator+=(std::string_view)` <a name="sha256-plus-text"></a>

<!-- signature:riwo.crypto.sha256.plus-text -->

声明返回 `sha256&` 的文本视图追加。由于缺少定义，调用时会发生链接错误。

这些运算符追加对应输入。字节和字符重载返回 `void`，范围和文本重载返回 `sha256&` 以支持链式调用。

头文件声明了全部四个 `operator+=` 重载，但当前的 `sha256.cpp` 一个也没有定义。调用这些声明会在链接时失败。在补齐运算符定义前，请使用已有定义的 `append()` 重载。

#### `finalize()` <a name="sha256-finalize"></a>

<!-- signature:riwo.crypto.sha256.finalize -->

完成哈希计算，可以重复调用。完成后再次调用 `append()` 会抛出 `riwo::logic_error`。

#### `digest()` <a name="sha256-digest"></a>

<!-- signature:riwo.crypto.sha256.digest -->

按值返回原始 32 字节摘要。它会在内部完成副本，不会结束原对象的计算，因此仍可继续追加。

#### `hex(upper_case)` <a name="sha256-hex"></a>

<!-- signature:riwo.crypto.sha256.hex -->

以 64 个十六进制字符返回摘要。默认大写，传入 `false` 使用小写。

#### `base64()` <a name="sha256-base64"></a>

<!-- signature:riwo.crypto.sha256.base64 -->

将原始摘要编码为标准 Base64 并返回。

### HMAC-SHA-256 <a name="hmac"></a>

#### `hmac_sha256(key, message)` 字节范围重载 <a name="hmac-bytes"></a>

<!-- signature:riwo.crypto.hmac.bytes -->

使用任意二进制密钥和消息数据计算 32 字节认证标签。

#### `hmac_sha256(key, message)` 文本视图重载 <a name="hmac-text"></a>

<!-- signature:riwo.crypto.hmac.text -->

使用两个字符串视图表示的确切字节。协议已定义文本编码时，可使用此重载。

#### `hmac_sha256_verify(key, message, tag)` 字节范围重载 <a name="hmac-verify-bytes"></a>

<!-- signature:riwo.crypto.hmac.verify-bytes -->

返回提供的标签是否匹配计算结果。标签必须恰好为 32 字节。比较会处理完整标签，不会根据内容提前退出。

#### `hmac_sha256_verify(key, message, tag)` 文本密钥和消息重载 <a name="hmac-verify-text"></a>

<!-- signature:riwo.crypto.hmac.verify-text -->

密钥和消息使用文本视图，标签仍以原始字节传入。标签长度不正确时返回 `false`。

## 行为 <a name="behavior"></a>

按顺序追加消息片段，SHA-1 的所有输入完成后调用一次 `finalize()`，再选择协议要求的输出格式。SHA-256 还可以通过 `digest()` 获取当前输入的快照，而不结束计算。

```cpp
riwo::crypto::sha256 hash;
hash.append("header:");
hash.append(payload_bytes);
const auto digest = hash.digest();
```

双方共享密钥并需要认证时使用 HMAC。普通哈希不能认证输入。不要使用普通字符串相等比较标签，应调用 `hmac_sha256_verify()`。

## 错误与生命周期 <a name="errors"></a>

哈希类会在调用期间读取输入，不会保留调用方所有的字节范围或字符串视图。SHA-1 的指针重载拒绝空指针。SHA-256 已实现的字节范围和文本重载会拒绝超出其位数长度表示范围的消息，也会拒绝在完成后追加。哈希编码函数返回自有字符串。HMAC 函数返回自有的定长摘要，输入只在调用期间借用。

## 相关文档 <a name="related"></a>

- [哈希、编码并验证数据](hash-encode-verify.md)
- [Base64 与 Base64URL 函数](base64-api.md)
- [Crypto 模块](../modules/crypto-index.md)
