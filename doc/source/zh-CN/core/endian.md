在网络边界使用 `hton` 和 `ntoh`，也可为存储的数值指定字节序。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/serialization/endian.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

转换数组时传入可写指针和元素个数。每个元素独立转换字节序。若指针指向单字节元素，每个元素都只有一个字节，整个字节序列将保持原样。

### 示例 <a name="example"></a>

```cpp
std::uint16_t ports[] = {80, 443};
riwo::hton(ports, 2);
riwo::ntoh(ports, 2);
```

## 错误与生命周期 <a name="errors"></a>

指针重载直接使用 `len`。提供足以容纳相应个数完整元素的可写存储，并在调用期间保持有效。

## 声明 <a name="declarations"></a>

### `riwo::is_little_endian` <a name="is-little-endian"></a>

<!-- signature:riwo.core.endian.is-little-endian -->

报告主机是否将多字节整数的最低有效字节放在首位。

### `riwo::is_big_endian` <a name="is-big-endian"></a>

<!-- signature:riwo.core.endian.is-big-endian -->

返回 `is_little_endian()` 的逻辑非。

### `hton(arithmetic)` <a name="hton-arithmetic"></a>

<!-- signature:riwo.core.endian.hton-arithmetic -->

将主机字节序转换为网络字节序（大端）。按值返回转换后的算术值。

### `hton(enum)` <a name="hton-enum"></a>

<!-- signature:riwo.core.endian.hton-enum -->

将主机字节序转换为网络字节序（大端）。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `hton(data, len)` <a name="hton-data"></a>

<!-- signature:riwo.core.endian.hton-data -->

将主机字节序转换为网络字节序（大端）。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `ntoh(arithmetic)` <a name="ntoh-arithmetic"></a>

<!-- signature:riwo.core.endian.ntoh-arithmetic -->

将网络字节序（大端）转换为主机字节序。按值返回转换后的算术值。

### `ntoh(enum)` <a name="ntoh-enum"></a>

<!-- signature:riwo.core.endian.ntoh-enum -->

将网络字节序（大端）转换为主机字节序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `ntoh(data, len)` <a name="ntoh-data"></a>

<!-- signature:riwo.core.endian.ntoh-data -->

将网络字节序（大端）转换为主机字节序。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `reverse(arithmetic)` <a name="reverse-arithmetic"></a>

<!-- signature:riwo.core.endian.reverse-arithmetic -->

无条件反转每个值内部的字节顺序。按值返回转换后的算术值。

### `reverse(enum)` <a name="reverse-enum"></a>

<!-- signature:riwo.core.endian.reverse-enum -->

无条件反转每个值内部的字节顺序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `reverse(data, len)` <a name="reverse-data"></a>

<!-- signature:riwo.core.endian.reverse-data -->

无条件反转每个值内部的字节顺序。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `to_big_endian(arithmetic)` <a name="to-big-endian-arithmetic"></a>

<!-- signature:riwo.core.endian.to-big-endian-arithmetic -->

将本机表示转换为大端字节序。按值返回转换后的算术值。

### `to_big_endian(enum)` <a name="to-big-endian-enum"></a>

<!-- signature:riwo.core.endian.to-big-endian-enum -->

将本机表示转换为大端字节序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `to_big_endian(data, len)` <a name="to-big-endian-data"></a>

<!-- signature:riwo.core.endian.to-big-endian-data -->

将本机表示转换为大端字节序。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `to_little_endian(arithmetic)` <a name="to-little-endian-arithmetic"></a>

<!-- signature:riwo.core.endian.to-little-endian-arithmetic -->

将本机表示转换为小端字节序。按值返回转换后的算术值。

### `to_little_endian(enum)` <a name="to-little-endian-enum"></a>

<!-- signature:riwo.core.endian.to-little-endian-enum -->

将本机表示转换为小端字节序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `to_little_endian(data, len)` <a name="to-little-endian-data"></a>

<!-- signature:riwo.core.endian.to-little-endian-data -->

将本机表示转换为小端字节序。就地处理 `len` 个元素，默认处理一个，返回原指针。

## 参见 <a name="related"></a>

- [streamer 与 decoder_data](serialization.md)
- [缓冲区视图与辅助函数](buffers-api.md)
