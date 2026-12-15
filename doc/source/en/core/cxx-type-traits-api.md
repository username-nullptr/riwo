This header provides short aliases for standard chrono types, fixed-width byte mappings, and pointer-sized integer types.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/cxx/type_traits.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

`duration` and `time_point` alias the corresponding `std::chrono` templates. The named duration aliases use the standard periods from nanoseconds through years. `byte_type<N>` exposes signed and unsigned integer types for widths of 1, 2, 4, or 8 bytes. `byte_unsigned_t<N>` and `byte_signed_t<N>` select those nested types. `sizeof_type<T>` inherits the mapping for `sizeof(T)` and publishes the byte count as `bytes`. `uintptr_t` and `intptr_t` use the unsigned or signed mapping for `void*`, so their width follows the target ABI.

### Example <a name="example"></a>

```cpp
#include <riwo/core/cxx/type_traits.h>
#include <cstdint>

static_assert(std::is_same_v<riwo::byte_unsigned_t<2>, std::uint16_t>);
static_assert(sizeof(riwo::intptr_t) == sizeof(void*));
using three_bytes_t = std::uint8_t[3];
static_assert(riwo::sizeof_type<three_bytes_t>::bytes == 3);
```

## Errors <a name="errors"></a>

`byte_type<N>` has no integer member aliases for widths other than 1, 2, 4 or 8. `sizeof_type<T>::bytes` still works for other sizes when `sizeof(T)` is valid. Naming a signed or unsigned alias for one of those sizes is ill-formed.

## Declarations <a name="declarations"></a>

### `riwo::size_t` <a name="size-t"></a>

<!-- signature:riwo.core.cxx.type-traits.size-t -->

Aliases `std::size_t`.

### `riwo::duration` <a name="duration"></a>

<!-- signature:riwo.core.cxx.type-traits.duration -->

Aliases `std::chrono::duration`.

### `riwo::nanoseconds` <a name="nanoseconds"></a>

<!-- signature:riwo.core.cxx.type-traits.nanoseconds -->

Aliases `std::chrono::nanoseconds`.

### `riwo::microseconds` <a name="microseconds"></a>

<!-- signature:riwo.core.cxx.type-traits.microseconds -->

Aliases `std::chrono::microseconds`.

### `riwo::milliseconds` <a name="milliseconds"></a>

<!-- signature:riwo.core.cxx.type-traits.milliseconds -->

Aliases `std::chrono::milliseconds`.

### `riwo::seconds` <a name="seconds"></a>

<!-- signature:riwo.core.cxx.type-traits.seconds -->

Aliases `std::chrono::seconds`.

### `riwo::minutes` <a name="minutes"></a>

<!-- signature:riwo.core.cxx.type-traits.minutes -->

Aliases `std::chrono::minutes`.

### `riwo::hours` <a name="hours"></a>

<!-- signature:riwo.core.cxx.type-traits.hours -->

Aliases `std::chrono::hours`.

### `riwo::days` <a name="days"></a>

<!-- signature:riwo.core.cxx.type-traits.days -->

Aliases `std::chrono::days`.

### `riwo::weeks` <a name="weeks"></a>

<!-- signature:riwo.core.cxx.type-traits.weeks -->

Aliases `std::chrono::weeks`.

### `riwo::months` <a name="months"></a>

<!-- signature:riwo.core.cxx.type-traits.months -->

Aliases `std::chrono::months`.

### `riwo::years` <a name="years"></a>

<!-- signature:riwo.core.cxx.type-traits.years -->

Aliases `std::chrono::years`.

### `riwo::time_point` <a name="time-point"></a>

<!-- signature:riwo.core.cxx.type-traits.time-point -->

Aliases `std::chrono::time_point`.

### `riwo::byte_type` <a name="byte-type"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type -->

Provides exact-width signed and unsigned aliases for 1, 2, 4 and 8 bytes. Other widths leave the primary template empty.

### `riwo::byte_type<1>::unsigned_t` <a name="byte-type-1-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-1-unsigned-t -->

Names the 1-byte integer type `uint8_t`.

### `riwo::byte_type<1>::signed_t` <a name="byte-type-1-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-1-signed-t -->

Names the 1-byte integer type `int8_t`.

### `riwo::byte_type<2>::unsigned_t` <a name="byte-type-2-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-2-unsigned-t -->

Names the 2-byte integer type `uint16_t`.

### `riwo::byte_type<2>::signed_t` <a name="byte-type-2-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-2-signed-t -->

Names the 2-byte integer type `int16_t`.

### `riwo::byte_type<4>::unsigned_t` <a name="byte-type-4-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-4-unsigned-t -->

Names the 4-byte integer type `uint32_t`.

### `riwo::byte_type<4>::signed_t` <a name="byte-type-4-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-4-signed-t -->

Names the 4-byte integer type `int32_t`.

### `riwo::byte_type<8>::unsigned_t` <a name="byte-type-8-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-8-unsigned-t -->

Names the 8-byte integer type `uint64_t`.

### `riwo::byte_type<8>::signed_t` <a name="byte-type-8-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-type-8-signed-t -->

Names the 8-byte integer type `int64_t`.

### `riwo::byte_unsigned_t` <a name="byte-unsigned-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-unsigned-t -->

Selects `byte_type<N>::unsigned_t`.

### `riwo::byte_signed_t` <a name="byte-signed-t"></a>

<!-- signature:riwo.core.cxx.type-traits.byte-signed-t -->

Selects `byte_type<N>::signed_t`.

### `riwo::sizeof_type` <a name="sizeof-type"></a>

<!-- signature:riwo.core.cxx.type-traits.sizeof-type -->

Provides `bytes` and inherits the member aliases of `byte_type<sizeof(T)>`.

### `riwo::sizeof_type::bytes` <a name="sizeof-type-bytes"></a>

<!-- signature:riwo.core.cxx.type-traits.sizeof-type-bytes -->

Equals `sizeof(T)`, even when the byte type mapping has no integer aliases.

### `riwo::uintptr_t` <a name="uintptr-t"></a>

<!-- signature:riwo.core.cxx.type-traits.uintptr-t -->

Selects the unsigned integer alias for `sizeof(void*)`.

### `riwo::intptr_t` <a name="intptr-t"></a>

<!-- signature:riwo.core.cxx.type-traits.intptr-t -->

Selects the signed integer alias for `sizeof(void*)`.

## Related <a name="related"></a>

See [Core type concepts](cxx-concepts-api.md) for time-point and duration predicates.
