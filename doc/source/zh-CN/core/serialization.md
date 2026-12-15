将值编码成字节，再从字节中还原它并取得本次解码消费的字节数。

## 头文件与 CMake {#header-and-cmake}

```cpp
#include <riwo/core/serialization/codec.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 {#behavior}

对自定义记录，请为每个字段选用受支持的类型，并用 `RIWO_SERIALIZE_FIELDS` 确定编码次序。解码器先默认构造记录，再按相同顺序给各字段赋值。两端的字段类型和次序须一致。整数编解码器直接复制本机字节表示。

### 示例 {#example}

```cpp
struct point {
	int x{}, y{};
	RIWO_SERIALIZE_FIELDS(x, y)
};
auto encoded = riwo::streamer<point>::encode(point{3, 4});
auto decoded = riwo::streamer<point>::decode(encoded);
int x = decoded->x;
auto next_offset = decoded.size;
```

## 错误与生命周期 {#errors}

偏移量越界或整数字节不足时可能抛出 `riwo::runtime_error`。`decoder_data` 拥有解码结果。通过 `*`、`->` 或转换运算符取得的引用或指针借用该结果。

## 声明 {#declarations}

### `riwo::streamer` {#streamer}

{{signature:riwo.core.serialization.streamer}}

主模板为空，特化提供 `encode(value)` 和 `decode(buffer, offset)`。自定义记录的特化按元组顺序访问 `meta_fields()`。

### `riwo::decoder_data` {#decoder-data}

{{signature:riwo.core.serialization.decoder-data}}

保存解码所得的对象和本次消费的字节数。计数从传入的偏移量开始。

### `riwo::decoder_data::data` {#data}

{{signature:riwo.core.serialization.data}}

解码得到的 `T` 对象，默认进行值初始化。

### `riwo::decoder_data::size` {#size}

{{signature:riwo.core.serialization.size}}

本次消费的字节数。将它加到起始偏移即可找到下一条记录。默认值为零。

### `operator*() const` {#dereference-const}

{{signature:riwo.core.serialization.dereference-const}}

返回 `data` 的常量引用。

### `operator*()` {#dereference}

{{signature:riwo.core.serialization.dereference}}

返回 `data` 的可写引用。

### `operator->() const` {#arrow-const}

{{signature:riwo.core.serialization.arrow-const}}

返回指向 `data` 的常量指针视图，供只读访问其成员。

### `operator->()` {#arrow}

{{signature:riwo.core.serialization.arrow}}

返回指向 `data` 的可写指针。

### `riwo::decoder_data::operator const T&` {#convert-const}

{{signature:riwo.core.serialization.convert-const}}

将 `const T&` 直接绑定到 `data`。

### `riwo::decoder_data::operator T&` {#convert}

{{signature:riwo.core.serialization.convert}}

将 `T&` 直接绑定到 `data`，修改会反映在其中保存的对象上。

### `RIWO_SERIALIZE_FIELDS` {#serialize-fields}

{{signature:riwo.core.serialization.serialize-fields}}

生成常量和可写的 `meta_fields()` 重载，返回由指定成员引用组成的元组。请放在记录类型的公开区域。

### `RIWO_META_FIELDS` {#meta-fields}

{{signature:riwo.core.serialization.meta-fields}}

按给定顺序声明并登记字段。每组字段信息使用圆括号，例如 `RIWO_META_FIELDS((int, x), (int, y))`。

## 参见 {#related}

- {{page:api.core.endian}}
- {{page:api.core.exceptions}}
