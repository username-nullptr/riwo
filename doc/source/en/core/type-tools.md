Inspect type names, expose a member type, or adapt the const qualification and reference category of an argument.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/tools.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Pass a type to `type_name<T>()` for static type information, or pass an object to inspect its `typeid` result. The text is intended for diagnostics and can vary between compilers.

### Example <a name="example"></a>

```cpp
struct item { int index; };
using index_t = riwo::class_member_t<item, decltype(&item::index)>;
static_assert(std::is_same_v<index_t, int>);
```

## Errors and lifetime <a name="errors"></a>

The pointer returned by `type_name` refers to implementation-managed text. Copy it into an owning string if it must survive library unloading. Reference casts preserve the original object lifetime.

## Declarations <a name="declarations"></a>

### `riwo::std_typeid_t` <a name="typeid-hash"></a>

<!-- signature:riwo.core.type-tools.typeid-hash -->

The return type of `std::type_info::hash_code()` for this toolchain.

### `type_name<T>()` <a name="type-name-template"></a>

<!-- signature:riwo.core.type-tools.type-name-template -->

Looks up a diagnostic name using `typeid(T)`.

### `type_name(const std::type_info&)` <a name="type-name-info"></a>

<!-- signature:riwo.core.type-tools.type-name-info -->

Resolves a `std::type_info` object. The GNU branch caches demangled names, falling back to the compiler spelling on failure. Other builds return `type.name()`.

### `type_name(object)` <a name="type-name-object"></a>

<!-- signature:riwo.core.type-tools.type-name-object -->

Passes `typeid(t)` to the type-info overload. A polymorphic glvalue can therefore report the dynamic type.

### `remove_const(const T&)` <a name="remove-const-ref"></a>

<!-- signature:riwo.core.type-tools.remove-const-ref -->

Returns a non-const reference to the same object using `const_cast`. Only modify an object originally created as mutable.

### `remove_const(const T*)` <a name="remove-const-ptr"></a>

<!-- signature:riwo.core.type-tools.remove-const-ptr -->

Casts away const on the pointed-to type. A null input remains null.

### `as_const(const T&)` <a name="as-const-ref"></a>

<!-- signature:riwo.core.type-tools.as-const-ref -->

Returns a const lvalue reference without copying.

### `as_const(const T&&)` <a name="as-const-rvalue"></a>

<!-- signature:riwo.core.type-tools.as-const-rvalue -->

Returns a const rvalue reference to the same object. Consume a temporary within its lifetime.

### `as_const(const T*)` <a name="as-const-ptr"></a>

<!-- signature:riwo.core.type-tools.as-const-ptr -->

Exposes the same address as a pointer to const.

### `riwo::return_reference` <a name="return-reference"></a>

<!-- signature:riwo.core.type-tools.return-reference -->

Forwards its argument with its original value category. A reference to a temporary expires at the end of the full expression.

### `riwo::ignore_unused` <a name="ignore-unused"></a>

<!-- signature:riwo.core.type-tools.ignore-unused -->

Accepts any argument pack and returns void. Arguments are evaluated before the call.

### `riwo::class_member` <a name="class-member"></a>

<!-- signature:riwo.core.type-tools.class-member -->

For a class `T` and member pointer type `U`, exposes the member access expression type with its reference removed.

### `riwo::class_member::type` <a name="class-member-type"></a>

<!-- signature:riwo.core.type-tools.class-member-type -->

Names the reference-stripped member type for `T` and `U`.

### `riwo::class_member_t` <a name="class-member-t"></a>

<!-- signature:riwo.core.type-tools.class-member-t -->

Alias for `class_member<T, U>::type`.

### `riwo::crtp_derived` <a name="crtp-derived"></a>

<!-- signature:riwo.core.type-tools.crtp-derived -->

Selects `Derived` for a CRTP class, or `Base` when `Derived` is `void`.

### `riwo::crtp_derived::type` <a name="crtp-derived-type"></a>

<!-- signature:riwo.core.type-tools.crtp-derived-type -->

Names `Derived` in the primary template. The `void` specialization uses `Base`.

### `riwo::crtp_derived_t` <a name="crtp-derived-t"></a>

<!-- signature:riwo.core.type-tools.crtp-derived-t -->

Use this alias to refer to the selected type in a dependent context.

## See also <a name="related"></a>

- [Tuple and variant traits](aggregate-types.md)
- [Core type aliases and byte traits](cxx-type-traits-api.md)
