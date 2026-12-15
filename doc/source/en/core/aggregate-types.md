Check type membership and build a tuple or variant with distinct alternatives.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/aggregate_template.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Membership tests compare exact types. `remove_repeat_t` visits alternatives from left to right and prepends each newly seen type. For `int, double, int`, the resulting order is `double, int`. Take that ordering into account when using numeric variant indices.

### Example <a name="example"></a>

```cpp
using types_t = std::tuple<int, double, int>;
static_assert(riwo::is_contained_in_v<types_t, double>);
static_assert(std::is_same_v<riwo::remove_repeat_t<types_t>, std::tuple<double, int>>);
```

## Errors and lifetime <a name="errors"></a>

The primary `remove_repeat` declaration supplies no result for unsupported aggregate types. Apply it only to a tuple or variant.

## Declarations <a name="declarations"></a>

### `riwo::has_tof_args` <a name="has-tof-args"></a>

<!-- signature:riwo.core.aggregate-types.has-tof-args -->

Tests whether `T` is exactly one of `Args...`. An empty pack yields false.

### `riwo::has_tof_args_v` <a name="has-tof-args-v"></a>

<!-- signature:riwo.core.aggregate-types.has-tof-args-v -->

Exposes `has_tof_args` as a compile-time boolean for constraints and `if constexpr`.

### `riwo::is_tuple` <a name="is-tuple"></a>

<!-- signature:riwo.core.aggregate-types.is-tuple -->

Recognizes `std::tuple<Args...>`, including an empty tuple.

### `riwo::is_tuple_v` <a name="is-tuple-v"></a>

<!-- signature:riwo.core.aggregate-types.is-tuple-v -->

Exposes `is_tuple` as a compile-time boolean for constraints and `if constexpr`.

### `riwo::is_variant` <a name="is-variant"></a>

<!-- signature:riwo.core.aggregate-types.is-variant -->

Matches a single `std::variant<Args...>` type.

### `riwo::is_variant_v` <a name="is-variant-v"></a>

<!-- signature:riwo.core.aggregate-types.is-variant-v -->

Exposes `is_variant` as a compile-time boolean for constraints and `if constexpr`.

### `riwo::is_contained_in` <a name="is-contained-in"></a>

<!-- signature:riwo.core.aggregate-types.is-contained-in -->

Tests membership in a tuple or variant. Pass the aggregate type first and the element type second. Other aggregates select the false primary template.

### `riwo::is_contained_in_v` <a name="is-contained-in-v"></a>

<!-- signature:riwo.core.aggregate-types.is-contained-in-v -->

Exposes `is_contained_in` as a compile-time boolean for constraints and `if constexpr`.

### `riwo::remove_repeat` <a name="remove-repeat"></a>

<!-- signature:riwo.core.aggregate-types.remove-repeat -->

Specializations supply `type` for tuples and variants. The algorithm prepends each type on its first occurrence. An empty tuple stays empty.

### `riwo::remove_repeat_t` <a name="remove-repeat-t"></a>

<!-- signature:riwo.core.aggregate-types.remove-repeat-t -->

Names the nested `type` of `remove_repeat<T>`, preserving the tuple or variant family.

## See also <a name="related"></a>

- [Type names and references](type-tools.md)
- [Core type aliases and byte traits](cxx-type-traits-api.md)
