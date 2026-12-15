Core provides concepts and traits for arithmetic, callable, object, and time types. Use them in constraints to describe the type properties an API requires.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/cxx/concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

Use `callable<Func, Args...>` to check a direct function-call expression, with the argument categories specified by `Args...`. Use `callable_ret<Func, Res, Args...>` when the result has to be exactly `Res`. The `function` and `void_function` concepts instead classify the type through the function traits. Where an `_p` form is available, it removes cv and reference qualifiers from the checked type. The time traits recognize exact `std::chrono::time_point` and `std::chrono::duration` specializations. `optional_value` uses the standard copy- or move-construction concepts.

### Example <a name="example"></a>

```cpp
#include <riwo/core/cxx/concepts.h>

using duration_t = const std::chrono::seconds&;
static_assert(riwo::concepts::duration_p<duration_t>);
static_assert(not riwo::concepts::duration<duration_t>);
auto to_flag = [](int n) { return n != 0; };
static_assert(riwo::concepts::callable_ret<decltype(to_flag), bool, int>);
```

## Errors <a name="errors"></a>

These declarations do not throw at runtime. An unsatisfied concept makes a constrained template unavailable. Trait aliases and variable templates can be used in `static_assert`; invalid template arguments are diagnosed during compilation.

## Declarations <a name="declarations"></a>

### `riwo::is_float` <a name="is-float"></a>

<!-- signature:riwo.core.cxx.concepts.is-float -->

Aliases `std::is_floating_point<T>`.

### `riwo::is_float_v` <a name="is-float-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-float-v -->

Reads the compile-time `value` of `is_float`.

### `riwo::is_bool` <a name="is-bool"></a>

<!-- signature:riwo.core.cxx.concepts.is-bool -->

Tests for exactly `bool`.

### `riwo::is_bool_v` <a name="is-bool-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-bool-v -->

Reads the compile-time `value` of `is_bool`.

### `riwo::is_dsame` <a name="is-dsame"></a>

<!-- signature:riwo.core.cxx.concepts.is-dsame -->

Compares `std::decay_t<T0>` with `T1`.

### `riwo::is_dsame_v` <a name="is-dsame-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-dsame-v -->

Reads the compile-time `value` of `is_dsame`.

### `riwo::is_time_point` <a name="is-time-point"></a>

<!-- signature:riwo.core.cxx.concepts.is-time-point -->

True for a `std::chrono::time_point` specialization.

### `riwo::is_time_point_v` <a name="is-time-point-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-time-point-v -->

Reads the compile-time `value` of `is_time_point`.

### `riwo::is_duration` <a name="is-duration"></a>

<!-- signature:riwo.core.cxx.concepts.is-duration -->

True for a `std::chrono::duration` specialization.

### `riwo::is_duration_v` <a name="is-duration-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-duration-v -->

Reads the compile-time `value` of `is_duration`.

### `riwo::is_time` <a name="is-time"></a>

<!-- signature:riwo.core.cxx.concepts.is-time -->

True for an exact chrono time point or duration type.

### `riwo::is_time_v` <a name="is-time-v"></a>

<!-- signature:riwo.core.cxx.concepts.is-time-v -->

Reads the compile-time `value` of `is_time`.

### `riwo::concepts::arithmetic` <a name="concepts-arithmetic"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-arithmetic -->

Checks `std::is_arithmetic_v<T>`.

### `riwo::concepts::arithmetic_p` <a name="concepts-arithmetic-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-arithmetic-p -->

Checks `arithmetic` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::integral` <a name="concepts-integral"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-integral -->

Checks `std::integral<T>`.

### `riwo::concepts::integral_p` <a name="concepts-integral-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-integral-p -->

Checks `integral` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::floating` <a name="concepts-floating"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-floating -->

Checks `std::floating_point<T>`.

### `riwo::concepts::floating_p` <a name="concepts-floating-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-floating-p -->

Checks `floating` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::enumerate` <a name="concepts-enumerate"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-enumerate -->

Checks `std::is_enum_v<T>`.

### `riwo::concepts::enumerate_p` <a name="concepts-enumerate-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-enumerate-p -->

Checks `enumerate` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::pointer` <a name="concepts-pointer"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-pointer -->

Accepts object and function pointers as recognized by `std::is_pointer_v<T>`.

### `riwo::concepts::pointer_p` <a name="concepts-pointer-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-pointer-p -->

Checks `pointer` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::rvalue_reference` <a name="concepts-rvalue-reference"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-rvalue-reference -->

Accepts rvalue-reference types.

### `riwo::concepts::trivial` <a name="concepts-trivial"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivial -->

Checks `std::is_trivial_v<T>`.

### `riwo::concepts::trivially_constructible` <a name="concepts-trivially-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-constructible -->

Checks trivial construction with no arguments.

### `riwo::concepts::trivially_destructible` <a name="concepts-trivially-destructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-destructible -->

Checks whether destruction is trivial.

### `riwo::concepts::trivially_copy_constructible` <a name="concepts-trivially-copy-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-copy-constructible -->

Checks whether copy construction is trivial.

### `riwo::concepts::trivially_copyable` <a name="concepts-trivially-copyable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-copyable -->

Checks `std::is_trivially_copyable_v<T>`.

### `riwo::concepts::trivially_assignable` <a name="concepts-trivially-assignable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-assignable -->

Checks whether assigning a `U` expression to a `T` expression is trivial.

### `riwo::concepts::trivially_copy_assignable` <a name="concepts-trivially-copy-assignable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-trivially-copy-assignable -->

Checks whether copy assignment is trivial.

### `riwo::concepts::function` <a name="concepts-function"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-function -->

Tests `is_function_v<Func>`, which includes recognized functors and member function pointers.

### `riwo::concepts::void_function` <a name="concepts-void-function"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-void-function -->

Tests `is_void_func_v<T>` and has the same signature requirements.

### `riwo::concepts::callable` <a name="concepts-callable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable -->

Requires the direct expression `func(std::forward<Args>(args)...)` to be valid.

### `riwo::concepts::callable_ret` <a name="concepts-callable-ret"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-ret -->

Requires a valid call whose result is exactly `Res`.

### `riwo::concepts::callable_noret` <a name="concepts-callable-noret"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-noret -->

Requires a valid call whose result type differs from `Res`.

### `riwo::concepts::callable_void` <a name="concepts-callable-void"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-void -->

Requires a valid call whose result type is `void`.

### `riwo::concepts::callable_novoid` <a name="concepts-callable-novoid"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-callable-novoid -->

Requires a valid call with a non-void result type.

### `riwo::concepts::std_func_temp` <a name="concepts-std-func-temp"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-std-func-temp -->

Tests whether `std::function<Func>` can be constructed from `Func*`.

### `riwo::concepts::constructible` <a name="concepts-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-constructible -->

Checks `std::constructible_from<Struct, Args...>`.

### `riwo::concepts::assignable` <a name="concepts-assignable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-assignable -->

Checks `std::assignable_from<L, R>`.

### `riwo::concepts::copyable` <a name="concepts-copyable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copyable -->

Checks `std::copyable<T>`, including copy and move assignment requirements.

### `riwo::concepts::copy_constructible` <a name="concepts-copy-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copy-constructible -->

Checks `std::copy_constructible<T>`.

### `riwo::concepts::movable` <a name="concepts-movable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-movable -->

Checks `std::movable<T>`, including move assignment and swapping.

### `riwo::concepts::move_constructible` <a name="concepts-move-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-move-constructible -->

Checks `std::move_constructible<T>`.

### `riwo::concepts::copymovable` <a name="concepts-copymovable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copymovable -->

Requires both `copyable<T>` and `movable<T>`.

### `riwo::concepts::copymove_constructible` <a name="concepts-copymove-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copymove-constructible -->

Requires both copy and move construction.

### `riwo::concepts::copy_or_movable` <a name="concepts-copy-or-movable"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copy-or-movable -->

Requires at least one of `copyable<T>` and `movable<T>`.

### `riwo::concepts::copy_or_move_constructible` <a name="concepts-copy-or-move-constructible"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-copy-or-move-constructible -->

Requires at least one of copy and move construction.

### `riwo::concepts::optional_value` <a name="concepts-optional-value"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-optional-value -->

Uses `copy_or_move_constructible<T>` to constrain an optional value.

### `riwo::concepts::optional_value_p` <a name="concepts-optional-value-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-optional-value-p -->

Checks `optional_value` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::base_of` <a name="concepts-base-of"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-base-of -->

Checks `std::is_base_of_v<Base, T>` with the derived type first.

### `riwo::concepts::all_types` <a name="concepts-all-types"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-all-types -->

Compares `T` with every `std::remove_cvref_t<Args>`. An empty pack satisfies the concept.

### `riwo::concepts::time_point` <a name="concepts-time-point"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time-point -->

Accepts an exact chrono time point specialization.

### `riwo::concepts::time_point_p` <a name="concepts-time-point-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time-point-p -->

Checks `time_point` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::duration` <a name="concepts-duration"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-duration -->

Accepts an exact `std::chrono::duration` specialization.

### `riwo::concepts::duration_p` <a name="concepts-duration-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-duration-p -->

Checks `duration` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::time` <a name="concepts-time"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time -->

Accepts an exact chrono time point or duration specialization.

### `riwo::concepts::time_p` <a name="concepts-time-p"></a>

<!-- signature:riwo.core.cxx.concepts.concepts-time-p -->

Checks `time` after removing cv and reference qualifiers from the checked type.

## Related <a name="related"></a>

See the [function traits reference](cxx-function-traits-api.md) for function signature inspection, and [type aliases](cxx-type-traits-api.md) for Core chrono and integer aliases.
