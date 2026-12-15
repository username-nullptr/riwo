Serialize a value into bytes and recover it along with the number of bytes consumed.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/serialization/codec.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

For a custom record, give each field a supported type and use `RIWO_SERIALIZE_FIELDS` to select its encoding order. The decoder default-constructs the record and assigns fields in that same order. Use matching field types and order on both sides. Integer codecs copy the native byte representation.

### Example {#example}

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

## Errors and lifetime {#errors}

An out-of-range offset or a truncated integer can raise `riwo::runtime_error`. The `decoder_data` wrapper owns its result. References obtained through `*`, `->` and conversion operators borrow that result.

## Declarations {#declarations}

### `riwo::streamer` {#streamer}

{{signature:riwo.core.serialization.streamer}}

The primary template is empty. Specializations provide `encode(value)` and `decode(buffer, offset)`. For custom records the selected specialization visits `meta_fields()` in tuple order.

### `riwo::decoder_data` {#decoder-data}

{{signature:riwo.core.serialization.decoder-data}}

Stores the decoded object and the number of bytes consumed by this decode. The count is relative to the supplied offset.

### `riwo::decoder_data::data` {#data}

{{signature:riwo.core.serialization.data}}

The decoded `T` object, value-initialized by default.

### `riwo::decoder_data::size` {#size}

{{signature:riwo.core.serialization.size}}

Number of bytes consumed. Add it to the starting offset to find the next record. Defaults to zero.

### `operator*() const` {#dereference-const}

{{signature:riwo.core.serialization.dereference-const}}

Returns a const reference to `data`.

### `operator*()` {#dereference}

{{signature:riwo.core.serialization.dereference}}

Returns a writable reference to `data`.

### `operator->() const` {#arrow-const}

{{signature:riwo.core.serialization.arrow-const}}

Returns a pointer to the const `data` member for member access.

### `operator->()` {#arrow}

{{signature:riwo.core.serialization.arrow}}

Returns a writable pointer to `data`.

### `riwo::decoder_data::operator const T&` {#convert-const}

{{signature:riwo.core.serialization.convert-const}}

Binds a `const T&` directly to `data`.

### `riwo::decoder_data::operator T&` {#convert}

{{signature:riwo.core.serialization.convert}}

Binds a `T&` directly to `data`. Changes affect the stored object.

### `RIWO_SERIALIZE_FIELDS` {#serialize-fields}

{{signature:riwo.core.serialization.serialize-fields}}

Generates const and mutable `meta_fields()` overloads returning tuples of references to the named members. Place it in the public part of the record.

### `RIWO_META_FIELDS` {#meta-fields}

{{signature:riwo.core.serialization.meta-fields}}

Declares fields and registers their names in the same order. Pass parenthesized field specifications, for example `RIWO_META_FIELDS((int, x), (int, y))`.

## See also {#related}

- {{page:api.core.endian}}
- {{page:api.core.exceptions}}
