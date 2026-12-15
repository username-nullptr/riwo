检查类型是否存在，并构造元素类型互异的元组或 variant。

## 头文件与 CMake {#header-and-cmake}

```cpp
#include <riwo/core/cxx/aggregate_template.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 {#behavior}

成员检查按精确类型比较。`remove_repeat_t` 从左到右遍历类型，把首次遇到的类型插入结果最前端。输入 `int, double, int` 时结果顺序是 `double, int`。通过数字索引访问 variant 时请考虑这一顺序。

### 示例 {#example}

```cpp
using types_t = std::tuple<int, double, int>;
static_assert(riwo::is_contained_in_v<types_t, double>);
static_assert(std::is_same_v<riwo::remove_repeat_t<types_t>, std::tuple<double, int>>);
```

## 错误与生命周期 {#errors}

`remove_repeat` 的主模板未给其他聚合类型提供结果。请传入元组或 variant。

## 声明 {#declarations}

### `riwo::has_tof_args` {#has-tof-args}

{{signature:riwo.core.aggregate-types.has-tof-args}}

检查 `T` 是否与 `Args...` 中的某个类型完全一致。空参数包得到假。

### `riwo::has_tof_args_v` {#has-tof-args-v}

{{signature:riwo.core.aggregate-types.has-tof-args-v}}

把 `has_tof_args` 的结果公开为编译期布尔值，供约束和 `if constexpr` 使用。

### `riwo::is_tuple` {#is-tuple}

{{signature:riwo.core.aggregate-types.is-tuple}}

识别 `std::tuple<Args...>`，包括空元组。

### `riwo::is_tuple_v` {#is-tuple-v}

{{signature:riwo.core.aggregate-types.is-tuple-v}}

把 `is_tuple` 的结果公开为编译期布尔值，供约束和 `if constexpr` 使用。

### `riwo::is_variant` {#is-variant}

{{signature:riwo.core.aggregate-types.is-variant}}

匹配单个 `std::variant<Args...>` 类型。

### `riwo::is_variant_v` {#is-variant-v}

{{signature:riwo.core.aggregate-types.is-variant-v}}

把 `is_variant` 的结果公开为编译期布尔值，供约束和 `if constexpr` 使用。

### `riwo::is_contained_in` {#is-contained-in}

{{signature:riwo.core.aggregate-types.is-contained-in}}

检查元组或 variant 是否包含指定类型。第一个参数传入聚合类型，第二个参数传入元素类型。其他聚合类型使用结果为假的主模板。

### `riwo::is_contained_in_v` {#is-contained-in-v}

{{signature:riwo.core.aggregate-types.is-contained-in-v}}

把 `is_contained_in` 的结果公开为编译期布尔值，供约束和 `if constexpr` 使用。

### `riwo::remove_repeat` {#remove-repeat}

{{signature:riwo.core.aggregate-types.remove-repeat}}

元组和 variant 的特化通过 `type` 提供结果。算法将首次遇到的类型插入结果最前端。空元组仍为空元组。

### `riwo::remove_repeat_t` {#remove-repeat-t}

{{signature:riwo.core.aggregate-types.remove-repeat-t}}

取 `remove_repeat<T>` 的嵌套 `type`，结果仍为原来的元组或 variant 类型族。

## 参见 {#related}

- {{page:api.core.type-tools}}
- {{page:api.core.cxx-type-traits}}
