Compare two arithmetic values using Riwo’s absolute tolerance for floating-point operands.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/cxx/operators.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

For floating-point inputs, the tolerance is fixed by the expression type and does not scale with magnitude. A difference exactly equal to epsilon fails `equality()`.

### Example {#example}

```cpp
static_assert(riwo::equality(42, 42));
static_assert(riwo::equal_less(2, 3));
```

## Errors and lifetime {#errors}

Mixed arithmetic types follow the language conversions in the underlying operators. A NaN difference fails the epsilon test.

## Declarations {#declarations}

### `riwo::equality` {#equality}

{{signature:riwo.core.numeric-comparison.equality}}

Compares integral inputs with `==`. If either operand is floating point, checks whether the absolute difference is strictly less than the difference type’s machine epsilon.

### `riwo::nequality` {#nequality}

{{signature:riwo.core.numeric-comparison.nequality}}

Returns the logical negation of `equality(a, b)`.

### `riwo::equal_greater` {#equal-greater}

{{signature:riwo.core.numeric-comparison.equal-greater}}

Returns true if `a > b` or `equality(a, b)` holds.

### `riwo::equal_less` {#equal-less}

{{signature:riwo.core.numeric-comparison.equal-less}}

Returns true if `a < b` or `equality(a, b)` holds.

## See also {#related}

- {{page:api.core.cxx-concepts}}
- {{page:api.core.type-tools}}
