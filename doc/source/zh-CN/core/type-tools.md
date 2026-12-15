查询类型名、取得成员类型，或调整参数的常量限定与引用类别。

## 头文件与 CMake {#header-and-cmake}

```cpp
#include <riwo/core/cxx/tools.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 {#behavior}

使用 `type_name<T>()` 获取静态类型信息，或传入对象检查其 `typeid` 结果。返回的文本用于诊断，不同编译器可能产生不同结果。

### 示例 {#example}

```cpp
struct item { int index; };
using index_t = riwo::class_member_t<item, decltype(&item::index)>;
static_assert(std::is_same_v<index_t, int>);
```

## 错误与生命周期 {#errors}

`type_name` 返回的指针指向实现管理的文本。若需在库卸载之后使用，请复制到拥有存储的字符串。引用转换沿用原有对象的生命周期。

## 声明 {#declarations}

### `riwo::std_typeid_t` {#typeid-hash}

{{signature:riwo.core.type-tools.typeid-hash}}

当前工具链中 `std::type_info::hash_code()` 的返回类型。

### `type_name<T>()` {#type-name-template}

{{signature:riwo.core.type-tools.type-name-template}}

通过 `typeid(T)` 获取便于诊断的类型名。

### `type_name(const std::type_info&)` {#type-name-info}

{{signature:riwo.core.type-tools.type-name-info}}

从 `std::type_info` 获取名称。GNU 分支缓存还原后的名称，解析失败时使用编译器提供的名称。其他构建返回 `type.name()`。

### `type_name(object)` {#type-name-object}

{{signature:riwo.core.type-tools.type-name-object}}

将 `typeid(t)` 传给类型信息重载。多态泛左值能够报告动态类型。

### `remove_const(const T&)` {#remove-const-ref}

{{signature:riwo.core.type-tools.remove-const-ref}}

通过 `const_cast` 返回同一对象的非常量引用。只有原对象可写时才能修改。

### `remove_const(const T*)` {#remove-const-ptr}

{{signature:riwo.core.type-tools.remove-const-ptr}}

移除所指类型的 const 限定。空指针输入仍返回空指针。

### `as_const(const T&)` {#as-const-ref}

{{signature:riwo.core.type-tools.as-const-ref}}

返回常量左值引用，无需复制。

### `as_const(const T&&)` {#as-const-rvalue}

{{signature:riwo.core.type-tools.as-const-rvalue}}

返回同一对象的常量右值引用。临时对象须在有效期内使用。

### `as_const(const T*)` {#as-const-ptr}

{{signature:riwo.core.type-tools.as-const-ptr}}

通过指向常量的指针返回同一地址。

### `riwo::return_reference` {#return-reference}

{{signature:riwo.core.type-tools.return-reference}}

按原值类别转发参数。对临时对象的引用在完整表达式结束时失效。

### `riwo::ignore_unused` {#ignore-unused}

{{signature:riwo.core.type-tools.ignore-unused}}

接受任意参数包并返回 void。实参在调用前求值。

### `riwo::class_member` {#class-member}

{{signature:riwo.core.type-tools.class-member}}

给定类 `T` 和成员指针类型 `U`，提供移除引用后的成员访问表达式类型。

### `riwo::class_member::type` {#class-member-type}

{{signature:riwo.core.type-tools.class-member-type}}

表示根据 `T` 和 `U` 得到的去引用成员类型。

### `riwo::class_member_t` {#class-member-t}

{{signature:riwo.core.type-tools.class-member-t}}

`class_member<T, U>::type` 的别名。

### `riwo::crtp_derived` {#crtp-derived}

{{signature:riwo.core.type-tools.crtp-derived}}

为 CRTP 类选取 `Derived`。当 `Derived` 是 `void` 时选取 `Base`。

### `riwo::crtp_derived::type` {#crtp-derived-type}

{{signature:riwo.core.type-tools.crtp-derived-type}}

主模板中表示 `Derived`，`void` 特化中表示 `Base`。

### `riwo::crtp_derived_t` {#crtp-derived-t}

{{signature:riwo.core.type-tools.crtp-derived-t}}

可在依赖模板参数的上下文中通过此别名引用选出的类型。

## 参见 {#related}

- {{page:api.core.aggregate-types}}
- {{page:api.core.cxx-type-traits}}
