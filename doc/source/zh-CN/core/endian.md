在网络边界使用 `hton` 和 `ntoh`，也可为存储的数值指定字节序。

## 头文件与 CMake {#header-and-cmake}

```cpp
#include <riwo/core/serialization/endian.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 {#behavior}

转换数组时传入可写指针和元素个数。每个元素独立转换字节序。若指针指向单字节元素，每个元素都只有一个字节，整个字节序列将保持原样。

### 示例 {#example}

```cpp
std::uint16_t ports[] = {80, 443};
riwo::hton(ports, 2);
riwo::ntoh(ports, 2);
```

## 错误与生命周期 {#errors}

指针重载直接使用 `len`。提供足以容纳相应个数完整元素的可写存储，并在调用期间保持有效。

## 声明 {#declarations}

### `riwo::is_little_endian` {#is-little-endian}

{{signature:riwo.core.endian.is-little-endian}}

报告主机是否将多字节整数的最低有效字节放在首位。

### `riwo::is_big_endian` {#is-big-endian}

{{signature:riwo.core.endian.is-big-endian}}

返回 `is_little_endian()` 的逻辑非。

### `hton(arithmetic)` {#hton-arithmetic}

{{signature:riwo.core.endian.hton-arithmetic}}

将主机字节序转换为网络字节序（大端）。按值返回转换后的算术值。

### `hton(enum)` {#hton-enum}

{{signature:riwo.core.endian.hton-enum}}

将主机字节序转换为网络字节序（大端）。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `hton(data, len)` {#hton-data}

{{signature:riwo.core.endian.hton-data}}

将主机字节序转换为网络字节序（大端）。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `ntoh(arithmetic)` {#ntoh-arithmetic}

{{signature:riwo.core.endian.ntoh-arithmetic}}

将网络字节序（大端）转换为主机字节序。按值返回转换后的算术值。

### `ntoh(enum)` {#ntoh-enum}

{{signature:riwo.core.endian.ntoh-enum}}

将网络字节序（大端）转换为主机字节序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `ntoh(data, len)` {#ntoh-data}

{{signature:riwo.core.endian.ntoh-data}}

将网络字节序（大端）转换为主机字节序。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `reverse(arithmetic)` {#reverse-arithmetic}

{{signature:riwo.core.endian.reverse-arithmetic}}

无条件反转每个值内部的字节顺序。按值返回转换后的算术值。

### `reverse(enum)` {#reverse-enum}

{{signature:riwo.core.endian.reverse-enum}}

无条件反转每个值内部的字节顺序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `reverse(data, len)` {#reverse-data}

{{signature:riwo.core.endian.reverse-data}}

无条件反转每个值内部的字节顺序。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `to_big_endian(arithmetic)` {#to-big-endian-arithmetic}

{{signature:riwo.core.endian.to-big-endian-arithmetic}}

将本机表示转换为大端字节序。按值返回转换后的算术值。

### `to_big_endian(enum)` {#to-big-endian-enum}

{{signature:riwo.core.endian.to-big-endian-enum}}

将本机表示转换为大端字节序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `to_big_endian(data, len)` {#to-big-endian-data}

{{signature:riwo.core.endian.to-big-endian-data}}

将本机表示转换为大端字节序。就地处理 `len` 个元素，默认处理一个，返回原指针。

### `to_little_endian(arithmetic)` {#to-little-endian-arithmetic}

{{signature:riwo.core.endian.to-little-endian-arithmetic}}

将本机表示转换为小端字节序。按值返回转换后的算术值。

### `to_little_endian(enum)` {#to-little-endian-enum}

{{signature:riwo.core.endian.to-little-endian-enum}}

将本机表示转换为小端字节序。使用相同宽度的无符号整数转换，再将结果转回原枚举类型。

### `to_little_endian(data, len)` {#to-little-endian-data}

{{signature:riwo.core.endian.to-little-endian-data}}

将本机表示转换为小端字节序。就地处理 `len` 个元素，默认处理一个，返回原指针。

## 参见 {#related}

- {{page:api.core.serialization}}
- {{page:api.core.buffers}}
