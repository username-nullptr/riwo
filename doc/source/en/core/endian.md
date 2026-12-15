Use `hton` and `ntoh` at a network boundary or select a specific byte order for stored values.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/serialization/endian.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

For an array pass a writable pointer and an element count. Each element changes byte order independently. Passing a pointer to individual bytes makes every element one byte wide and therefore leaves the byte sequence intact.

### Example <a name="example"></a>

```cpp
std::uint16_t ports[] = {80, 443};
riwo::hton(ports, 2);
riwo::ntoh(ports, 2);
```

## Errors and lifetime <a name="errors"></a>

The pointer overloads trust `len`. Provide writable storage for that many complete elements, and keep it alive throughout the call.

## Declarations <a name="declarations"></a>

### `riwo::is_little_endian` <a name="is-little-endian"></a>

<!-- signature:riwo.core.endian.is-little-endian -->

Reports whether a multibyte integer stores its least significant byte first on this host.

### `riwo::is_big_endian` <a name="is-big-endian"></a>

<!-- signature:riwo.core.endian.is-big-endian -->

Returns the negation of `is_little_endian()`.

### `hton(arithmetic)` <a name="hton-arithmetic"></a>

<!-- signature:riwo.core.endian.hton-arithmetic -->

Converts from host order to network (big-endian) order. Returns the converted arithmetic value by value.

### `hton(enum)` <a name="hton-enum"></a>

<!-- signature:riwo.core.endian.hton-enum -->

Converts from host order to network (big-endian) order. Uses an unsigned integer of the same size and converts the result back to the enum type.

### `hton(data, len)` <a name="hton-data"></a>

<!-- signature:riwo.core.endian.hton-data -->

Converts from host order to network (big-endian) order. Processes `len` elements in place, defaulting to one, and returns the original pointer.

### `ntoh(arithmetic)` <a name="ntoh-arithmetic"></a>

<!-- signature:riwo.core.endian.ntoh-arithmetic -->

Converts from network (big-endian) order to host order. Returns the converted arithmetic value by value.

### `ntoh(enum)` <a name="ntoh-enum"></a>

<!-- signature:riwo.core.endian.ntoh-enum -->

Converts from network (big-endian) order to host order. Uses an unsigned integer of the same size and converts the result back to the enum type.

### `ntoh(data, len)` <a name="ntoh-data"></a>

<!-- signature:riwo.core.endian.ntoh-data -->

Converts from network (big-endian) order to host order. Processes `len` elements in place, defaulting to one, and returns the original pointer.

### `reverse(arithmetic)` <a name="reverse-arithmetic"></a>

<!-- signature:riwo.core.endian.reverse-arithmetic -->

Reverses the bytes of each value unconditionally. Returns the converted arithmetic value by value.

### `reverse(enum)` <a name="reverse-enum"></a>

<!-- signature:riwo.core.endian.reverse-enum -->

Reverses the bytes of each value unconditionally. Uses an unsigned integer of the same size and converts the result back to the enum type.

### `reverse(data, len)` <a name="reverse-data"></a>

<!-- signature:riwo.core.endian.reverse-data -->

Reverses the bytes of each value unconditionally. Processes `len` elements in place, defaulting to one, and returns the original pointer.

### `to_big_endian(arithmetic)` <a name="to-big-endian-arithmetic"></a>

<!-- signature:riwo.core.endian.to-big-endian-arithmetic -->

Converts a native representation to big-endian order. Returns the converted arithmetic value by value.

### `to_big_endian(enum)` <a name="to-big-endian-enum"></a>

<!-- signature:riwo.core.endian.to-big-endian-enum -->

Converts a native representation to big-endian order. Uses an unsigned integer of the same size and converts the result back to the enum type.

### `to_big_endian(data, len)` <a name="to-big-endian-data"></a>

<!-- signature:riwo.core.endian.to-big-endian-data -->

Converts a native representation to big-endian order. Processes `len` elements in place, defaulting to one, and returns the original pointer.

### `to_little_endian(arithmetic)` <a name="to-little-endian-arithmetic"></a>

<!-- signature:riwo.core.endian.to-little-endian-arithmetic -->

Converts a native representation to little-endian order. Returns the converted arithmetic value by value.

### `to_little_endian(enum)` <a name="to-little-endian-enum"></a>

<!-- signature:riwo.core.endian.to-little-endian-enum -->

Converts a native representation to little-endian order. Uses an unsigned integer of the same size and converts the result back to the enum type.

### `to_little_endian(data, len)` <a name="to-little-endian-data"></a>

<!-- signature:riwo.core.endian.to-little-endian-data -->

Converts a native representation to little-endian order. Processes `len` elements in place, defaulting to one, and returns the original pointer.

## See also <a name="related"></a>

- [streamer and decoder_data](serialization.md)
- [Buffer views and helpers](buffers-api.md)
