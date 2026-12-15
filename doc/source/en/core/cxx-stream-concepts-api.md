Core stream traits recognize `std::basic_fstream`, `std::basic_ifstream`, and `std::basic_ofstream` for supported character types.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/cxx/stream_concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

`fstream<T, CharT>` accepts the matching standard input, output or bidirectional file stream. The similarly named trait `is_fstream<T, CharT>` recognizes only the bidirectional stream. Its companions `is_ifstream` and `is_ofstream` recognize input and output streams. The `_p` concepts remove references from `T` and retain its cv qualifiers.

### Example <a name="example"></a>

```cpp
#include <riwo/core/cxx/stream_concepts.h>

static_assert(riwo::concepts::any_fstream_p<std::ifstream&>);
static_assert(not riwo::is_any_fstream_v<std::ifstream>);
static_assert(riwo::is_any_ifstream_v<std::ifstream>);
static_assert(not riwo::concepts::any_fstream_p<const std::ifstream&>);
```

## Errors <a name="errors"></a>

The traits have no runtime failure mode. Opening, reading, writing, and stream-state errors remain the responsibility of the stream operation.

## Declarations <a name="declarations"></a>

### `riwo::is_fstream` <a name="is-fstream"></a>

<!-- signature:riwo.core.cxx.stream.is-fstream -->

True for exactly `std::basic_fstream<CharT>`.

### `riwo::is_fstream_v` <a name="is-fstream-v"></a>

<!-- signature:riwo.core.cxx.stream.is-fstream-v -->

Reads the compile-time `value` of `is_fstream`.

### `riwo::is_any_fstream` <a name="is-any-fstream"></a>

<!-- signature:riwo.core.cxx.stream.is-any-fstream -->

Recognizes a bidirectional file stream for any supported character type.

### `riwo::is_any_fstream_v` <a name="is-any-fstream-v"></a>

<!-- signature:riwo.core.cxx.stream.is-any-fstream-v -->

Reads the compile-time `value` of `is_any_fstream`.

### `riwo::is_ofstream` <a name="is-ofstream"></a>

<!-- signature:riwo.core.cxx.stream.is-ofstream -->

True for exactly `std::basic_ofstream<CharT>`.

### `riwo::is_ofstream_v` <a name="is-ofstream-v"></a>

<!-- signature:riwo.core.cxx.stream.is-ofstream-v -->

Reads the compile-time `value` of `is_ofstream`.

### `riwo::is_any_ofstream` <a name="is-any-ofstream"></a>

<!-- signature:riwo.core.cxx.stream.is-any-ofstream -->

Recognizes an output file stream for any supported character type.

### `riwo::is_any_ofstream_v` <a name="is-any-ofstream-v"></a>

<!-- signature:riwo.core.cxx.stream.is-any-ofstream-v -->

Reads the compile-time `value` of `is_any_ofstream`.

### `riwo::is_ifstream` <a name="is-ifstream"></a>

<!-- signature:riwo.core.cxx.stream.is-ifstream -->

True for exactly `std::basic_ifstream<CharT>`.

### `riwo::is_ifstream_v` <a name="is-ifstream-v"></a>

<!-- signature:riwo.core.cxx.stream.is-ifstream-v -->

Reads the compile-time `value` of `is_ifstream`.

### `riwo::is_any_ifstream` <a name="is-any-ifstream"></a>

<!-- signature:riwo.core.cxx.stream.is-any-ifstream -->

Recognizes an input file stream for any supported character type.

### `riwo::is_any_ifstream_v` <a name="is-any-ifstream-v"></a>

<!-- signature:riwo.core.cxx.stream.is-any-ifstream-v -->

Reads the compile-time `value` of `is_any_ifstream`.

### `riwo::concepts::fstream` <a name="concepts-fstream"></a>

<!-- signature:riwo.core.cxx.stream.concepts-fstream -->

Accepts a matching bidirectional, input or output file stream.

### `riwo::concepts::fstream_p` <a name="concepts-fstream-p"></a>

<!-- signature:riwo.core.cxx.stream.concepts-fstream-p -->

Checks `fstream` after removing references from `T`.

### `riwo::concepts::any_fstream` <a name="concepts-any-fstream"></a>

<!-- signature:riwo.core.cxx.stream.concepts-any-fstream -->

Applies `fstream` to all five supported character types.

### `riwo::concepts::any_fstream_p` <a name="concepts-any-fstream-p"></a>

<!-- signature:riwo.core.cxx.stream.concepts-any-fstream-p -->

Checks `any_fstream` after removing references from `T`.

## Related <a name="related"></a>

See [character and string concepts](cxx-string-concepts-api.md) for the `character` constraint used by these declarations.
