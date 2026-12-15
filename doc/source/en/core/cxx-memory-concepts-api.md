These traits and concepts classify `std::shared_ptr`, `std::unique_ptr`, and `std::weak_ptr` types for generic APIs.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/cxx/memory_concepts.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Behavior <a name="behavior"></a>

Each trait recognizes its corresponding standard smart pointer specialization. `unique_ptr` recognition matches the one-parameter `std::unique_ptr<T>` form, which uses the default deleter. The `_p` concepts remove cv and reference qualifiers before checking. These predicates classify the wrapper type only. They do not test nullness, ownership count, deleter behavior, or whether a weak pointer can be locked.

### Example <a name="example"></a>

```cpp
#include <riwo/core/cxx/memory_concepts.h>

using reader_t = const std::shared_ptr<int>&;
static_assert(riwo::concepts::shared_ptr_p<reader_t>);
static_assert(not riwo::concepts::shared_ptr<reader_t>);
using custom_t = std::unique_ptr<int, void(*)(int*)>;
static_assert(not riwo::concepts::unique_ptr<custom_t>);
```

## Errors <a name="errors"></a>

The traits have no runtime errors. Ownership and lifetime behavior continue to follow the standard smart pointer operations used by the caller.

## Declarations <a name="declarations"></a>

### `riwo::is_shared_ptr` <a name="is-shared-ptr"></a>

<!-- signature:riwo.core.cxx.memory.is-shared-ptr -->

True for a `std::shared_ptr<T>` specialization.

### `riwo::is_shared_ptr_v` <a name="is-shared-ptr-v"></a>

<!-- signature:riwo.core.cxx.memory.is-shared-ptr-v -->

Reads the compile-time `value` of `is_shared_ptr`.

### `riwo::is_unique_ptr` <a name="is-unique-ptr"></a>

<!-- signature:riwo.core.cxx.memory.is-unique-ptr -->

True for a `std::unique_ptr<T>` specialization using the default deleter.

### `riwo::is_unique_ptr_v` <a name="is-unique-ptr-v"></a>

<!-- signature:riwo.core.cxx.memory.is-unique-ptr-v -->

Reads the compile-time `value` of `is_unique_ptr`.

### `riwo::is_weak_ptr` <a name="is-weak-ptr"></a>

<!-- signature:riwo.core.cxx.memory.is-weak-ptr -->

True for a `std::weak_ptr<T>` specialization.

### `riwo::is_weak_ptr_v` <a name="is-weak-ptr-v"></a>

<!-- signature:riwo.core.cxx.memory.is-weak-ptr-v -->

Reads the compile-time `value` of `is_weak_ptr`.

### `riwo::concepts::shared_ptr` <a name="concepts-shared-ptr"></a>

<!-- signature:riwo.core.cxx.memory.concepts-shared-ptr -->

Accepts a type matched by `is_shared_ptr_v<T>`.

### `riwo::concepts::shared_ptr_p` <a name="concepts-shared-ptr-p"></a>

<!-- signature:riwo.core.cxx.memory.concepts-shared-ptr-p -->

Checks `shared_ptr` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::unique_ptr` <a name="concepts-unique-ptr"></a>

<!-- signature:riwo.core.cxx.memory.concepts-unique-ptr -->

Accepts a type matched by `is_unique_ptr_v<T>`.

### `riwo::concepts::unique_ptr_p` <a name="concepts-unique-ptr-p"></a>

<!-- signature:riwo.core.cxx.memory.concepts-unique-ptr-p -->

Checks `unique_ptr` after removing cv and reference qualifiers from the checked type.

### `riwo::concepts::weak_ptr` <a name="concepts-weak-ptr"></a>

<!-- signature:riwo.core.cxx.memory.concepts-weak-ptr -->

Accepts a type matched by `is_weak_ptr_v<T>`.

### `riwo::concepts::weak_ptr_p` <a name="concepts-weak-ptr-p"></a>

<!-- signature:riwo.core.cxx.memory.concepts-weak-ptr-p -->

Checks `weak_ptr` after removing cv and reference qualifiers from the checked type.

## Related <a name="related"></a>

See [observer and signal-slot APIs](../toolkit/signal-slot-api.md) for a [Toolkit](../modules/toolkit-index.md) use of the shared-pointer concept.
