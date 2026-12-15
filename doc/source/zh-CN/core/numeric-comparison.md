比较两个算术值。遇到浮点操作数时使用 Riwo 的绝对误差判断。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/operators.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

对于浮点输入，容差由表达式类型决定，不随数值大小变化。差值正好等于 epsilon 时，`equality()` 返回假。

### 示例 <a name="example"></a>

```cpp
static_assert(riwo::equality(42, 42));
static_assert(riwo::equal_less(2, 3));
```

## 错误与生命周期 <a name="errors"></a>

混合算术类型沿用底层运算符的语言转换规则。差值为 NaN 时无法通过 epsilon 检查。

## 声明 <a name="declarations"></a>

### `riwo::equality` <a name="equality"></a>

<!-- signature:riwo.core.numeric-comparison.equality -->

整数使用 `==`。任一操作数为浮点数时，检查绝对差是否严格小于差值类型的机器 epsilon。

### `riwo::nequality` <a name="nequality"></a>

<!-- signature:riwo.core.numeric-comparison.nequality -->

返回 `equality(a, b)` 的逻辑非。

### `riwo::equal_greater` <a name="equal-greater"></a>

<!-- signature:riwo.core.numeric-comparison.equal-greater -->

在 `a > b` 或 `equality(a, b)` 成立时返回真。

### `riwo::equal_less` <a name="equal-less"></a>

<!-- signature:riwo.core.numeric-comparison.equal-less -->

在 `a < b` 或 `equality(a, b)` 成立时返回真。

## 参见 <a name="related"></a>

- [Core 类型概念](cxx-concepts-api.md)
- [类型名与引用](type-tools.md)
