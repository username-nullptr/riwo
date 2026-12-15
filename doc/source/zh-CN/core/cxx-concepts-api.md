Core 提供算术、可调用、对象和时间类型的概念与 traits。可以在约束中使用它们，声明 API 所需的类型属性。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/cxx/concepts.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

使用 `callable<Func, Args...>` 检查直接调用表达式是否成立，其中参数的值类别由 `Args...` 指定。需要返回类型恰好匹配 `Res` 时使用 `callable_ret<Func, Res, Args...>`。`function` 和 `void_function` 则通过函数 traits 判断类型。提供 `_p` 形式的概念会先移除待检查类型的 cv 限定符和引用。时间 traits 识别精确的 `std::chrono::time_point` 和 `std::chrono::duration` 特化。`optional_value` 使用标准的复制构造或移动构造概念。

### 示例 <a name="example"></a>

```cpp
#include <riwo/core/cxx/concepts.h>

using duration_t = const std::chrono::seconds&;
static_assert(riwo::concepts::duration_p<duration_t>);
static_assert(not riwo::concepts::duration<duration_t>);
auto to_flag = [](int n) { return n != 0; };
static_assert(riwo::concepts::callable_ret<decltype(to_flag), bool, int>);
```

## 错误 <a name="errors"></a>

这些声明不会在运行时抛出异常。概念不满足时，受约束的模板不可用。traits 别名和变量模板可用于 `static_assert`；无效模板参数会在编译期报错。

## 声明 <a name="declarations"></a>

### `riwo::is_float` <a name="is-float"></a>

<!-- signature:riwo.core.cxx.concepts.is-float -->

`std::is_floating_point<T>` 的别名。

### `riwo::is_float_v` <a name="is-float-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-float-v -->

读取 `is_float` 的编译期成员 `value`。

### `riwo::is_bool` <a name="is-bool"></a>

<!-- signature:riwo.core.cxx.concepts.is-bool -->

检查类型是否恰好为 `bool`。

### `riwo::is_bool_v` <a name="is-bool-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-bool-v -->

读取 `is_bool` 的编译期成员 `value`。

### `riwo::is_dsame` <a name="is-dsame"></a>

<!-- signature:riwo.core.cxx.concepts.is-dsame -->

比较 `std::decay_t<T0>` 与 `T1`。

### `riwo::is_dsame_v` <a name="is-dsame-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-dsame-v -->

读取 `is_dsame` 的编译期成员 `value`。

### `riwo::is_time_point` <a name="is-time-point"></a>

<!-- signature:riwo.core.cxx.concepts.is-time-point -->

`std::chrono::time_point` 的特化返回 true。

### `riwo::is_time_point_v` <a name="is-time-point-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-time-point-v -->

读取 `is_time_point` 的编译期成员 `value`。

### `riwo::is_duration` <a name="is-duration"></a>

<!-- signature:riwo.core.cxx.concepts.is-duration -->

`std::chrono::duration` 的特化返回 true。

### `riwo::is_duration_v` <a name="is-duration-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-duration-v -->

读取 `is_duration` 的编译期成员 `value`。

### `riwo::is_time` <a name="is-time"></a>

<!-- signature:riwo.core.cxx.concepts.is-time -->

精确匹配 chrono 时间点或时长类型时返回 true。

### `riwo::is_time_v` <a name="is-time-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-time-v -->

读取 `is_time` 的编译期成员 `value`。

### `riwo::concepts::arithmetic` <a name="concepts-arithmetic"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-arithmetic -->

检查 `std::is_arithmetic_v<T>`。

### `riwo::concepts::arithmetic_p` <a name="concepts-arithmetic-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-arithmetic-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `arithmetic`。

### `riwo::concepts::integral` <a name="concepts-integral"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-integral -->

检查 `std::integral<T>`。

### `riwo::concepts::integral_p` <a name="concepts-integral-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-integral-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `integral`。

### `riwo::concepts::floating` <a name="concepts-floating"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-floating -->

检查 `std::floating_point<T>`。

### `riwo::concepts::floating_p` <a name="concepts-floating-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-floating-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `floating`。

### `riwo::concepts::enumerate` <a name="concepts-enumerate"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-enumerate -->

检查 `std::is_enum_v<T>`。

### `riwo::concepts::enumerate_p` <a name="concepts-enumerate-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-enumerate-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `enumerate`。

### `riwo::concepts::pointer` <a name="concepts-pointer"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-pointer -->

接受 `std::is_pointer_v<T>` 识别的对象指针和函数指针。

### `riwo::concepts::pointer_p` <a name="concepts-pointer-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-pointer-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `pointer`。

### `riwo::concepts::rvalue_reference` <a name="concepts-rvalue-reference"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-rvalue-reference -->

接受右值引用类型。

### `riwo::concepts::trivial` <a name="concepts-trivial"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivial -->

检查 `std::is_trivial_v<T>`。

### `riwo::concepts::trivially_constructible` <a name="concepts-trivially-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-constructible -->

检查无参数的平凡构造。

### `riwo::concepts::trivially_destructible` <a name="concepts-trivially-destructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-destructible -->

检查析构是否平凡。

### `riwo::concepts::trivially_copy_constructible` <a name="concepts-trivially-copy-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-copy-constructible -->

检查复制构造是否平凡。

### `riwo::concepts::trivially_copyable` <a name="concepts-trivially-copyable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-copyable -->

检查 `std::is_trivially_copyable_v<T>`。

### `riwo::concepts::trivially_assignable` <a name="concepts-trivially-assignable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-assignable -->

检查将 `U` 表达式赋给 `T` 表达式是否平凡。

### `riwo::concepts::trivially_copy_assignable` <a name="concepts-trivially-copy-assignable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-copy-assignable -->

检查复制赋值是否平凡。

### `riwo::concepts::function` <a name="concepts-function"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-function -->

检查 `is_function_v<Func>`，其中包含可识别的函数对象和成员函数指针。

### `riwo::concepts::void_function` <a name="concepts-void-function"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-void-function -->

检查 `is_void_func_v<T>`，该概念具有相同的签名要求。

### `riwo::concepts::callable` <a name="concepts-callable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable -->

要求直接调用表达式 `func(std::forward<Args>(args)...)` 有效。

### `riwo::concepts::callable_ret` <a name="concepts-callable-ret"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-ret -->

要求调用有效且结果类型恰好为 `Res`。

### `riwo::concepts::callable_noret` <a name="concepts-callable-noret"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-noret -->

要求调用有效且结果类型与 `Res` 不同。

### `riwo::concepts::callable_void` <a name="concepts-callable-void"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-void -->

要求调用有效且结果类型为 `void`。

### `riwo::concepts::callable_novoid` <a name="concepts-callable-novoid"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-novoid -->

要求调用有效且结果类型为非 `void`。

### `riwo::concepts::std_func_temp` <a name="concepts-std-func-temp"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-std-func-temp -->

检查能否从 `Func*` 构造 `std::function<Func>`。

### `riwo::concepts::constructible` <a name="concepts-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-constructible -->

检查 `std::constructible_from<Struct, Args...>`。

### `riwo::concepts::assignable` <a name="concepts-assignable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-assignable -->

检查 `std::assignable_from<L, R>`。

### `riwo::concepts::copyable` <a name="concepts-copyable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copyable -->

检查 `std::copyable<T>`，其中包含复制和移动赋值要求。

### `riwo::concepts::copy_constructible` <a name="concepts-copy-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copy-constructible -->

检查 `std::copy_constructible<T>`。

### `riwo::concepts::movable` <a name="concepts-movable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-movable -->

检查 `std::movable<T>`，其中包含移动赋值和交换要求。

### `riwo::concepts::move_constructible` <a name="concepts-move-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-move-constructible -->

检查 `std::move_constructible<T>`。

### `riwo::concepts::copymovable` <a name="concepts-copymovable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copymovable -->

要求同时满足 `copyable<T>` 和 `movable<T>`。

### `riwo::concepts::copymove_constructible` <a name="concepts-copymove-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copymove-constructible -->

要求同时可复制构造和移动构造。

### `riwo::concepts::copy_or_movable` <a name="concepts-copy-or-movable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copy-or-movable -->

要求满足 `copyable<T>` 和 `movable<T>` 中的至少一项。

### `riwo::concepts::copy_or_move_constructible` <a name="concepts-copy-or-move-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copy-or-move-constructible -->

要求可复制构造或可移动构造。

### `riwo::concepts::optional_value` <a name="concepts-optional-value"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-optional-value -->

使用 `copy_or_move_constructible<T>` 约束可选值的类型。

### `riwo::concepts::optional_value_p` <a name="concepts-optional-value-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-optional-value-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `optional_value`。

### `riwo::concepts::base_of` <a name="concepts-base-of"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-base-of -->

检查 `std::is_base_of_v<Base, T>`。概念的第一个参数为派生类型。

### `riwo::concepts::all_types` <a name="concepts-all-types"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-all-types -->

将每个参数类型去除 cv 和引用限定后与 `T` 比较。空参数包满足该概念。

### `riwo::concepts::time_point` <a name="concepts-time-point"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time-point -->

接受精确匹配的 chrono 时间点特化。

### `riwo::concepts::time_point_p` <a name="concepts-time-point-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time-point-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `time_point`。

### `riwo::concepts::duration` <a name="concepts-duration"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-duration -->

接受精确匹配的 `std::chrono::duration` 特化。

### `riwo::concepts::duration_p` <a name="concepts-duration-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-duration-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `duration`。

### `riwo::concepts::time` <a name="concepts-time"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time -->

接受精确匹配的 chrono 时间点或时长特化。

### `riwo::concepts::time_p` <a name="concepts-time-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time-p -->

先去除待检查类型的 cv 限定符和引用，再检查 `time`。

## 相关内容 <a name="related"></a>

函数签名检查见[函数 traits 参考](cxx-function-traits-api.md)，Core 的 chrono 与整数别名见[类型别名参考](cxx-type-traits-api.md)。
