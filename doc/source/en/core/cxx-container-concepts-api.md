The iterator concepts describe the operations required by Riwo container helpers. The traits also infer iterator types from iterator objects and array types.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/cxx/container_concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

`concepts::iterator<T, Iter>` requires `++begin == --end` to be a valid expression and `T{*begin}` and `T{*end}` to compile. List-initialization rejects narrowing conversions. `any_iterator` checks the same expressions without requiring construction of `T`. These are structural checks. An API that needs standard iterator semantics should state its standard iterator constraint separately.

`iterator_p<T, Iter>` normalizes `T` and preserves `Iter`. `any_iterator_p<Iter>` normalizes `Iter`. `get_iterator_t<T>` preserves an accepted iterator type and gives an element pointer for bounded arrays, unbounded arrays and their lvalue references. Use `can_get_iterator_v<T>` to check those forms before naming the alias. Use `can_get_type_iterator_v<T, Iter>` when the element type matters. Its array specializations match the element type exactly.

### Example {#example}

```cpp
#include <riwo/core/cxx/container_concepts.h>

using values_t = const int[4];
static_assert(riwo::concepts::iterator<int, const int*>);
static_assert(not riwo::concepts::iterator<int, double*>);
static_assert(riwo::can_get_iterator_v<values_t&>);
static_assert(std::is_same_v<riwo::get_iterator_t<values_t&>, const int*>);
```

## Errors {#errors}

`get_iterator_t<T>` is only valid for the iterator and array forms supported by `get_iterator`. Use the `can_get_iterator` traits in detection contexts to avoid instantiating an unsupported form. A failed concept is a compile-time constraint failure.

## Declarations {#declarations}

### `riwo::is_iterator` {#is-iterator}

{{signature:riwo.core.cxx.container.is-iterator}}

Checks `++begin == --end` and list-initialization of `T` from both dereferences.

### `riwo::is_iterator::value` {#is-iterator-value}

{{signature:riwo.core.cxx.container.is-iterator-value}}

Boolean result of the `is_iterator` check.

### `riwo::is_iterator_v` {#is-iterator-v}

{{signature:riwo.core.cxx.container.is-iterator-v}}

Reads the compile-time `value` of `is_iterator`.

### `riwo::is_any_iterator` {#is-any-iterator}

{{signature:riwo.core.cxx.container.is-any-iterator}}

Checks `++begin == --end` and both dereference expressions.

### `riwo::is_any_iterator::value` {#is-any-iterator-value}

{{signature:riwo.core.cxx.container.is-any-iterator-value}}

Boolean result of the `is_any_iterator` check.

### `riwo::is_any_iterator_v` {#is-any-iterator-v}

{{signature:riwo.core.cxx.container.is-any-iterator-v}}

Reads the compile-time `value` of `is_any_iterator`.

### `riwo::concepts::iterator` {#concepts-iterator}

{{signature:riwo.core.cxx.container.concepts-iterator}}

Applies the checks of `is_iterator_v<T, Iter>`.

### `riwo::concepts::iterator_p` {#concepts-iterator-p}

{{signature:riwo.core.cxx.container.concepts-iterator-p}}

Removes cv and reference qualifiers from `T` before checking `iterator<T, Iter>`.

### `riwo::concepts::any_iterator` {#concepts-any-iterator}

{{signature:riwo.core.cxx.container.concepts-any-iterator}}

Applies the checks of `is_any_iterator_v<Iter>` without an element-type constraint.

### `riwo::concepts::any_iterator_p` {#concepts-any-iterator-p}

{{signature:riwo.core.cxx.container.concepts-any-iterator-p}}

Checks `any_iterator` after removing cv and reference qualifiers from the checked type.

### `riwo::get_iterator` {#get-iterator}

{{signature:riwo.core.cxx.container.get-iterator}}

Provides a result alias for a recognized iterator, array or lvalue reference to an array.

### `riwo::get_iterator<T>::type` {#get-iterator-iterator-type}

{{signature:riwo.core.cxx.container.get-iterator-iterator-type}}

Preserves the recognized iterator type `T`.

### `riwo::get_iterator<T[N]>::type` {#get-iterator-bounded-array-type}

{{signature:riwo.core.cxx.container.get-iterator-bounded-array-type}}

Names a pointer to the array element type, preserving its const qualification.

### `riwo::get_iterator<T[]>::type` {#get-iterator-unbounded-array-type}

{{signature:riwo.core.cxx.container.get-iterator-unbounded-array-type}}

Names a pointer to the array element type, preserving its const qualification.

### `riwo::get_iterator_t` {#get-iterator-t}

{{signature:riwo.core.cxx.container.get-iterator-t}}

Names the result as `get_iterator<T>::type`.

### `riwo::can_get_iterator` {#can-get-iterator}

{{signature:riwo.core.cxx.container.can-get-iterator}}

True for a recognized iterator or any supported array form.

### `riwo::can_get_iterator_v` {#can-get-iterator-v}

{{signature:riwo.core.cxx.container.can-get-iterator-v}}

Reads the compile-time `value` of `can_get_iterator`.

### `riwo::can_get_type_iterator` {#can-get-type-iterator}

{{signature:riwo.core.cxx.container.can-get-type-iterator}}

True for an iterator accepted by `iterator<T, Iter>` or an array form whose element type is exactly `T`.

### `riwo::can_get_type_iterator_v` {#can-get-type-iterator-v}

{{signature:riwo.core.cxx.container.can-get-type-iterator-v}}

Reads the compile-time `value` of `can_get_type_iterator`.

## Related {#related}

See [string concepts]({{page:api.core.cxx-string-concepts}}) for character and string type recognition.
