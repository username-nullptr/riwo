Core provides concepts and traits for arithmetic, callable, object, and time types. Use them in constraints to describe the type properties an API requires.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/cxx/concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

Use `callable<Func, Args...>` to check a direct function-call expression, with the argument categories specified by `Args...`. Use `callable_ret<Func, Res, Args...>` when the result has to be exactly `Res`. The `function` and `void_function` concepts instead classify the type through the function traits. Where an `_p` form is available, it removes cv and reference qualifiers from the checked type. The time traits recognize exact `std::chrono::time_point` and `std::chrono::duration` specializations. `optional_value` uses the standard copy- or move-construction concepts.

### Example {#example}

```cpp
#include <riwo/core/cxx/concepts.h>

using duration_t = const std::chrono::seconds&;
static_assert(riwo::concepts::duration_p<duration_t>);
static_assert(not riwo::concepts::duration<duration_t>);
auto to_flag = [](int n) { return n != 0; };
static_assert(riwo::concepts::callable_ret<decltype(to_flag), bool, int>);
```

## Errors {#errors}

These declarations do not throw at runtime. An unsatisfied concept makes a constrained template unavailable. Trait aliases and variable templates can be used in `static_assert`; invalid template arguments are diagnosed during compilation.

## Declarations {#declarations}

### `riwo::is_float` {#is-float}

{{signature:riwo.core.cxx.concepts.is-float}}

Aliases `std::is_floating_point<T>`.

### `riwo::is_float_v` {#is-float-v}

{{signature:riwo.core.cxx.concepts.is-float-v}}

Reads the compile-time `value` of `is_float`.

### `riwo::is_bool` {#is-bool}

{{signature:riwo.core.cxx.concepts.is-bool}}

Tests for exactly `bool`.

### `riwo::is_bool_v` {#is-bool-v}

{{signature:riwo.core.cxx.concepts.is-bool-v}}

Reads the compile-time `value` of `is_bool`.

### `riwo::is_dsame` {#is-dsame}

{{signature:riwo.core.cxx.concepts.is-dsame}}

Compares `std::decay_t<T0>` with `T1`.

### `riwo::is_dsame_v` {#is-dsame-v}

{{signature:riwo.core.cxx.concepts.is-dsame-v}}

Reads the compile-time `value` of `is_dsame`.

### `riwo::is_time_point` {#is-time-point}

{{signature:riwo.core.cxx.concepts.is-time-point}}

True for a `std::chrono::time_point` specialization.

### `riwo::is_time_point_v` {#is-time-point-v}

{{signature:riwo.core.cxx.concepts.is-time-point-v}}

Reads the compile-time `value` of `is_time_point`.

### `riwo::is_duration` {#is-duration}

{{signature:riwo.core.cxx.concepts.is-duration}}

True for a `std::chrono::duration` specialization.

### `riwo::is_duration_v` {#is-duration-v}

{{signature:riwo.core.cxx.concepts.is-duration-v}}

Reads the compile-time `value` of `is_duration`.

### `riwo::is_time` {#is-time}

{{signature:riwo.core.cxx.concepts.is-time}}

True for an exact chrono time point or duration type.

### `riwo::is_time_v` {#is-time-v}

{{signature:riwo.core.cxx.concepts.is-time-v}}

Reads the compile-time `value` of `is_time`.

### `riwo::concepts::arithmetic` {#concepts-arithmetic}

{{signature:riwo.core.cxx.concepts.concepts-arithmetic}}

Checks `std::is_arithmetic_v<T>`.

### `riwo::concepts::arithmetic_p` {#concepts-arithmetic-p}

{{signature:riwo.core.cxx.concepts.concepts-arithmetic-p}}

Checks `arithmetic` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::integral` {#concepts-integral}

{{signature:riwo.core.cxx.concepts.concepts-integral}}

Checks `std::integral<T>`.

### `riwo::concepts::integral_p` {#concepts-integral-p}

{{signature:riwo.core.cxx.concepts.concepts-integral-p}}

Checks `integral` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::floating` {#concepts-floating}

{{signature:riwo.core.cxx.concepts.concepts-floating}}

Checks `std::floating_point<T>`.

### `riwo::concepts::floating_p` {#concepts-floating-p}

{{signature:riwo.core.cxx.concepts.concepts-floating-p}}

Checks `floating` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::enumerate` {#concepts-enumerate}

{{signature:riwo.core.cxx.concepts.concepts-enumerate}}

Checks `std::is_enum_v<T>`.

### `riwo::concepts::enumerate_p` {#concepts-enumerate-p}

{{signature:riwo.core.cxx.concepts.concepts-enumerate-p}}

Checks `enumerate` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::pointer` {#concepts-pointer}

{{signature:riwo.core.cxx.concepts.concepts-pointer}}

Accepts object and function pointers as recognized by `std::is_pointer_v<T>`.

### `riwo::concepts::pointer_p` {#concepts-pointer-p}

{{signature:riwo.core.cxx.concepts.concepts-pointer-p}}

Checks `pointer` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::rvalue_reference` {#concepts-rvalue-reference}

{{signature:riwo.core.cxx.concepts.concepts-rvalue-reference}}

Accepts rvalue-reference types.

### `riwo::concepts::trivial` {#concepts-trivial}

{{signature:riwo.core.cxx.concepts.concepts-trivial}}

Checks `std::is_trivial_v<T>`.

### `riwo::concepts::trivially_constructible` {#concepts-trivially-constructible}

{{signature:riwo.core.cxx.concepts.concepts-trivially-constructible}}

Checks trivial construction with no arguments.

### `riwo::concepts::trivially_destructible` {#concepts-trivially-destructible}

{{signature:riwo.core.cxx.concepts.concepts-trivially-destructible}}

Checks whether destruction is trivial.

### `riwo::concepts::trivially_copy_constructible` {#concepts-trivially-copy-constructible}

{{signature:riwo.core.cxx.concepts.concepts-trivially-copy-constructible}}

Checks whether copy construction is trivial.

### `riwo::concepts::trivially_copyable` {#concepts-trivially-copyable}

{{signature:riwo.core.cxx.concepts.concepts-trivially-copyable}}

Checks `std::is_trivially_copyable_v<T>`.

### `riwo::concepts::trivially_assignable` {#concepts-trivially-assignable}

{{signature:riwo.core.cxx.concepts.concepts-trivially-assignable}}

Checks whether assigning a `U` expression to a `T` expression is trivial.

### `riwo::concepts::trivially_copy_assignable` {#concepts-trivially-copy-assignable}

{{signature:riwo.core.cxx.concepts.concepts-trivially-copy-assignable}}

Checks whether copy assignment is trivial.

### `riwo::concepts::function` {#concepts-function}

{{signature:riwo.core.cxx.concepts.concepts-function}}

Tests `is_function_v<Func>`, which includes recognized functors and member function pointers.

### `riwo::concepts::void_function` {#concepts-void-function}

{{signature:riwo.core.cxx.concepts.concepts-void-function}}

Tests `is_void_func_v<T>` and has the same signature requirements.

### `riwo::concepts::callable` {#concepts-callable}

{{signature:riwo.core.cxx.concepts.concepts-callable}}

Requires the direct expression `func(std::forward<Args>(args)...)` to be valid.

### `riwo::concepts::callable_ret` {#concepts-callable-ret}

{{signature:riwo.core.cxx.concepts.concepts-callable-ret}}

Requires a valid call whose result is exactly `Res`.

### `riwo::concepts::callable_noret` {#concepts-callable-noret}

{{signature:riwo.core.cxx.concepts.concepts-callable-noret}}

Requires a valid call whose result type differs from `Res`.

### `riwo::concepts::callable_void` {#concepts-callable-void}

{{signature:riwo.core.cxx.concepts.concepts-callable-void}}

Requires a valid call whose result type is `void`.

### `riwo::concepts::callable_novoid` {#concepts-callable-novoid}

{{signature:riwo.core.cxx.concepts.concepts-callable-novoid}}

Requires a valid call with a non-void result type.

### `riwo::concepts::std_func_temp` {#concepts-std-func-temp}

{{signature:riwo.core.cxx.concepts.concepts-std-func-temp}}

Tests whether `std::function<Func>` can be constructed from `Func*`.

### `riwo::concepts::constructible` {#concepts-constructible}

{{signature:riwo.core.cxx.concepts.concepts-constructible}}

Checks `std::constructible_from<Struct, Args...>`.

### `riwo::concepts::assignable` {#concepts-assignable}

{{signature:riwo.core.cxx.concepts.concepts-assignable}}

Checks `std::assignable_from<L, R>`.

### `riwo::concepts::copyable` {#concepts-copyable}

{{signature:riwo.core.cxx.concepts.concepts-copyable}}

Checks `std::copyable<T>`, including copy and move assignment requirements.

### `riwo::concepts::copy_constructible` {#concepts-copy-constructible}

{{signature:riwo.core.cxx.concepts.concepts-copy-constructible}}

Checks `std::copy_constructible<T>`.

### `riwo::concepts::movable` {#concepts-movable}

{{signature:riwo.core.cxx.concepts.concepts-movable}}

Checks `std::movable<T>`, including move assignment and swapping.

### `riwo::concepts::move_constructible` {#concepts-move-constructible}

{{signature:riwo.core.cxx.concepts.concepts-move-constructible}}

Checks `std::move_constructible<T>`.

### `riwo::concepts::copymovable` {#concepts-copymovable}

{{signature:riwo.core.cxx.concepts.concepts-copymovable}}

Requires both `copyable<T>` and `movable<T>`.

### `riwo::concepts::copymove_constructible` {#concepts-copymove-constructible}

{{signature:riwo.core.cxx.concepts.concepts-copymove-constructible}}

Requires both copy and move construction.

### `riwo::concepts::copy_or_movable` {#concepts-copy-or-movable}

{{signature:riwo.core.cxx.concepts.concepts-copy-or-movable}}

Requires at least one of `copyable<T>` and `movable<T>`.

### `riwo::concepts::copy_or_move_constructible` {#concepts-copy-or-move-constructible}

{{signature:riwo.core.cxx.concepts.concepts-copy-or-move-constructible}}

Requires at least one of copy and move construction.

### `riwo::concepts::optional_value` {#concepts-optional-value}

{{signature:riwo.core.cxx.concepts.concepts-optional-value}}

Uses `copy_or_move_constructible<T>` to constrain an optional value.

### `riwo::concepts::optional_value_p` {#concepts-optional-value-p}

{{signature:riwo.core.cxx.concepts.concepts-optional-value-p}}

Checks `optional_value` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::base_of` {#concepts-base-of}

{{signature:riwo.core.cxx.concepts.concepts-base-of}}

Checks `std::is_base_of_v<Base, T>` with the derived type first.

### `riwo::concepts::all_types` {#concepts-all-types}

{{signature:riwo.core.cxx.concepts.concepts-all-types}}

Compares `T` with every `std::remove_cvref_t<Args>`. An empty pack satisfies the concept.

### `riwo::concepts::time_point` {#concepts-time-point}

{{signature:riwo.core.cxx.concepts.concepts-time-point}}

Accepts an exact chrono time point specialization.

### `riwo::concepts::time_point_p` {#concepts-time-point-p}

{{signature:riwo.core.cxx.concepts.concepts-time-point-p}}

Checks `time_point` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::duration` {#concepts-duration}

{{signature:riwo.core.cxx.concepts.concepts-duration}}

Accepts an exact `std::chrono::duration` specialization.

### `riwo::concepts::duration_p` {#concepts-duration-p}

{{signature:riwo.core.cxx.concepts.concepts-duration-p}}

Checks `duration` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::time` {#concepts-time}

{{signature:riwo.core.cxx.concepts.concepts-time}}

Accepts an exact chrono time point or duration specialization.

### `riwo::concepts::time_p` {#concepts-time-p}

{{signature:riwo.core.cxx.concepts.concepts-time-p}}

Checks `time` after removing cv and reference qualifiers from the checked type.

## Related {#related}

See the [function traits reference]({{page:api.core.cxx-function-traits}}) for function signature inspection, and [type aliases]({{page:api.core.cxx-type-traits}}) for Core chrono and integer aliases.
