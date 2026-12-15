`function_traits` decomposes supported function signatures into return and argument types. Related predicates classify function pointers, functors, and void-returning callables.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/cxx/function_traits.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

`function_traits<F>` exposes the argument count and types, its result type and a zero-based argument alias. Supported inputs include plain function types, pointers and lvalue references to free functions, member function pointers, `std::function` and callable objects with a single non-template call operator. The member-pointer specializations cover all combinations of `const`, `volatile` and `noexcept`, with no member reference qualifier.

`function_traits_base<R, Args...>` exposes the common unqualified signature. The specialized `type` aliases for qualified function types and member pointers omit `const`, `volatile` and `noexcept`. For a callable object the primary template's `type` is the supplied object type and `is_member_func` is false. For a member pointer `class_t` gives its declaring class. `std::function<R(Args...)>` forwards to the traits of `R(Args...)`.

### Example {#example}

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

## Errors {#errors}

Keep argument indices below `arg_count`. Generic or overloaded call operators cannot be decomposed by the primary template, which forms `&F::operator()`. `is_function_v<F>` may recognize a callable even when its signature cannot be decomposed. `is_void_func<F>` requires successful decomposition when `is_function_v<F>` is true.

## Declarations {#declarations}

### `riwo::is_function_ptr` {#is-function-ptr}

{{signature:riwo.core.cxx.function-traits.is-function-ptr}}

True when the type is a pointer to a function type.

### `riwo::is_function_ptr::value` {#is-function-ptr-value}

{{signature:riwo.core.cxx.function-traits.is-function-ptr-value}}

Boolean result of the `is_function_ptr` check.

### `riwo::is_function_ptr_v` {#is-function-ptr-v}

{{signature:riwo.core.cxx.function-traits.is-function-ptr-v}}

Reads the compile-time `value` of `is_function_ptr`.

### `riwo::is_functor` {#is-functor}

{{signature:riwo.core.cxx.function-traits.is-functor}}

Recognizes classes detected through `operator()` and ordinary function pointer and lvalue-reference forms, with or without `noexcept`.

### `riwo::is_functor_v` {#is-functor-v}

{{signature:riwo.core.cxx.function-traits.is-functor-v}}

Reads the compile-time `value` of `is_functor`.

### `riwo::function_traits` {#function-traits}

{{signature:riwo.core.cxx.function-traits.function-traits}}

Extracts the result and argument types of the supported function forms listed above.

### `riwo::function_traits::type` {#function-traits-type}

{{signature:riwo.core.cxx.function-traits.function-traits-type}}

Names the original callable form as described above. For the callable-object primary template it is `T`.

### `riwo::function_traits::is_member_func` {#function-traits-is-member-func}

{{signature:riwo.core.cxx.function-traits.function-traits-is-member-func}}

True for supported member function pointers. The callable-object primary template sets this to false.

### `riwo::function_traits_base` {#function-traits-base}

{{signature:riwo.core.cxx.function-traits.function-traits-base}}

Defines the shared aliases for an unqualified signature `R(Args...)`.

### `riwo::function_traits_base::arg_count` {#function-traits-base-arg-count}

{{signature:riwo.core.cxx.function-traits.function-traits-base-arg-count}}

Equals the number of parameters in `Args...`.

### `riwo::function_traits_base::base_type` {#function-traits-base-base-type}

{{signature:riwo.core.cxx.function-traits.function-traits-base-base-type}}

Names the unqualified function type `R(Args...)`.

### `riwo::function_traits_base::return_type` {#function-traits-base-return-type}

{{signature:riwo.core.cxx.function-traits.function-traits-base-return-type}}

Names the function result type `R`.

### `riwo::function_traits_base::arg_types` {#function-traits-base-arg-types}

{{signature:riwo.core.cxx.function-traits.function-traits-base-arg-types}}

Names `std::tuple<Args...>` in declaration order.

### `riwo::function_traits_base::arg_type` {#function-traits-base-arg-type}

{{signature:riwo.core.cxx.function-traits.function-traits-base-arg-type}}

Selects the argument at zero-based index `N` when `N < arg_count`.

### `riwo::function_traits_base::arg_type::type` {#function-traits-base-arg-type-type}

{{signature:riwo.core.cxx.function-traits.function-traits-base-arg-type-type}}

Names the selected `std::tuple_element_t<N, arg_types>`.

### `riwo::function_traits_base::arg_type_t` {#function-traits-base-arg-type-t}

{{signature:riwo.core.cxx.function-traits.function-traits-base-arg-type-t}}

Aliases `arg_type<N>::type` with the same index constraint.

### `riwo::function_traits_base::pointer_type` {#function-traits-base-pointer-type}

{{signature:riwo.core.cxx.function-traits.function-traits-base-pointer-type}}

Names the unqualified function pointer type `R(*)(Args...)`.

### `riwo::function_traits_base::call_type` {#function-traits-base-call-type}

{{signature:riwo.core.cxx.function-traits.function-traits-base-call-type}}

Names the unqualified function type `R(Args...)`.

### `riwo::function_traits<R(C::*)(Args...)>::class_t` {#function-traits-class-t}

{{signature:riwo.core.cxx.function-traits.function-traits-class-t}}

Names the declaring class in the supported member function pointer specializations.

### `riwo::param_types` {#param-types}

{{signature:riwo.core.cxx.function-traits.param-types}}

Selects one type from `function_traits<F>::arg_types` at zero-based `Index`.

### `riwo::param_types::type` {#param-types-type}

{{signature:riwo.core.cxx.function-traits.param-types-type}}

Names the selected `std::tuple_element_t<Index, function_traits<F>::arg_types>`.

### `riwo::param_types_t` {#param-types-t}

{{signature:riwo.core.cxx.function-traits.param-types-t}}

Aliases `param_types<F, Index>::type`.

### `riwo::is_function` {#is-function}

{{signature:riwo.core.cxx.function-traits.is-function}}

Combines the standard function and member-function-pointer tests with `is_functor<F>`.

### `riwo::is_function_v` {#is-function-v}

{{signature:riwo.core.cxx.function-traits.is-function-v}}

Reads the compile-time `value` of `is_function`.

### `riwo::is_void_func` {#is-void-func}

{{signature:riwo.core.cxx.function-traits.is-void-func}}

For a type recognized by `is_function`, checks whether its decomposed result is `void`. The type must also be supported by `function_traits`.

### `riwo::is_void_func::value` {#is-void-func-value}

{{signature:riwo.core.cxx.function-traits.is-void-func-value}}

Boolean result of the `is_void_func` check.

### `riwo::is_void_func_v` {#is-void-func-v}

{{signature:riwo.core.cxx.function-traits.is-void-func-v}}

Reads the compile-time `value` of `is_void_func`.

## Related {#related}

See [Core type concepts]({{page:api.core.cxx-concepts}}) for callable and void-function constraints, and [Toolkit signal-slot APIs]({{page:api.toolkit.signal-slot}}) for a consumer of `function_traits`.
