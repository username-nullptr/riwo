字符类型有要求时使用 `basic_uuid<CharT>`，常见窄字符场景可以使用 `uuid` 别名。UUID 对象可以保存解析后的文本、原始 16 字节数据或生成的标识符。读取数据或版本前，应先检查有效性。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/crypto/uuid.h>` 并链接 Crypto。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## 声明 <a name="declarations"></a>

### 版本与存储 <a name="versions"></a>

#### `uuid_version::enumeration` <a name="version-enumeration"></a>

<!-- signature:riwo.crypto.uuid-version.enumeration -->

标识识别到的版本位。`none` 表示值无效，或其版本/变体位没有标识受支持的版本。

#### `uuid_version::none` <a name="version-values"></a>

<!-- signature:riwo.crypto.uuid-version.none -->

数值为 0。数据缺失、变体不受支持或版本无法识别时，版本查询会返回此值。

#### `uuid_version::v4` <a name="version-v4"></a>

<!-- signature:riwo.crypto.uuid-version.v4 -->

数值为 4，标记使用随机数据的版本。

#### `uuid_version::v5` <a name="version-v5"></a>

<!-- signature:riwo.crypto.uuid-version.v5 -->

数值为 5，标记根据命名空间和名称派生的版本。

#### `uuid_version::v6` <a name="version-v6"></a>

<!-- signature:riwo.crypto.uuid-version.v6 -->

数值为 6，标记包含按时间排序字段的版本。

#### `uuid_version::v7` <a name="version-v7"></a>

<!-- signature:riwo.crypto.uuid-version.v7 -->

数值为 7，标记包含 Unix 时间戳字段的版本。

#### `uuid_version_enum` <a name="version-alias"></a>

<!-- signature:riwo.crypto.uuid-version-alias -->

便于引用嵌套于 `uuid_version` 下的枚举类型。

#### `uuid_data_t` <a name="data-type"></a>

<!-- signature:riwo.crypto.uuid-data-type -->

保存 UUID 的 16 个字节。与二进制协议或不使用文本形式的 API 集成时可直接使用。

### `basic_uuid<CharT>` <a name="basic-uuid"></a>

<!-- signature:riwo.crypto.basic-uuid -->

字符类型受 `riwo::concepts::character` 约束。`string_t` 和 `string_view_t` 使用该字符类型，`data_t` 则对所有字符类型都表示相同的 16 字节数据。

#### `basic_uuid::char_t` <a name="basic-uuid-types"></a>

<!-- signature:riwo.crypto.basic-uuid.char-type -->

表示 `CharT`，即文本输入和输出所使用的字符类型。

#### `basic_uuid::string_t` <a name="uuid-string-type"></a>

<!-- signature:riwo.crypto.basic-uuid.string-type -->

表示文本转换返回的自有字符串类型。

#### `basic_uuid::string_view_t` <a name="uuid-string-view-type"></a>

<!-- signature:riwo.crypto.basic-uuid.string-view-type -->

表示解析和按名称生成接口接收的借用字符串视图类型。

#### `basic_uuid::data_t` <a name="uuid-byte-data-type"></a>

<!-- signature:riwo.crypto.basic-uuid.data-type -->

`uuid_data_t` 的别名。所有字符特化使用相同的 16 字节表示。

#### `basic_uuid()` <a name="constructors"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-default -->

构造未保存字节数据的无效 UUID。

#### `basic_uuid(data)` <a name="uuid-data-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-data -->

复制 16 字节数据并构造有效 UUID。能否识别其版本取决于输入位。

#### `basic_uuid(text)` <a name="uuid-text-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-text -->

解析带连字符的 36 字符文本，外层可带花括号。格式错误时构造无效 UUID。

#### `basic_uuid(const basic_uuid&)` <a name="uuid-copy-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-copy -->

复制已存字节，或保留源对象的无效状态。

#### `operator=(const basic_uuid&)` <a name="assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.copy-assign -->

将源对象的字节或无效状态复制到当前对象，并返回当前对象的引用。

#### `basic_uuid(const basic_uuid<CharT0>&)` <a name="uuid-cross-char-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-cross-char -->

将源 UUID 的字节复制到此字符特化中。源对象无效时构造无效 UUID。

#### `operator=(const basic_uuid<CharT0>&)` <a name="uuid-cross-char-assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.cross-char-assign -->

用源对象字节替换目标数据。源对象无效时清除目标字节。

#### `operator=(const data_t&)` <a name="uuid-data-assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.assign-data -->

复制 16 个输入字节，并返回更新后 UUID 的引用。

#### `operator=(string_view_t)` <a name="uuid-text-assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.assign-text -->

将 UUID 替换为文本解析结果。格式错误会使对象无效，即使它在赋值前有效。

#### `operator==` <a name="comparison"></a>

<!-- signature:riwo.crypto.basic-uuid.equal -->

两个值均有效时比较存储的字节。两个无效值相等。

#### `operator<=>` <a name="uuid-compare"></a>

<!-- signature:riwo.crypto.basic-uuid.compare -->

按字节的字典顺序比较有效值。无效值排在有效值之前。

#### 生成随机或按时间排序的 UUID <a name="generate"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-template -->

默认生成版本 4。编译期参数 `Version` 仅接受 4、6 或 7。

#### `generate_v5(const basic_uuid<CharT0>&, string_view_t)` <a name="generate-v5"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-v5-uuid -->

使用命名空间 UUID 的字节和名称的 UTF-8 表示生成版本 5 UUID。命名空间对象无效时返回无效 UUID。

#### `generate_v5(const data_t&, string_view_t)` <a name="generate-v5-data"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-v5-data -->

使用传入的 16 字节命名空间派生版本 5 UUID。名称无法转换为 UTF-8 时返回无效 UUID。

#### 使用运行时版本生成 <a name="generate-runtime"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-runtime -->

接受版本 4、6 或 7。不支持的值会返回无效 UUID。

#### `to_string(parcel)` <a name="inspect"></a>

<!-- signature:riwo.crypto.basic-uuid.to-string -->

返回带连字符的大写文本。`parcel` 为 true 时加上花括号，无效 UUID 返回空字符串。

#### `operator string_t()` <a name="uuid-string-conversion"></a>

<!-- signature:riwo.crypto.basic-uuid.to-string-conversion -->

返回与使用默认实参调用 `to_string()` 相同的自有字符串。

#### `data()` <a name="uuid-data"></a>

<!-- signature:riwo.crypto.basic-uuid.data -->

返回包含 16 字节副本的可选值。无效值返回空 optional。

#### `operator*()` <a name="uuid-dereference"></a>

<!-- signature:riwo.crypto.basic-uuid.dereference -->

返回与 `data()` 相同的可选字节副本。

#### `version()` <a name="uuid-version"></a>

<!-- signature:riwo.crypto.basic-uuid.version -->

检查变体位和版本位。UUID 没有可识别的版本时返回 `none`。

#### `is_valid()` <a name="uuid-is-valid"></a>

<!-- signature:riwo.crypto.basic-uuid.is-valid -->

判断对象是否保存字节数据。版本识别另由 `version()` 检查。

#### `is_nil()` <a name="uuid-is-nil"></a>

<!-- signature:riwo.crypto.basic-uuid.is-nil -->

UUID 有效且 16 个字节全为零时返回 true。

#### `uuid` <a name="uuid-aliases"></a>

<!-- signature:riwo.crypto.uuid -->

选择 `basic_uuid` 的 `char` 特化。

#### `wuuid` <a name="wuuid-alias"></a>

<!-- signature:riwo.crypto.wuuid -->

选择 `basic_uuid` 的 `wchar_t` 特化。

## 行为 <a name="behavior"></a>

解析外部文本后，应先验证有效性，再使用数据或版本。例如：

```cpp
riwo::crypto::uuid id("550e8400-e29b-41d4-a716-446655440000");
if( id.is_valid() )
{
	const auto text = id.to_string();
}
```

生成和格式化不需要保留调用方缓冲区。基于命名空间的生成会将名称转换为 UTF-8 后使用其确切内容。

## 错误与生命周期 <a name="errors"></a>

文本无效、运行时版本不受支持、命名空间无效或字符编码无效时会生成无效 UUID。通过 `is_valid()` 和可选数据报告这些情况，不会抛出异常。输入视图只在调用期间读取，不会被保留。版本 4/6/7 的生成实现通过随机引擎使用 `std::random_device`。应用明确需要平台安全随机源生成的字节时，应使用 `secure_random_bytes()`。

## 相关文档 <a name="related"></a>

- [SHA 哈希与 HMAC-SHA-256](hash-api.md)
- [哈希、编码并验证数据](hash-encode-verify.md)
- [Crypto 模块](../modules/crypto-index.md)
