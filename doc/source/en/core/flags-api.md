Use `riwo::flags<Enum>` to store a bit mask built from a single enum type. It stores a `uint32_t` mask and exposes enum-aware set operations.

## Header and CMake <a name="header-and-cmake"></a>

Include the relevant header `<riwo/core/flags.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

Choose enum values representing bit masks. A default object has an empty mask. Constructing from a list combines its masks with bitwise OR. `test_flag(f)` requires every bit of `f` to be set. A zero mask matches only an empty object. `set_flag(f, false)` clears the named bits and returns the original object for chaining.

Bitwise assignment updates the mask. The corresponding non-assignment forms create a new `flags` value. Comparisons use the numeric mask. The complement uses a bitwise inversion, with conversion through the enum type. Mask the result to the meaningful flags when the enum defines only a subset of available bits.

The declaration macro creates a type alias. Put the operator macro in the enum's namespace to add enum-to-enum and enum-to-flags OR overloads.

### Example <a name="example"></a>

Declare the mask and enum operators in the enum namespace. This example sets both flags and then clears write access.

```cpp
#include <riwo/core/flags.h>
#include <cstdint>
namespace example {
enum class flag : std::uint32_t { none = 0, read = 1, write = 2 };
RIWO_DECLARE_FLAGS(flags_t, flag);
RIWO_DECLARE_OPERATORS_FOR_FLAGS(flags_t)
}
void check() {
	auto both = example::flag::read | example::flag::write;
	both.set_flag(example::flag::write, false);
	auto has_read = both.test_flag(example::flag::read);
}
```

## Errors and boundary cases <a name="errors"></a>

The enum and integral-mask concepts limit the representation to types no wider than 32 bits. Conversions follow C++ conversions for the requested arithmetic or enum type. Concurrent mutation of one mask requires caller synchronization.

## Declarations <a name="declarations"></a>

### `riwo::concepts::flag_template` <a name="flags-flag-template"></a>

<!-- signature:riwo.core.flags.flag-template -->

Requires an enum with storage no larger than uint32_t.

### `riwo::concepts::flag_number` <a name="flags-flag-number"></a>

<!-- signature:riwo.core.flags.flag-number -->

Requires an integral type with storage no larger than uint32_t.

### `riwo::flags` <a name="flags-flags"></a>

<!-- signature:riwo.core.flags.flags -->

Stores an enum-specific bit mask in one uint32_t value.

### `riwo::flags::enum_t` <a name="flags-enum-t"></a>

<!-- signature:riwo.core.flags.enum-t -->

Names the enum type used by this mask.

### `flags (default)` <a name="flags-constructor-default"></a>

<!-- signature:riwo.core.flags.constructor-default -->

Creates an empty mask.

### `flags (enum)` <a name="flags-constructor-enum"></a>

<!-- signature:riwo.core.flags.constructor-enum -->

Uses the numeric value of a single enum mask.

### `flags (copy)` <a name="flags-constructor-copy"></a>

<!-- signature:riwo.core.flags.constructor-copy -->

Copies the original numeric mask.

### `flags (list)` <a name="flags-constructor-list"></a>

<!-- signature:riwo.core.flags.constructor-list -->

ORs the masks in the initializer list.

### `riwo::flags::operator =` <a name="flags-copy-assignment"></a>

<!-- signature:riwo.core.flags.copy-assignment -->

Copies the mask and returns the destination.

### `operator&= (integer)` <a name="flags-and-assign-integer"></a>

<!-- signature:riwo.core.flags.and-assign-integer -->

Updates and returns this mask using bitwise AND with the supplied integer operand.

### `operator&= (enum)` <a name="flags-and-assign-enum"></a>

<!-- signature:riwo.core.flags.and-assign-enum -->

Updates and returns this mask using bitwise AND with the supplied enum operand.

### `operator|= (flags)` <a name="flags-or-assign-flags"></a>

<!-- signature:riwo.core.flags.or-assign-flags -->

Updates and returns this mask using bitwise OR with the supplied flags operand.

### `operator|= (enum)` <a name="flags-or-assign-enum"></a>

<!-- signature:riwo.core.flags.or-assign-enum -->

Updates and returns this mask using bitwise OR with the supplied enum operand.

### `operator^= (flags)` <a name="flags-xor-assign-flags"></a>

<!-- signature:riwo.core.flags.xor-assign-flags -->

Updates and returns this mask using bitwise XOR with the supplied flags operand.

### `operator^= (enum)` <a name="flags-xor-assign-enum"></a>

<!-- signature:riwo.core.flags.xor-assign-enum -->

Updates and returns this mask using bitwise XOR with the supplied enum operand.

### `operator& (integer)` <a name="flags-and-integer"></a>

<!-- signature:riwo.core.flags.and-integer -->

Returns a new mask from bitwise AND with the supplied integer operand.

### `operator& (enum)` <a name="flags-and-enum"></a>

<!-- signature:riwo.core.flags.and-enum -->

Returns a new mask from bitwise AND with the supplied enum operand.

### `operator| (flags)` <a name="flags-or-flags"></a>

<!-- signature:riwo.core.flags.or-flags -->

Returns a new mask from bitwise OR with the supplied flags operand.

### `operator| (enum)` <a name="flags-or-enum"></a>

<!-- signature:riwo.core.flags.or-enum -->

Returns a new mask from bitwise OR with the supplied enum operand.

### `operator^ (flags)` <a name="flags-xor-flags"></a>

<!-- signature:riwo.core.flags.xor-flags -->

Returns a new mask from bitwise XOR with the supplied flags operand.

### `operator^ (enum)` <a name="flags-xor-enum"></a>

<!-- signature:riwo.core.flags.xor-enum -->

Returns a new mask from bitwise XOR with the supplied enum operand.

### `riwo::flags::operator~` <a name="flags-complement"></a>

<!-- signature:riwo.core.flags.complement -->

Returns the bitwise complement converted through the enum type.

### `riwo::flags::operator!` <a name="flags-empty-test"></a>

<!-- signature:riwo.core.flags.empty-test -->

Returns true for an empty mask.

### `operator<=> (flags)` <a name="flags-compare-flags"></a>

<!-- signature:riwo.core.flags.compare-flags -->

Orders operands according to their numeric mask values.

### `operator== (flags)` <a name="flags-equal-flags"></a>

<!-- signature:riwo.core.flags.equal-flags -->

Compares the complete numeric masks for equality.

### `operator<=> (enum)` <a name="flags-compare-enum"></a>

<!-- signature:riwo.core.flags.compare-enum -->

Orders operands according to their numeric mask values.

### `operator== (enum)` <a name="flags-equal-enum"></a>

<!-- signature:riwo.core.flags.equal-enum -->

Compares the complete numeric masks for equality.

### `riwo::flags::operator T` <a name="flags-arithmetic-conversion"></a>

<!-- signature:riwo.core.flags.arithmetic-conversion -->

Converts the stored bit pattern to the requested arithmetic type.

### `riwo::flags::operator enum_t` <a name="flags-enum-conversion"></a>

<!-- signature:riwo.core.flags.enum-conversion -->

Casts the full numeric mask to the enum type.

### `riwo::flags::operator*` <a name="flags-dereference"></a>

<!-- signature:riwo.core.flags.dereference -->

Returns the uint32_t representation.

### `riwo::flags::value` <a name="flags-value"></a>

<!-- signature:riwo.core.flags.value -->

Returns the mask converted to T, defaulting to uint32_t.

### `riwo::flags::test_flag` <a name="flags-test-flag"></a>

<!-- signature:riwo.core.flags.test-flag -->

Requires all bits in the operand. A zero operand only matches an empty mask.

### `riwo::flags::set_flag` <a name="flags-set-flag"></a>

<!-- signature:riwo.core.flags.set-flag -->

Sets or clears the supplied bits and returns this mask.

### `RIWO_DECLARE_FLAGS` <a name="flags-riwo-declare-flags"></a>

<!-- signature:riwo.core.flags.riwo-declare-flags -->

Declares a type alias from the name and enum type supplied to the macro.

### `RIWO_DECLARE_OPERATORS_FOR_FLAGS` <a name="flags-riwo-declare-operators-for-flags"></a>

<!-- signature:riwo.core.flags.riwo-declare-operators-for-flags -->

Defines enum-to-enum and enum-to-flags OR overloads for the specified alias.

## Related documentation <a name="related"></a>

- [Core Module](../modules/core-index.md)
- [Text values and parameter containers](values-and-parameters-api.md)
