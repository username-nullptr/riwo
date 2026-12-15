`function_traits` 可将受支持的函数签名拆分为返回类型和参数类型。相关谓词用于识别函数指针、函数对象和返回 `void` 的可调用对象。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/cxx/function_traits.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

`function_traits<F>` 提供参数个数、参数类型、返回类型和从零开始编号的参数别名。它支持普通函数类型、自由函数指针和左值引用、成员函数指针、`std::function`，以及具有单一非模板调用运算符的可调用对象。成员函数指针特化覆盖 `const`、`volatile` 和 `noexcept` 的全部组合，成员函数须没有引用限定符。

`function_traits_base<R, Args...>` 提供通用的无限定签名。限定函数类型与成员指针的特化 `type` 别名省略 `const`、`volatile` 和 `noexcept`。对可调用对象，主模板的 `type` 是传入的对象类型，`is_member_func` 为 false。对成员函数指针，`class_t` 给出声明类。`std::function<R(Args...)>` 复用 `R(Args...)` 的 traits。

### 示例 <a name="example"></a>

```cpp
#include <riwo/core/cxx/function_traits.h>

struct counter {
	int add(short delta) const noexcept;
};
using traits_t = riwo::function_traits<decltype(&counter::add)>;
static_assert(traits_t::is_member_func);
static_assert(std::is_same_v<traits_t::class_t, counter>);
static_assert(std::is_same_v<traits_t::return_type, int>);
static_assert(std::is_same_v<traits_t::arg_type_t<0>, short>);
```

## 错误 <a name="errors"></a>

参数索引须小于 `arg_count`。主模板使用 `&F::operator()`，因此无法拆解泛型或重载的调用运算符。某些可调用对象可被 `is_function_v<F>` 识别，但其签名仍无法拆解。当 `is_function_v<F>` 为 true 时，`is_void_func<F>` 要求能够成功拆解签名。

## 声明 <a name="declarations"></a>

### `riwo::is_function_ptr` <a name="is-function-ptr"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-ptr -->

类型为函数指针时返回 true。

### `riwo::is_function_ptr::value` <a name="is-function-ptr-value"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-ptr-value -->

`is_function_ptr` 检查的布尔结果。

### `riwo::is_function_ptr_v` <a name="is-function-ptr-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-ptr-v -->

读取 `is_function_ptr` 的编译期成员 `value`。

### `riwo::is_functor` <a name="is-functor"></a>

<!-- signature:riwo.core.cxx.function-traits.is-functor -->

识别通过 `operator()` 检测到的类，以及带或不带 `noexcept` 的普通函数指针和左值引用。

### `riwo::is_functor_v` <a name="is-functor-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-functor-v -->

读取 `is_functor` 的编译期成员 `value`。

### `riwo::function_traits` <a name="function-traits"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits -->

提取上方所列受支持函数形式的返回类型和参数类型。

### `riwo::function_traits::type` <a name="function-traits-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-type -->

表示上方所述的可调用类型。对于可调用对象主模板，此别名为 `T`。

### `riwo::function_traits::is_member_func` <a name="function-traits-is-member-func"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-is-member-func -->

受支持的成员函数指针返回 true。可调用对象使用的主模板将其设为 false。

### `riwo::function_traits_base` <a name="function-traits-base"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base -->

为无限定的函数签名 `R(Args...)` 定义公共别名。

### `riwo::function_traits_base::arg_count` <a name="function-traits-base-arg-count"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-count -->

等于 `Args...` 中的参数数量。

### `riwo::function_traits_base::base_type` <a name="function-traits-base-base-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-base-type -->

表示无限定的函数类型 `R(Args...)`。

### `riwo::function_traits_base::return_type` <a name="function-traits-base-return-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-return-type -->

表示函数返回类型 `R`。

### `riwo::function_traits_base::arg_types` <a name="function-traits-base-arg-types"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-types -->

表示按声明顺序排列的 `std::tuple<Args...>`。

### `riwo::function_traits_base::arg_type` <a name="function-traits-base-arg-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-type -->

当 `N < arg_count` 时选取从零开始编号的第 `N` 个参数。

### `riwo::function_traits_base::arg_type::type` <a name="function-traits-base-arg-type-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-type-type -->

表示选中的 `std::tuple_element_t<N, arg_types>`。

### `riwo::function_traits_base::arg_type_t` <a name="function-traits-base-arg-type-t"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-type-t -->

`arg_type<N>::type` 的别名，索引约束相同。

### `riwo::function_traits_base::pointer_type` <a name="function-traits-base-pointer-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-pointer-type -->

表示无限定的函数指针类型 `R(*)(Args...)`。

### `riwo::function_traits_base::call_type` <a name="function-traits-base-call-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-call-type -->

表示无限定的函数类型 `R(Args...)`。

### `riwo::function_traits<R(C::*)(Args...)>::class_t` <a name="function-traits-class-t"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-class-t -->

在受支持的成员函数指针特化中表示成员所属的声明类。

### `riwo::param_types` <a name="param-types"></a>

<!-- signature:riwo.core.cxx.function-traits.param-types -->

从 `function_traits<F>::arg_types` 中选取从零开始编号的第 `Index` 项。

### `riwo::param_types::type` <a name="param-types-type"></a>

<!-- signature:riwo.core.cxx.function-traits.param-types-type -->

表示选中的 `std::tuple_element_t<Index, function_traits<F>::arg_types>`。

### `riwo::param_types_t` <a name="param-types-t"></a>

<!-- signature:riwo.core.cxx.function-traits.param-types-t -->

`param_types<F, Index>::type` 的别名。

### `riwo::is_function` <a name="is-function"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function -->

将标准库的函数和成员函数指针检测与 `is_functor<F>` 组合。

### `riwo::is_function_v` <a name="is-function-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-v -->

读取 `is_function` 的编译期成员 `value`。

### `riwo::is_void_func` <a name="is-void-func"></a>

<!-- signature:riwo.core.cxx.function-traits.is-void-func -->

对 `is_function` 识别的类型检查其解析后的返回类型是否为 `void`。该类型还须能由 `function_traits` 拆解。

### `riwo::is_void_func::value` <a name="is-void-func-value"></a>

<!-- signature:riwo.core.cxx.function-traits.is-void-func-value -->

`is_void_func` 检查的布尔结果。

### `riwo::is_void_func_v` <a name="is-void-func-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-void-func-v -->

读取 `is_void_func` 的编译期成员 `value`。

## 相关内容 <a name="related"></a>

可调用与 void 函数约束见[Core 类型概念](cxx-concepts-api.md)，`function_traits` 的使用方见[Toolkit 信号槽 API](../toolkit/signal-slot-api.md)。
