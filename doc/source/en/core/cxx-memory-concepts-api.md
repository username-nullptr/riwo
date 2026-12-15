These traits and concepts classify `std::shared_ptr`, `std::unique_ptr`, and `std::weak_ptr` types for generic APIs.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/cxx/memory_concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior {#behavior}

Each trait recognizes its corresponding standard smart pointer specialization. `unique_ptr` recognition matches the one-parameter `std::unique_ptr<T>` form, which uses the default deleter. The `_p` concepts remove cv and reference qualifiers before checking. These predicates classify the wrapper type only. They do not test nullness, ownership count, deleter behavior, or whether a weak pointer can be locked.

### Example {#example}

```cpp
#include <riwo/core/cxx/memory_concepts.h>

using reader_t = const std::shared_ptr<int>&;
static_assert(riwo::concepts::shared_ptr_p<reader_t>);
static_assert(not riwo::concepts::shared_ptr<reader_t>);
using custom_t = std::unique_ptr<int, void(*)(int*)>;
static_assert(not riwo::concepts::unique_ptr<custom_t>);
```

## Errors {#errors}

The traits have no runtime errors. Ownership and lifetime behavior continue to follow the standard smart pointer operations used by the caller.

## Declarations {#declarations}

### `riwo::is_shared_ptr` {#is-shared-ptr}

{{signature:riwo.core.cxx.memory.is-shared-ptr}}

True for a `std::shared_ptr<T>` specialization.

### `riwo::is_shared_ptr_v` {#is-shared-ptr-v}

{{signature:riwo.core.cxx.memory.is-shared-ptr-v}}

Reads the compile-time `value` of `is_shared_ptr`.

### `riwo::is_unique_ptr` {#is-unique-ptr}

{{signature:riwo.core.cxx.memory.is-unique-ptr}}

True for a `std::unique_ptr<T>` specialization using the default deleter.

### `riwo::is_unique_ptr_v` {#is-unique-ptr-v}

{{signature:riwo.core.cxx.memory.is-unique-ptr-v}}

Reads the compile-time `value` of `is_unique_ptr`.

### `riwo::is_weak_ptr` {#is-weak-ptr}

{{signature:riwo.core.cxx.memory.is-weak-ptr}}

True for a `std::weak_ptr<T>` specialization.

### `riwo::is_weak_ptr_v` {#is-weak-ptr-v}

{{signature:riwo.core.cxx.memory.is-weak-ptr-v}}

Reads the compile-time `value` of `is_weak_ptr`.

### `riwo::concepts::shared_ptr` {#concepts-shared-ptr}

{{signature:riwo.core.cxx.memory.concepts-shared-ptr}}

Accepts a type matched by `is_shared_ptr_v<T>`.

### `riwo::concepts::shared_ptr_p` {#concepts-shared-ptr-p}

{{signature:riwo.core.cxx.memory.concepts-shared-ptr-p}}

Checks `shared_ptr` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::unique_ptr` {#concepts-unique-ptr}

{{signature:riwo.core.cxx.memory.concepts-unique-ptr}}

Accepts a type matched by `is_unique_ptr_v<T>`.

### `riwo::concepts::unique_ptr_p` {#concepts-unique-ptr-p}

{{signature:riwo.core.cxx.memory.concepts-unique-ptr-p}}

Checks `unique_ptr` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::weak_ptr` {#concepts-weak-ptr}

{{signature:riwo.core.cxx.memory.concepts-weak-ptr}}

Accepts a type matched by `is_weak_ptr_v<T>`.

### `riwo::concepts::weak_ptr_p` {#concepts-weak-ptr-p}

{{signature:riwo.core.cxx.memory.concepts-weak-ptr-p}}

Checks `weak_ptr` after removing cv and reference qualifiers from the checked type.

## Related {#related}

See [observer and signal-slot APIs]({{page:api.toolkit.signal-slot}}) for a [Toolkit]({{page:module.toolkit}}) use of the shared-pointer concept.
