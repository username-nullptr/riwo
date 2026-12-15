Use `riwo::flags<Enum>` to store a bit mask built from a single enum type. It stores a `uint32_t` mask and exposes enum-aware set operations.

## Header and CMake {#header-and-cmake}

Include the relevant header `<riwo/core/flags.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

Choose enum values representing bit masks. A default object has an empty mask. Constructing from a list combines its masks with bitwise OR. `test_flag(f)` requires every bit of `f` to be set. A zero mask matches only an empty object. `set_flag(f, false)` clears the named bits and returns the original object for chaining.

Bitwise assignment updates the mask. The corresponding non-assignment forms create a new `flags` value. Comparisons use the numeric mask. The complement uses a bitwise inversion, with conversion through the enum type. Mask the result to the meaningful flags when the enum defines only a subset of available bits.

The declaration macro creates a type alias. Put the operator macro in the enum's namespace to add enum-to-enum and enum-to-flags OR overloads.

### Example {#example}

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

## Errors and boundary cases {#errors}

The enum and integral-mask concepts limit the representation to types no wider than 32 bits. Conversions follow C++ conversions for the requested arithmetic or enum type. Concurrent mutation of one mask requires caller synchronization.

## Declarations {#declarations}

### `riwo::concepts::flag_template` {#flags-flag-template}

{{signature:riwo.core.flags.flag-template}}

Requires an enum with storage no larger than uint32_t.

### `riwo::concepts::flag_number` {#flags-flag-number}

{{signature:riwo.core.flags.flag-number}}

Requires an integral type with storage no larger than uint32_t.

### `riwo::flags` {#flags-flags}

{{signature:riwo.core.flags.flags}}

Stores an enum-specific bit mask in one uint32_t value.

### `riwo::flags::enum_t` {#flags-enum-t}

{{signature:riwo.core.flags.enum-t}}

Names the enum type used by this mask.

### `flags (default)` {#flags-constructor-default}

{{signature:riwo.core.flags.constructor-default}}

Creates an empty mask.

### `flags (enum)` {#flags-constructor-enum}

{{signature:riwo.core.flags.constructor-enum}}

Uses the numeric value of a single enum mask.

### `flags (copy)` {#flags-constructor-copy}

{{signature:riwo.core.flags.constructor-copy}}

Copies the original numeric mask.

### `flags (list)` {#flags-constructor-list}

{{signature:riwo.core.flags.constructor-list}}

ORs the masks in the initializer list.

### `riwo::flags::operator =` {#flags-copy-assignment}

{{signature:riwo.core.flags.copy-assignment}}

Copies the mask and returns the destination.

### `operator&= (integer)` {#flags-and-assign-integer}

{{signature:riwo.core.flags.and-assign-integer}}

Updates and returns this mask using bitwise AND with the supplied integer operand.

### `operator&= (enum)` {#flags-and-assign-enum}

{{signature:riwo.core.flags.and-assign-enum}}

Updates and returns this mask using bitwise AND with the supplied enum operand.

### `operator|= (flags)` {#flags-or-assign-flags}

{{signature:riwo.core.flags.or-assign-flags}}

Updates and returns this mask using bitwise OR with the supplied flags operand.

### `operator|= (enum)` {#flags-or-assign-enum}

{{signature:riwo.core.flags.or-assign-enum}}

Updates and returns this mask using bitwise OR with the supplied enum operand.

### `operator^= (flags)` {#flags-xor-assign-flags}

{{signature:riwo.core.flags.xor-assign-flags}}

Updates and returns this mask using bitwise XOR with the supplied flags operand.

### `operator^= (enum)` {#flags-xor-assign-enum}

{{signature:riwo.core.flags.xor-assign-enum}}

Updates and returns this mask using bitwise XOR with the supplied enum operand.

### `operator& (integer)` {#flags-and-integer}

{{signature:riwo.core.flags.and-integer}}

Returns a new mask from bitwise AND with the supplied integer operand.

### `operator& (enum)` {#flags-and-enum}

{{signature:riwo.core.flags.and-enum}}

Returns a new mask from bitwise AND with the supplied enum operand.

### `operator| (flags)` {#flags-or-flags}

{{signature:riwo.core.flags.or-flags}}

Returns a new mask from bitwise OR with the supplied flags operand.

### `operator| (enum)` {#flags-or-enum}

{{signature:riwo.core.flags.or-enum}}

Returns a new mask from bitwise OR with the supplied enum operand.

### `operator^ (flags)` {#flags-xor-flags}

{{signature:riwo.core.flags.xor-flags}}

Returns a new mask from bitwise XOR with the supplied flags operand.

### `operator^ (enum)` {#flags-xor-enum}

{{signature:riwo.core.flags.xor-enum}}

Returns a new mask from bitwise XOR with the supplied enum operand.

### `riwo::flags::operator~` {#flags-complement}

{{signature:riwo.core.flags.complement}}

Returns the bitwise complement converted through the enum type.

### `riwo::flags::operator!` {#flags-empty-test}

{{signature:riwo.core.flags.empty-test}}

Returns true for an empty mask.

### `operator<=> (flags)` {#flags-compare-flags}

{{signature:riwo.core.flags.compare-flags}}

Orders operands according to their numeric mask values.

### `operator== (flags)` {#flags-equal-flags}

{{signature:riwo.core.flags.equal-flags}}

Compares the complete numeric masks for equality.

### `operator<=> (enum)` {#flags-compare-enum}

{{signature:riwo.core.flags.compare-enum}}

Orders operands according to their numeric mask values.

### `operator== (enum)` {#flags-equal-enum}

{{signature:riwo.core.flags.equal-enum}}

Compares the complete numeric masks for equality.

### `riwo::flags::operator T` {#flags-arithmetic-conversion}

{{signature:riwo.core.flags.arithmetic-conversion}}

Converts the stored bit pattern to the requested arithmetic type.

### `riwo::flags::operator enum_t` {#flags-enum-conversion}

{{signature:riwo.core.flags.enum-conversion}}

Casts the full numeric mask to the enum type.

### `riwo::flags::operator*` {#flags-dereference}

{{signature:riwo.core.flags.dereference}}

Returns the uint32_t representation.

### `riwo::flags::value` {#flags-value}

{{signature:riwo.core.flags.value}}

Returns the mask converted to T, defaulting to uint32_t.

### `riwo::flags::test_flag` {#flags-test-flag}

{{signature:riwo.core.flags.test-flag}}

Requires all bits in the operand. A zero operand only matches an empty mask.

### `riwo::flags::set_flag` {#flags-set-flag}

{{signature:riwo.core.flags.set-flag}}

Sets or clears the supplied bits and returns this mask.

### `RIWO_DECLARE_FLAGS` {#flags-riwo-declare-flags}

{{signature:riwo.core.flags.riwo-declare-flags}}

Declares a type alias from the name and enum type supplied to the macro.

### `RIWO_DECLARE_OPERATORS_FOR_FLAGS` {#flags-riwo-declare-operators-for-flags}

{{signature:riwo.core.flags.riwo-declare-operators-for-flags}}

Defines enum-to-enum and enum-to-flags OR overloads for the specified alias.

## Related documentation {#related}

- {{page:module.core}}
- {{page:api.core.values-and-parameters}}
