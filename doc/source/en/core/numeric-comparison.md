Compare two arithmetic values using Riwo’s absolute tolerance for floating-point operands.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/operators.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

For floating-point inputs, the tolerance is fixed by the expression type and does not scale with magnitude. A difference exactly equal to epsilon fails `equality()`.

### Example <a name="example"></a>

```cpp
static_assert(riwo::equality(42, 42));
static_assert(riwo::equal_less(2, 3));
```

## Errors and lifetime <a name="errors"></a>

Mixed arithmetic types follow the language conversions in the underlying operators. A NaN difference fails the epsilon test.

## Declarations <a name="declarations"></a>

### `riwo::equality` <a name="equality"></a>

<!-- signature:riwo.core.numeric-comparison.equality -->

Compares integral inputs with `==`. If either operand is floating point, checks whether the absolute difference is strictly less than the difference type’s machine epsilon.

### `riwo::nequality` <a name="nequality"></a>

<!-- signature:riwo.core.numeric-comparison.nequality -->

Returns the logical negation of `equality(a, b)`.

### `riwo::equal_greater` <a name="equal-greater"></a>

<!-- signature:riwo.core.numeric-comparison.equal-greater -->

Returns true if `a > b` or `equality(a, b)` holds.

### `riwo::equal_less` <a name="equal-less"></a>

<!-- signature:riwo.core.numeric-comparison.equal-less -->

Returns true if `a < b` or `equality(a, b)` holds.

## See also <a name="related"></a>

- [Core type concepts](cxx-concepts-api.md)
- [Type names and references](type-tools.md)
