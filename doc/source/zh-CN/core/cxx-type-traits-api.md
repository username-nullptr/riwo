此头文件为标准 chrono 类型提供简写别名，并定义固定宽度字节映射和指针宽度整数类型。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/cxx/type_traits.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

`duration` 和 `time_point` 分别别名到对应的 `std::chrono` 模板。命名时长别名使用从纳秒到年的标准周期。`byte_type<N>` 为 1、2、4 或 8 字节宽度提供有符号和无符号整数类型。`byte_unsigned_t<N>` 和 `byte_signed_t<N>` 选择对应的嵌套类型。`sizeof_type<T>` 继承 `sizeof(T)` 对应的映射，并通过 `bytes` 暴露字节数。`uintptr_t` 和 `intptr_t` 使用 `void*` 的无符号或有符号映射，因此宽度由目标 ABI 决定。

### 示例 <a name="example"></a>

```cpp
#include <riwo/core/cxx/type_traits.h>
#include <cstdint>

static_assert(std::is_same_v<riwo::byte_unsigned_t<2>, std::uint16_t>);
static_assert(sizeof(riwo::intptr_t) == sizeof(void*));
using three_bytes_t = std::uint8_t[3];
static_assert(riwo::sizeof_type<three_bytes_t>::bytes == 3);
```

## 错误 <a name="errors"></a>

`byte_type<N>` 在宽度为 1、2、4、8 之外时未提供整数成员别名。只要 `sizeof(T)` 有效，其他宽度仍可读取 `sizeof_type<T>::bytes`。命名这些宽度的有符号或无符号别名会导致编译错误。

## 声明 <a name="declarations"></a>

### `riwo::size_t` <a name="size-t"></a>

<!-- signature:riwo.core.cxx.type-traits.size-t -->

`std::size_t` 的别名。

### `riwo::duration` <a name="duration"></a>

<!-- signature:riwo.core.cxx.type-traits.duration -->

`std::chrono::duration` 的别名。

### `riwo::nanoseconds` <a name="nanoseconds"></a>

<!-- signature:riwo.core.cxx.type-traits.nanoseconds -->

`std::chrono::nanoseconds` 的别名。

### `riwo::microseconds` <a name="microseconds"></a>

<!-- signature:riwo.core.cxx.type-traits.microseconds -->

`std::chrono::microseconds` 的别名。

### `riwo::milliseconds` <a name="milliseconds"></a>

<!-- signature:riwo.core.cxx.type-traits.milliseconds -->

`std::chrono::milliseconds` 的别名。

### `riwo::seconds` <a name="seconds"></a>

<!-- signature:riwo.core.cxx.type-traits.seconds -->

`std::chrono::seconds` 的别名。

### `riwo::minutes` <a name="minutes"></a>

<!-- signature:riwo.core.cxx.type-traits.minutes -->

`std::chrono::minutes` 的别名。

### `riwo::hours` <a name="hours"></a>

<!-- signature:riwo.core.cxx.type-traits.hours -->

`std::chrono::hours` 的别名。

### `riwo::days` <a name="days"></a>

<!-- signature:riwo.core.cxx.type-traits.days -->

`std::chrono::days` 的别名。

### `riwo::weeks` <a name="weeks"></a>

<!-- signature:riwo.core.cxx.type-traits.weeks -->

`std::chrono::weeks` 的别名。

### `riwo::months` <a name="months"></a>

<!-- signature:riwo.core.cxx.type-traits.months -->

`std::chrono::months` 的别名。

### `riwo::years` <a name="years"></a>

<!-- signature:riwo.core.cxx.type-traits.years -->

`std::chrono::years` 的别名。

### `riwo::time_point` <a name="time-point"></a>

<!-- signature:riwo.core.cxx.type-traits.time-point -->

`std::chrono::time_point` 的别名。

### `riwo::byte_type` <a name="byte-type"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type -->

为 1、2、4、8 字节提供精确宽度的有符号和无符号别名。其他宽度使用空的主模板。

### `riwo::byte_type<1>::unsigned_t` <a name="byte-type-1-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-1-unsigned-t -->

表示宽度为 1 字节的整数类型 `uint8_t`。

### `riwo::byte_type<1>::signed_t` <a name="byte-type-1-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-1-signed-t -->

表示宽度为 1 字节的整数类型 `int8_t`。

### `riwo::byte_type<2>::unsigned_t` <a name="byte-type-2-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-2-unsigned-t -->

表示宽度为 2 字节的整数类型 `uint16_t`。

### `riwo::byte_type<2>::signed_t` <a name="byte-type-2-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-2-signed-t -->

表示宽度为 2 字节的整数类型 `int16_t`。

### `riwo::byte_type<4>::unsigned_t` <a name="byte-type-4-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-4-unsigned-t -->

表示宽度为 4 字节的整数类型 `uint32_t`。

### `riwo::byte_type<4>::signed_t` <a name="byte-type-4-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-4-signed-t -->

表示宽度为 4 字节的整数类型 `int32_t`。

### `riwo::byte_type<8>::unsigned_t` <a name="byte-type-8-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-8-unsigned-t -->

表示宽度为 8 字节的整数类型 `uint64_t`。

### `riwo::byte_type<8>::signed_t` <a name="byte-type-8-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-8-signed-t -->

表示宽度为 8 字节的整数类型 `int64_t`。

### `riwo::byte_unsigned_t` <a name="byte-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-unsigned-t -->

选取 `byte_type<N>::unsigned_t`。

### `riwo::byte_signed_t` <a name="byte-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-signed-t -->

选取 `byte_type<N>::signed_t`。

### `riwo::sizeof_type` <a name="sizeof-type"></a>

<!-- signature:riwo.core.cxx.type-traits.sizeof-type -->

提供 `bytes` 并继承 `byte_type<sizeof(T)>` 提供的成员别名。

### `riwo::sizeof_type::bytes` <a name="sizeof-type-bytes"></a>

<!-- signature:riwo.core.cxx.type-traits.sizeof-type-bytes -->

等于 `sizeof(T)`，包括字节映射未定义整数别名的宽度。

### `riwo::uintptr_t` <a name="uintptr-t"></a>

<!-- signature:riwo.core.cxx.type-traits.uintptr-t -->

选取宽度为 `sizeof(void*)` 的无符号整数别名。

### `riwo::intptr_t` <a name="intptr-t"></a>

<!-- signature:riwo.core.cxx.type-traits.intptr-t -->

选取宽度为 `sizeof(void*)` 的有符号整数别名。

## 相关内容 <a name="related"></a>

时间点和时长谓词见[Core 类型概念](cxx-concepts-api.md)。
