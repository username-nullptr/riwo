`function_traits` decomposes supported function signatures into return and argument types. Related predicates classify function pointers, functors, and void-returning callables.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/cxx/function_traits.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

`function_traits<F>` exposes the argument count and types, its result type and a zero-based argument alias. Supported inputs include plain function types, pointers and lvalue references to free functions, member function pointers, `std::function` and callable objects with a single non-template call operator. The member-pointer specializations cover all combinations of `const`, `volatile` and `noexcept`, with no member reference qualifier.

`function_traits_base<R, Args...>` exposes the common unqualified signature. The specialized `type` aliases for qualified function types and member pointers omit `const`, `volatile` and `noexcept`. For a callable object the primary template's `type` is the supplied object type and `is_member_func` is false. For a member pointer `class_t` gives its declaring class. `std::function<R(Args...)>` forwards to the traits of `R(Args...)`.

### Example <a name="example"></a>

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

## Errors <a name="errors"></a>

Keep argument indices below `arg_count`. Generic or overloaded call operators cannot be decomposed by the primary template, which forms `&F::operator()`. `is_function_v<F>` may recognize a callable even when its signature cannot be decomposed. `is_void_func<F>` requires successful decomposition when `is_function_v<F>` is true.

## Declarations <a name="declarations"></a>

### `riwo::is_function_ptr` <a name="is-function-ptr"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-ptr -->

True when the type is a pointer to a function type.

### `riwo::is_function_ptr::value` <a name="is-function-ptr-value"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-ptr-value -->

Boolean result of the `is_function_ptr` check.

### `riwo::is_function_ptr_v` <a name="is-function-ptr-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-ptr-v -->

Reads the compile-time `value` of `is_function_ptr`.

### `riwo::is_functor` <a name="is-functor"></a>

<!-- signature:riwo.core.cxx.function-traits.is-functor -->

Recognizes classes detected through `operator()` and ordinary function pointer and lvalue-reference forms, with or without `noexcept`.

### `riwo::is_functor_v` <a name="is-functor-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-functor-v -->

Reads the compile-time `value` of `is_functor`.

### `riwo::function_traits` <a name="function-traits"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits -->

Extracts the result and argument types of the supported function forms listed above.

### `riwo::function_traits::type` <a name="function-traits-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-type -->

Names the original callable form as described above. For the callable-object primary template it is `T`.

### `riwo::function_traits::is_member_func` <a name="function-traits-is-member-func"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-is-member-func -->

True for supported member function pointers. The callable-object primary template sets this to false.

### `riwo::function_traits_base` <a name="function-traits-base"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base -->

Defines the shared aliases for an unqualified signature `R(Args...)`.

### `riwo::function_traits_base::arg_count` <a name="function-traits-base-arg-count"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-count -->

Equals the number of parameters in `Args...`.

### `riwo::function_traits_base::base_type` <a name="function-traits-base-base-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-base-type -->

Names the unqualified function type `R(Args...)`.

### `riwo::function_traits_base::return_type` <a name="function-traits-base-return-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-return-type -->

Names the function result type `R`.

### `riwo::function_traits_base::arg_types` <a name="function-traits-base-arg-types"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-types -->

Names `std::tuple<Args...>` in declaration order.

### `riwo::function_traits_base::arg_type` <a name="function-traits-base-arg-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-type -->

Selects the argument at zero-based index `N` when `N < arg_count`.

### `riwo::function_traits_base::arg_type::type` <a name="function-traits-base-arg-type-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-type-type -->

Names the selected `std::tuple_element_t<N, arg_types>`.

### `riwo::function_traits_base::arg_type_t` <a name="function-traits-base-arg-type-t"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-arg-type-t -->

Aliases `arg_type<N>::type` with the same index constraint.

### `riwo::function_traits_base::pointer_type` <a name="function-traits-base-pointer-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-pointer-type -->

Names the unqualified function pointer type `R(*)(Args...)`.

### `riwo::function_traits_base::call_type` <a name="function-traits-base-call-type"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-base-call-type -->

Names the unqualified function type `R(Args...)`.

### `riwo::function_traits<R(C::*)(Args...)>::class_t` <a name="function-traits-class-t"></a>

<!-- signature:riwo.core.cxx.function-traits.function-traits-class-t -->

Names the declaring class in the supported member function pointer specializations.

### `riwo::param_types` <a name="param-types"></a>

<!-- signature:riwo.core.cxx.function-traits.param-types -->

Selects one type from `function_traits<F>::arg_types` at zero-based `Index`.

### `riwo::param_types::type` <a name="param-types-type"></a>

<!-- signature:riwo.core.cxx.function-traits.param-types-type -->

Names the selected `std::tuple_element_t<Index, function_traits<F>::arg_types>`.

### `riwo::param_types_t` <a name="param-types-t"></a>

<!-- signature:riwo.core.cxx.function-traits.param-types-t -->

Aliases `param_types<F, Index>::type`.

### `riwo::is_function` <a name="is-function"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function -->

Combines the standard function and member-function-pointer tests with `is_functor<F>`.

### `riwo::is_function_v` <a name="is-function-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-function-v -->

Reads the compile-time `value` of `is_function`.

### `riwo::is_void_func` <a name="is-void-func"></a>

<!-- signature:riwo.core.cxx.function-traits.is-void-func -->

For a type recognized by `is_function`, checks whether its decomposed result is `void`. The type must also be supported by `function_traits`.

### `riwo::is_void_func::value` <a name="is-void-func-value"></a>

<!-- signature:riwo.core.cxx.function-traits.is-void-func-value -->

Boolean result of the `is_void_func` check.

### `riwo::is_void_func_v` <a name="is-void-func-v"></a>

<!-- signature:riwo.core.cxx.function-traits.is-void-func-v -->

Reads the compile-time `value` of `is_void_func`.

## Related <a name="related"></a>

See [Core type concepts](cxx-concepts-api.md) for callable and void-function constraints, and [Toolkit signal-slot APIs](../toolkit/signal-slot-api.md) for a consumer of `function_traits`.
