Serialize a value into bytes and recover it along with the number of bytes consumed.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/serialization/codec.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

For a custom record, give each field a supported type and use `RIWO_SERIALIZE_FIELDS` to select its encoding order. The decoder default-constructs the record and assigns fields in that same order. Use matching field types and order on both sides. Integer codecs copy the native byte representation.

### Example <a name="example"></a>

```cpp
struct point {
	int x{}, y{};
	RIWO_SERIALIZE_FIELDS(x, y)
};
auto encoded = riwo::streamer<point>::encode(point{3, 4});
auto decoded = riwo::streamer<point>::decode(encoded);
int x = decoded->x;
auto next_offset = decoded.size;
```

## Errors and lifetime <a name="errors"></a>

An out-of-range offset or a truncated integer can raise `riwo::runtime_error`. The `decoder_data` wrapper owns its result. References obtained through `*`, `->` and conversion operators borrow that result.

## Declarations <a name="declarations"></a>

### `riwo::streamer` <a name="streamer"></a>

<!-- signature:riwo.core.serialization.streamer -->

The primary template is empty. Specializations provide `encode(value)` and `decode(buffer, offset)`. For custom records the selected specialization visits `meta_fields()` in tuple order.

### `riwo::decoder_data` <a name="decoder-data"></a>

<!-- signature:riwo.core.serialization.decoder-data -->

Stores the decoded object and the number of bytes consumed by this decode. The count is relative to the supplied offset.

### `riwo::decoder_data::data` <a name="data"></a>

<!-- signature:riwo.core.serialization.data -->

The decoded `T` object, value-initialized by default.

### `riwo::decoder_data::size` <a name="size"></a>

<!-- signature:riwo.core.serialization.size -->

Number of bytes consumed. Add it to the starting offset to find the next record. Defaults to zero.

### `operator*() const` <a name="dereference-const"></a>

<!-- signature:riwo.core.serialization.dereference-const -->

Returns a const reference to `data`.

### `operator*()` <a name="dereference"></a>

<!-- signature:riwo.core.serialization.dereference -->

Returns a writable reference to `data`.

### `operator->() const` <a name="arrow-const"></a>

<!-- signature:riwo.core.serialization.arrow-const -->

Returns a pointer to the const `data` member for member access.

### `operator->()` <a name="arrow"></a>

<!-- signature:riwo.core.serialization.arrow -->

Returns a writable pointer to `data`.

### `riwo::decoder_data::operator const T&` <a name="convert-const"></a>

<!-- signature:riwo.core.serialization.convert-const -->

Binds a `const T&` directly to `data`.

### `riwo::decoder_data::operator T&` <a name="convert"></a>

<!-- signature:riwo.core.serialization.convert -->

Binds a `T&` directly to `data`. Changes affect the stored object.

### `RIWO_SERIALIZE_FIELDS` <a name="serialize-fields"></a>

<!-- signature:riwo.core.serialization.serialize-fields -->

Generates const and mutable `meta_fields()` overloads returning tuples of references to the named members. Place it in the public part of the record.

### `RIWO_META_FIELDS` <a name="meta-fields"></a>

<!-- signature:riwo.core.serialization.meta-fields -->

Declares fields and registers their names in the same order. Pass parenthesized field specifications, for example `RIWO_META_FIELDS((int, x), (int, y))`.

## See also <a name="related"></a>

- [Byte order conversions](endian.md)
- [Exceptions and source locations](exceptions.md)
