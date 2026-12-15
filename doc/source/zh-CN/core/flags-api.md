使用 `riwo::flags<Enum>` 存储同一种枚举类型组成的位掩码。底层存储为 `uint32_t`，支持按枚举值执行位集合操作。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含所需的头文件 `<riwo/core/flags.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

枚举值应表示位掩码。默认对象的掩码为空。列表构造用按位或合并各项。`test_flag(f)` 要求 `f` 的所有位都已置位，零掩码只匹配空对象。`set_flag(f, false)` 清除指定的位，并返回当前对象以便链式调用。

复合位运算会更新当前掩码，对应的非赋值形式生成新的 `flags` 值。比较使用掩码数值。取反先按位求反，再经过枚举类型转换。如果枚举只定义了部分位，可按有效位掩码过滤结果。

声明宏创建类型别名。在枚举所属的命名空间中使用运算符宏，可以增加枚举与枚举、枚举与 flags 之间的按位或重载。

### 示例 <a name="example"></a>

在枚举所属的命名空间声明掩码和枚举运算符。示例先置位两个标志，再清除写入标志。

```cpp
#include <riwo/core/flags.h>
#include <cstdint>
namespace example {
enum class flag : std::uint32_t { none = 0, read = 1, write = 2 };
RIWO_DECLARE_FLAGS(flags_t, flag);
RIWO_DECLARE_OPERATORS_FOR_FLAGS(flags_t)
}
void check() {
	auto both = example::flag::read | example::flag::write;
	both.set_flag(example::flag::write, false);
	auto has_read = both.test_flag(example::flag::read);
}
```

## 错误与边界情况 <a name="errors"></a>

枚举和整数掩码概念都将表示限制在不超过 32 位的类型。转换遵循目标算术类型或枚举类型的 C++ 转换规则。并发修改同一掩码时，调用方须同步。

## 声明 <a name="declarations"></a>

### `riwo::concepts::flag_template` <a name="flags-flag-template"></a>

<!-- signature:riwo.core.flags.flag-template -->

要求枚举类型的存储宽度不超过 uint32_t。

### `riwo::concepts::flag_number` <a name="flags-flag-number"></a>

<!-- signature:riwo.core.flags.flag-number -->

要求整数类型的存储宽度不超过 uint32_t。

### `riwo::flags` <a name="flags-flags"></a>

<!-- signature:riwo.core.flags.flags -->

使用一个 uint32_t 值存储特定枚举类型的位掩码。

### `riwo::flags::enum_t` <a name="flags-enum-t"></a>

<!-- signature:riwo.core.flags.enum-t -->

表示此掩码使用的枚举类型。

### `flags (default)` <a name="flags-constructor-default"></a>

<!-- signature:riwo.core.flags.constructor-default -->

创建空掩码。

### `flags (enum)` <a name="flags-constructor-enum"></a>

<!-- signature:riwo.core.flags.constructor-enum -->

使用单个枚举掩码的数值。

### `flags (copy)` <a name="flags-constructor-copy"></a>

<!-- signature:riwo.core.flags.constructor-copy -->

复制原对象的数值掩码。

### `flags (list)` <a name="flags-constructor-list"></a>

<!-- signature:riwo.core.flags.constructor-list -->

对初始化列表中的掩码按位求或。

### `riwo::flags::operator =` <a name="flags-copy-assignment"></a>

<!-- signature:riwo.core.flags.copy-assignment -->

复制掩码并返回目标对象。

### `operator&= (integer)` <a name="flags-and-assign-integer"></a>

<!-- signature:riwo.core.flags.and-assign-integer -->

使用传入操作数执行按位与，更新并返回当前掩码。

### `operator&= (enum)` <a name="flags-and-assign-enum"></a>

<!-- signature:riwo.core.flags.and-assign-enum -->

使用传入操作数执行按位与，更新并返回当前掩码。

### `operator|= (flags)` <a name="flags-or-assign-flags"></a>

<!-- signature:riwo.core.flags.or-assign-flags -->

使用传入操作数执行按位或，更新并返回当前掩码。

### `operator|= (enum)` <a name="flags-or-assign-enum"></a>

<!-- signature:riwo.core.flags.or-assign-enum -->

使用传入操作数执行按位或，更新并返回当前掩码。

### `operator^= (flags)` <a name="flags-xor-assign-flags"></a>

<!-- signature:riwo.core.flags.xor-assign-flags -->

使用传入操作数执行按位异或，更新并返回当前掩码。

### `operator^= (enum)` <a name="flags-xor-assign-enum"></a>

<!-- signature:riwo.core.flags.xor-assign-enum -->

使用传入操作数执行按位异或，更新并返回当前掩码。

### `operator& (integer)` <a name="flags-and-integer"></a>

<!-- signature:riwo.core.flags.and-integer -->

使用传入操作数执行按位与，并返回新掩码。

### `operator& (enum)` <a name="flags-and-enum"></a>

<!-- signature:riwo.core.flags.and-enum -->

使用传入操作数执行按位与，并返回新掩码。

### `operator| (flags)` <a name="flags-or-flags"></a>

<!-- signature:riwo.core.flags.or-flags -->

使用传入操作数执行按位或，并返回新掩码。

### `operator| (enum)` <a name="flags-or-enum"></a>

<!-- signature:riwo.core.flags.or-enum -->

使用传入操作数执行按位或，并返回新掩码。

### `operator^ (flags)` <a name="flags-xor-flags"></a>

<!-- signature:riwo.core.flags.xor-flags -->

使用传入操作数执行按位异或，并返回新掩码。

### `operator^ (enum)` <a name="flags-xor-enum"></a>

<!-- signature:riwo.core.flags.xor-enum -->

使用传入操作数执行按位异或，并返回新掩码。

### `riwo::flags::operator~` <a name="flags-complement"></a>

<!-- signature:riwo.core.flags.complement -->

按位取反，再经枚举类型转换后返回。

### `riwo::flags::operator!` <a name="flags-empty-test"></a>

<!-- signature:riwo.core.flags.empty-test -->

掩码为空时返回 true。

### `operator<=> (flags)` <a name="flags-compare-flags"></a>

<!-- signature:riwo.core.flags.compare-flags -->

按掩码数值对操作数排序。

### `operator== (flags)` <a name="flags-equal-flags"></a>

<!-- signature:riwo.core.flags.equal-flags -->

比较完整掩码的数值是否相等。

### `operator<=> (enum)` <a name="flags-compare-enum"></a>

<!-- signature:riwo.core.flags.compare-enum -->

按掩码数值对操作数排序。

### `operator== (enum)` <a name="flags-equal-enum"></a>

<!-- signature:riwo.core.flags.equal-enum -->

比较完整掩码的数值是否相等。

### `riwo::flags::operator T` <a name="flags-arithmetic-conversion"></a>

<!-- signature:riwo.core.flags.arithmetic-conversion -->

将存储的位模式转换为指定算术类型。

### `riwo::flags::operator enum_t` <a name="flags-enum-conversion"></a>

<!-- signature:riwo.core.flags.enum-conversion -->

将完整掩码的数值转换为枚举类型。

### `riwo::flags::operator*` <a name="flags-dereference"></a>

<!-- signature:riwo.core.flags.dereference -->

返回 uint32_t 表示。

### `riwo::flags::value` <a name="flags-value"></a>

<!-- signature:riwo.core.flags.value -->

将掩码转换为 T 后返回，默认目标类型为 uint32_t。

### `riwo::flags::test_flag` <a name="flags-test-flag"></a>

<!-- signature:riwo.core.flags.test-flag -->

要求操作数中的所有位都已置位。零操作数只匹配空掩码。

### `riwo::flags::set_flag` <a name="flags-set-flag"></a>

<!-- signature:riwo.core.flags.set-flag -->

置位或清除指定的位，并返回当前掩码。

### `RIWO_DECLARE_FLAGS` <a name="flags-riwo-declare-flags"></a>

<!-- signature:riwo.core.flags.riwo-declare-flags -->

使用传入宏的名称和枚举类型声明类型别名。

### `RIWO_DECLARE_OPERATORS_FOR_FLAGS` <a name="flags-riwo-declare-operators-for-flags"></a>

<!-- signature:riwo.core.flags.riwo-declare-operators-for-flags -->

为指定别名定义枚举与枚举、枚举与 flags 的按位或重载。

## 相关文档 <a name="related"></a>

- [Core 模块](../modules/core-index.md)
- [文本值与参数容器](values-and-parameters-api.md)
