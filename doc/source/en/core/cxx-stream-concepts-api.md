Core stream traits recognize `std::basic_fstream`, `std::basic_ifstream`, and `std::basic_ofstream` for supported character types.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/cxx/stream_concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

`fstream<T, CharT>` accepts the matching standard input, output or bidirectional file stream. The similarly named trait `is_fstream<T, CharT>` recognizes only the bidirectional stream. Its companions `is_ifstream` and `is_ofstream` recognize input and output streams. The `_p` concepts remove references from `T` and retain its cv qualifiers.

### Example {#example}

```cpp
#include <riwo/core/cxx/stream_concepts.h>

static_assert(riwo::concepts::any_fstream_p<std::ifstream&>);
static_assert(not riwo::is_any_fstream_v<std::ifstream>);
static_assert(riwo::is_any_ifstream_v<std::ifstream>);
static_assert(not riwo::concepts::any_fstream_p<const std::ifstream&>);
```

## Errors {#errors}

The traits have no runtime failure mode. Opening, reading, writing, and stream-state errors remain the responsibility of the stream operation.

## Declarations {#declarations}

### `riwo::is_fstream` {#is-fstream}

{{signature:riwo.core.cxx.stream.is-fstream}}

True for exactly `std::basic_fstream<CharT>`.

### `riwo::is_fstream_v` {#is-fstream-v}

{{signature:riwo.core.cxx.stream.is-fstream-v}}

Reads the compile-time `value` of `is_fstream`.

### `riwo::is_any_fstream` {#is-any-fstream}

{{signature:riwo.core.cxx.stream.is-any-fstream}}

Recognizes a bidirectional file stream for any supported character type.

### `riwo::is_any_fstream_v` {#is-any-fstream-v}

{{signature:riwo.core.cxx.stream.is-any-fstream-v}}

Reads the compile-time `value` of `is_any_fstream`.

### `riwo::is_ofstream` {#is-ofstream}

{{signature:riwo.core.cxx.stream.is-ofstream}}

True for exactly `std::basic_ofstream<CharT>`.

### `riwo::is_ofstream_v` {#is-ofstream-v}

{{signature:riwo.core.cxx.stream.is-ofstream-v}}

Reads the compile-time `value` of `is_ofstream`.

### `riwo::is_any_ofstream` {#is-any-ofstream}

{{signature:riwo.core.cxx.stream.is-any-ofstream}}

Recognizes an output file stream for any supported character type.

### `riwo::is_any_ofstream_v` {#is-any-ofstream-v}

{{signature:riwo.core.cxx.stream.is-any-ofstream-v}}

Reads the compile-time `value` of `is_any_ofstream`.

### `riwo::is_ifstream` {#is-ifstream}

{{signature:riwo.core.cxx.stream.is-ifstream}}

True for exactly `std::basic_ifstream<CharT>`.

### `riwo::is_ifstream_v` {#is-ifstream-v}

{{signature:riwo.core.cxx.stream.is-ifstream-v}}

Reads the compile-time `value` of `is_ifstream`.

### `riwo::is_any_ifstream` {#is-any-ifstream}

{{signature:riwo.core.cxx.stream.is-any-ifstream}}

Recognizes an input file stream for any supported character type.

### `riwo::is_any_ifstream_v` {#is-any-ifstream-v}

{{signature:riwo.core.cxx.stream.is-any-ifstream-v}}

Reads the compile-time `value` of `is_any_ifstream`.

### `riwo::concepts::fstream` {#concepts-fstream}

{{signature:riwo.core.cxx.stream.concepts-fstream}}

Accepts a matching bidirectional, input or output file stream.

### `riwo::concepts::fstream_p` {#concepts-fstream-p}

{{signature:riwo.core.cxx.stream.concepts-fstream-p}}

Checks `fstream` after removing references from `T`.

### `riwo::concepts::any_fstream` {#concepts-any-fstream}

{{signature:riwo.core.cxx.stream.concepts-any-fstream}}

Applies `fstream` to all five supported character types.

### `riwo::concepts::any_fstream_p` {#concepts-any-fstream-p}

{{signature:riwo.core.cxx.stream.concepts-any-fstream-p}}

Checks `any_fstream` after removing references from `T`.

## Related {#related}

See [character and string concepts]({{page:api.core.cxx-string-concepts}}) for the `character` constraint used by these declarations.
