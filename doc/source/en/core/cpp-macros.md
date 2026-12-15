Inspect compiler settings, control special member functions, and arrange initialization within a translation unit.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/cplusplus.h>
#include <riwo/core/static_registration.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Place deletion macros inside the affected class with its unqualified name. Place `RIWO_REGISTRATION` at namespace scope in a translation unit that is linked into the program. Each expansion uses a line-based local name.

### Example <a name="example"></a>

```cpp
class session {
	RIWO_DISABLE_COPY_MOVE(session)
public:
	session() = default;
};
```

## Errors and lifetime <a name="errors"></a>

Avoid relying on the initialization order of objects in other translation units. A registration in an unreferenced static-library object may be omitted by the linker.

## Declarations <a name="declarations"></a>

### `RIWO_CPLUSPLUS` <a name="language"></a>

<!-- signature:riwo.core.cpp-macros.language -->

Exposes `_MSVC_LANG` under MSVC and `__cplusplus` elsewhere. The header requires a value of at least `202002L`.

### `RIWO_STD_CXX` <a name="dialect"></a>

<!-- signature:riwo.core.cpp-macros.dialect -->

Riwo’s language feature selector. It expands to `20` below `202307L`, to `23` from `202307L` to below `202600L`, and to the experimental token `2b` above that range.

### `RIWO_OS_64BIT` <a name="64-bit"></a>

<!-- signature:riwo.core.cpp-macros.64-bit -->

Defined for the 64-bit Windows, x86-64 and ARM64 targets recognized by the header. Test with `#ifdef`.

### `RIWO_OS_32BIT` <a name="32-bit"></a>

<!-- signature:riwo.core.cpp-macros.32-bit -->

Defined by the fallback architecture branch when `RIWO_OS_64BIT` is absent.

### `RIWO_UNUSED` <a name="unused"></a>

<!-- signature:riwo.core.cpp-macros.unused -->

Casts `x` to void. The expression is still evaluated.

### `RIWO_SHARP` <a name="sharp"></a>

<!-- signature:riwo.core.cpp-macros.sharp -->

Expands its argument before converting it to a string literal.

### `RIWO_CAT` <a name="cat"></a>

<!-- signature:riwo.core.cpp-macros.cat -->

Expands two arguments and concatenates the resulting preprocessing tokens.

### `RIWO_AUTO_XX_NAME` <a name="auto-name"></a>

<!-- signature:riwo.core.cpp-macros.auto-name -->

Combines the prefix and the source line number into an identifier. Reusing a prefix on the same line can cause a collision.

### `RIWO_DISABLE_COPY` <a name="disable-copy"></a>

<!-- signature:riwo.core.cpp-macros.disable-copy -->

Deletes the copy constructor and the copy assignment operators for the named class.

### `RIWO_DISABLE_MOVE` <a name="disable-move"></a>

<!-- signature:riwo.core.cpp-macros.disable-move -->

Deletes the move constructor and the move assignment operators for the named class.

### `RIWO_DISABLE_COPY_MOVE` <a name="disable-copy-move"></a>

<!-- signature:riwo.core.cpp-macros.disable-copy-move -->

Applies both deletion macros inside the named class. Declare any required default constructor explicitly.

### `RIWO_CRTP_VIRTUAL` <a name="crtp-virtual"></a>

<!-- signature:riwo.core.cpp-macros.crtp-virtual -->

An empty annotation by default, defined only if it has no prior definition.

### `RIWO_CRTP_OVERRIDE` <a name="crtp-override"></a>

<!-- signature:riwo.core.cpp-macros.crtp-override -->

An override annotation hook for CRTP declarations. Its default expansion is empty.

### `RIWO_DEFAULT_REGISTRATION` <a name="default-registration"></a>

<!-- signature:riwo.core.cpp-macros.default-registration -->

Defines a translation-unit-local helper and an object that calls it during static initialization. Supply the registration body immediately after the macro.

### `RIWO_REGISTRATION` <a name="registration"></a>

<!-- signature:riwo.core.cpp-macros.registration -->

Registers code to run during initialization. MSVC selects `RIWO_DEFAULT_REGISTRATION`. The other branch decorates a static function with the GNU constructor attribute.

## See also <a name="related"></a>

- [SDK version and build features](build-features.md)
- [Type names and references](type-tools.md)
