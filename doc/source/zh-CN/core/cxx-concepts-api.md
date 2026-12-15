Core 提供算术、可调用、对象和时间类型的概念与 traits。可以在约束中使用它们，声明 API 所需的类型属性。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/cxx/concepts.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 {#behavior}

使用 `callable<Func, Args...>` 检查直接调用表达式是否成立，其中参数的值类别由 `Args...` 指定。需要返回类型恰好匹配 `Res` 时使用 `callable_ret<Func, Res, Args...>`。`function` 和 `void_function` 则通过函数 traits 判断类型。提供 `_p` 形式的概念会先移除待检查类型的 cv 限定符和引用。时间 traits 识别精确的 `std::chrono::time_point` 和 `std::chrono::duration` 特化。`optional_value` 使用标准的复制构造或移动构造概念。

### 示例 {#example}

```cpp
#include <riwo/core/cxx/concepts.h>

using duration_t = const std::chrono::seconds&;
static_assert(riwo::concepts::duration_p<duration_t>);
static_assert(not riwo::concepts::duration<duration_t>);
auto to_flag = [](int n) { return n != 0; };
static_assert(riwo::concepts::callable_ret<decltype(to_flag), bool, int>);
```

## 错误 {#errors}

这些声明不会在运行时抛出异常。概念不满足时，受约束的模板不可用。traits 别名和变量模板可用于 `static_assert`；无效模板参数会在编译期报错。

## 声明 {#declarations}

### `riwo::is_float` {#is-float}

{{signature:riwo.core.cxx.concepts.is-float}}

`std::is_floating_point<T>` 的别名。

### `riwo::is_float_v` {#is-float-v}

{{signature:riwo.core.cxx.concepts.is-float-v}}

读取 `is_float` 的编译期成员 `value`。

### `riwo::is_bool` {#is-bool}

{{signature:riwo.core.cxx.concepts.is-bool}}

检查类型是否恰好为 `bool`。

### `riwo::is_bool_v` {#is-bool-v}

{{signature:riwo.core.cxx.concepts.is-bool-v}}

读取 `is_bool` 的编译期成员 `value`。

### `riwo::is_dsame` {#is-dsame}

{{signature:riwo.core.cxx.concepts.is-dsame}}

比较 `std::decay_t<T0>` 与 `T1`。

### `riwo::is_dsame_v` {#is-dsame-v}

{{signature:riwo.core.cxx.concepts.is-dsame-v}}

读取 `is_dsame` 的编译期成员 `value`。

### `riwo::is_time_point` {#is-time-point}

{{signature:riwo.core.cxx.concepts.is-time-point}}

`std::chrono::time_point` 的特化返回 true。

### `riwo::is_time_point_v` {#is-time-point-v}

{{signature:riwo.core.cxx.concepts.is-time-point-v}}

读取 `is_time_point` 的编译期成员 `value`。

### `riwo::is_duration` {#is-duration}

{{signature:riwo.core.cxx.concepts.is-duration}}

`std::chrono::duration` 的特化返回 true。

### `riwo::is_duration_v` {#is-duration-v}

{{signature:riwo.core.cxx.concepts.is-duration-v}}

读取 `is_duration` 的编译期成员 `value`。

### `riwo::is_time` {#is-time}

{{signature:riwo.core.cxx.concepts.is-time}}

精确匹配 chrono 时间点或时长类型时返回 true。

### `riwo::is_time_v` {#is-time-v}

{{signature:riwo.core.cxx.concepts.is-time-v}}

读取 `is_time` 的编译期成员 `value`。

### `riwo::concepts::arithmetic` {#concepts-arithmetic}

{{signature:riwo.core.cxx.concepts.concepts-arithmetic}}

检查 `std::is_arithmetic_v<T>`。

### `riwo::concepts::arithmetic_p` {#concepts-arithmetic-p}

{{signature:riwo.core.cxx.concepts.concepts-arithmetic-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `arithmetic`。

### `riwo::concepts::integral` {#concepts-integral}

{{signature:riwo.core.cxx.concepts.concepts-integral}}

检查 `std::integral<T>`。

### `riwo::concepts::integral_p` {#concepts-integral-p}

{{signature:riwo.core.cxx.concepts.concepts-integral-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `integral`。

### `riwo::concepts::floating` {#concepts-floating}

{{signature:riwo.core.cxx.concepts.concepts-floating}}

检查 `std::floating_point<T>`。

### `riwo::concepts::floating_p` {#concepts-floating-p}

{{signature:riwo.core.cxx.concepts.concepts-floating-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `floating`。

### `riwo::concepts::enumerate` {#concepts-enumerate}

{{signature:riwo.core.cxx.concepts.concepts-enumerate}}

检查 `std::is_enum_v<T>`。

### `riwo::concepts::enumerate_p` {#concepts-enumerate-p}

{{signature:riwo.core.cxx.concepts.concepts-enumerate-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `enumerate`。

### `riwo::concepts::pointer` {#concepts-pointer}

{{signature:riwo.core.cxx.concepts.concepts-pointer}}

接受 `std::is_pointer_v<T>` 识别的对象指针和函数指针。

### `riwo::concepts::pointer_p` {#concepts-pointer-p}

{{signature:riwo.core.cxx.concepts.concepts-pointer-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `pointer`。

### `riwo::concepts::rvalue_reference` {#concepts-rvalue-reference}

{{signature:riwo.core.cxx.concepts.concepts-rvalue-reference}}

接受右值引用类型。

### `riwo::concepts::trivial` {#concepts-trivial}

{{signature:riwo.core.cxx.concepts.concepts-trivial}}

检查 `std::is_trivial_v<T>`。

### `riwo::concepts::trivially_constructible` {#concepts-trivially-constructible}

{{signature:riwo.core.cxx.concepts.concepts-trivially-constructible}}

检查无参数的平凡构造。

### `riwo::concepts::trivially_destructible` {#concepts-trivially-destructible}

{{signature:riwo.core.cxx.concepts.concepts-trivially-destructible}}

检查析构是否平凡。

### `riwo::concepts::trivially_copy_constructible` {#concepts-trivially-copy-constructible}

{{signature:riwo.core.cxx.concepts.concepts-trivially-copy-constructible}}

检查复制构造是否平凡。

### `riwo::concepts::trivially_copyable` {#concepts-trivially-copyable}

{{signature:riwo.core.cxx.concepts.concepts-trivially-copyable}}

检查 `std::is_trivially_copyable_v<T>`。

### `riwo::concepts::trivially_assignable` {#concepts-trivially-assignable}

{{signature:riwo.core.cxx.concepts.concepts-trivially-assignable}}

检查将 `U` 表达式赋给 `T` 表达式是否平凡。

### `riwo::concepts::trivially_copy_assignable` {#concepts-trivially-copy-assignable}

{{signature:riwo.core.cxx.concepts.concepts-trivially-copy-assignable}}

检查复制赋值是否平凡。

### `riwo::concepts::function` {#concepts-function}

{{signature:riwo.core.cxx.concepts.concepts-function}}

检查 `is_function_v<Func>`，其中包含可识别的函数对象和成员函数指针。

### `riwo::concepts::void_function` {#concepts-void-function}

{{signature:riwo.core.cxx.concepts.concepts-void-function}}

检查 `is_void_func_v<T>`，该概念具有相同的签名要求。

### `riwo::concepts::callable` {#concepts-callable}

{{signature:riwo.core.cxx.concepts.concepts-callable}}

要求直接调用表达式 `func(std::forward<Args>(args)...)` 有效。

### `riwo::concepts::callable_ret` {#concepts-callable-ret}

{{signature:riwo.core.cxx.concepts.concepts-callable-ret}}

要求调用有效且结果类型恰好为 `Res`。

### `riwo::concepts::callable_noret` {#concepts-callable-noret}

{{signature:riwo.core.cxx.concepts.concepts-callable-noret}}

要求调用有效且结果类型与 `Res` 不同。

### `riwo::concepts::callable_void` {#concepts-callable-void}

{{signature:riwo.core.cxx.concepts.concepts-callable-void}}

要求调用有效且结果类型为 `void`。

### `riwo::concepts::callable_novoid` {#concepts-callable-novoid}

{{signature:riwo.core.cxx.concepts.concepts-callable-novoid}}

要求调用有效且结果类型为非 `void`。

### `riwo::concepts::std_func_temp` {#concepts-std-func-temp}

{{signature:riwo.core.cxx.concepts.concepts-std-func-temp}}

检查能否从 `Func*` 构造 `std::function<Func>`。

### `riwo::concepts::constructible` {#concepts-constructible}

{{signature:riwo.core.cxx.concepts.concepts-constructible}}

检查 `std::constructible_from<Struct, Args...>`。

### `riwo::concepts::assignable` {#concepts-assignable}

{{signature:riwo.core.cxx.concepts.concepts-assignable}}

检查 `std::assignable_from<L, R>`。

### `riwo::concepts::copyable` {#concepts-copyable}

{{signature:riwo.core.cxx.concepts.concepts-copyable}}

检查 `std::copyable<T>`，其中包含复制和移动赋值要求。

### `riwo::concepts::copy_constructible` {#concepts-copy-constructible}

{{signature:riwo.core.cxx.concepts.concepts-copy-constructible}}

检查 `std::copy_constructible<T>`。

### `riwo::concepts::movable` {#concepts-movable}

{{signature:riwo.core.cxx.concepts.concepts-movable}}

检查 `std::movable<T>`，其中包含移动赋值和交换要求。

### `riwo::concepts::move_constructible` {#concepts-move-constructible}

{{signature:riwo.core.cxx.concepts.concepts-move-constructible}}

检查 `std::move_constructible<T>`。

### `riwo::concepts::copymovable` {#concepts-copymovable}

{{signature:riwo.core.cxx.concepts.concepts-copymovable}}

要求同时满足 `copyable<T>` 和 `movable<T>`。

### `riwo::concepts::copymove_constructible` {#concepts-copymove-constructible}

{{signature:riwo.core.cxx.concepts.concepts-copymove-constructible}}

要求同时可复制构造和移动构造。

### `riwo::concepts::copy_or_movable` {#concepts-copy-or-movable}

{{signature:riwo.core.cxx.concepts.concepts-copy-or-movable}}

要求满足 `copyable<T>` 和 `movable<T>` 中的至少一项。

### `riwo::concepts::copy_or_move_constructible` {#concepts-copy-or-move-constructible}

{{signature:riwo.core.cxx.concepts.concepts-copy-or-move-constructible}}

要求可复制构造或可移动构造。

### `riwo::concepts::optional_value` {#concepts-optional-value}

{{signature:riwo.core.cxx.concepts.concepts-optional-value}}

使用 `copy_or_move_constructible<T>` 约束可选值的类型。

### `riwo::concepts::optional_value_p` {#concepts-optional-value-p}

{{signature:riwo.core.cxx.concepts.concepts-optional-value-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `optional_value`。

### `riwo::concepts::base_of` {#concepts-base-of}

{{signature:riwo.core.cxx.concepts.concepts-base-of}}

检查 `std::is_base_of_v<Base, T>`。概念的第一个参数为派生类型。

### `riwo::concepts::all_types` {#concepts-all-types}

{{signature:riwo.core.cxx.concepts.concepts-all-types}}

将每个参数类型去除 cv 和引用限定后与 `T` 比较。空参数包满足该概念。

### `riwo::concepts::time_point` {#concepts-time-point}

{{signature:riwo.core.cxx.concepts.concepts-time-point}}

接受精确匹配的 chrono 时间点特化。

### `riwo::concepts::time_point_p` {#concepts-time-point-p}

{{signature:riwo.core.cxx.concepts.concepts-time-point-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `time_point`。

### `riwo::concepts::duration` {#concepts-duration}

{{signature:riwo.core.cxx.concepts.concepts-duration}}

接受精确匹配的 `std::chrono::duration` 特化。

### `riwo::concepts::duration_p` {#concepts-duration-p}

{{signature:riwo.core.cxx.concepts.concepts-duration-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `duration`。

### `riwo::concepts::time` {#concepts-time}

{{signature:riwo.core.cxx.concepts.concepts-time}}

接受精确匹配的 chrono 时间点或时长特化。

### `riwo::concepts::time_p` {#concepts-time-p}

{{signature:riwo.core.cxx.concepts.concepts-time-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `time`。

## 相关内容 {#related}

函数签名检查见[函数 traits 参考]({{page:api.core.cxx-function-traits}})，Core 的 chrono 与整数别名见[类型别名参考]({{page:api.core.cxx-type-traits}})。
