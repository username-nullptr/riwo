迭代器概念描述 Riwo 容器辅助工具所需的操作。相关 traits 还可从迭代器对象和数组类型推导迭代器类型。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/cxx/container_concepts.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 {#behavior}

`concepts::iterator<T, Iter>` 要求 `++begin == --end` 表达式有效，并且 `T{*begin}` 和 `T{*end}` 能够通过编译。列表初始化会拒绝窄化转换。`any_iterator` 检查同样的表达式，无需构造 `T`。这些检查针对表达式结构。需要标准迭代器语义的 API 应另行声明标准迭代器约束。

`iterator_p<T, Iter>` 规范化 `T` 并保留 `Iter`。`any_iterator_p<Iter>` 规范化 `Iter`。`get_iterator_t<T>` 保留已识别的迭代器类型，对定长数组、未知边界数组及其左值引用给出元素指针。在命名别名前，用 `can_get_iterator_v<T>` 检查这些形式。元素类型也有要求时，使用 `can_get_type_iterator_v<T, Iter>`。它的数组特化要求元素类型精确匹配。

### 示例 {#example}

```cpp
#include <riwo/core/cxx/container_concepts.h>

using values_t = const int[4];
static_assert(riwo::concepts::iterator<int, const int*>);
static_assert(not riwo::concepts::iterator<int, double*>);
static_assert(riwo::can_get_iterator_v<values_t&>);
static_assert(std::is_same_v<riwo::get_iterator_t<values_t&>, const int*>);
```

## 错误 {#errors}

`get_iterator_t<T>` 仅适用于 `get_iterator` 支持的迭代器和数组形式。在检测上下文中应先使用 `can_get_iterator` traits，避免实例化不支持的形式。概念不满足时会产生编译期约束失败。

## 声明 {#declarations}

### `riwo::is_iterator` {#is-iterator}

{{signature:riwo.core.cxx.container.is-iterator}}

检查 `++begin == --end`，以及两个解引用结果能否对 `T` 进行列表初始化。

### `riwo::is_iterator::value` {#is-iterator-value}

{{signature:riwo.core.cxx.container.is-iterator-value}}

`is_iterator` 检查的布尔结果。

### `riwo::is_iterator_v` {#is-iterator-v}

{{signature:riwo.core.cxx.container.is-iterator-v}}

读取 `is_iterator` 的编译期成员 `value`。

### `riwo::is_any_iterator` {#is-any-iterator}

{{signature:riwo.core.cxx.container.is-any-iterator}}

检查 `++begin == --end` 和两个解引用表达式。

### `riwo::is_any_iterator::value` {#is-any-iterator-value}

{{signature:riwo.core.cxx.container.is-any-iterator-value}}

`is_any_iterator` 检查的布尔结果。

### `riwo::is_any_iterator_v` {#is-any-iterator-v}

{{signature:riwo.core.cxx.container.is-any-iterator-v}}

读取 `is_any_iterator` 的编译期成员 `value`。

### `riwo::concepts::iterator` {#concepts-iterator}

{{signature:riwo.core.cxx.container.concepts-iterator}}

执行 `is_iterator_v<T, Iter>` 的检查。

### `riwo::concepts::iterator_p` {#concepts-iterator-p}

{{signature:riwo.core.cxx.container.concepts-iterator-p}}

先去除 `T` 的 cv 限定符和引用，再检查 `iterator<T, Iter>`。

### `riwo::concepts::any_iterator` {#concepts-any-iterator}

{{signature:riwo.core.cxx.container.concepts-any-iterator}}

执行 `is_any_iterator_v<Iter>` 的检查，无需指定元素类型。

### `riwo::concepts::any_iterator_p` {#concepts-any-iterator-p}

{{signature:riwo.core.cxx.container.concepts-any-iterator-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `any_iterator`。

### `riwo::get_iterator` {#get-iterator}

{{signature:riwo.core.cxx.container.get-iterator}}

为可识别的迭代器、数组或数组左值引用提供结果类型别名。

### `riwo::get_iterator<T>::type` {#get-iterator-iterator-type}

{{signature:riwo.core.cxx.container.get-iterator-iterator-type}}

保留可识别的迭代器类型 `T`。

### `riwo::get_iterator<T[N]>::type` {#get-iterator-bounded-array-type}

{{signature:riwo.core.cxx.container.get-iterator-bounded-array-type}}

表示指向数组元素类型的指针，保留元素的 const 限定。

### `riwo::get_iterator<T[]>::type` {#get-iterator-unbounded-array-type}

{{signature:riwo.core.cxx.container.get-iterator-unbounded-array-type}}

表示指向数组元素类型的指针，保留元素的 const 限定。

### `riwo::get_iterator_t` {#get-iterator-t}

{{signature:riwo.core.cxx.container.get-iterator-t}}

取得结果类型 `get_iterator<T>::type`。

### `riwo::can_get_iterator` {#can-get-iterator}

{{signature:riwo.core.cxx.container.can-get-iterator}}

当类型是可识别的迭代器或受支持的数组形式时返回 true。

### `riwo::can_get_iterator_v` {#can-get-iterator-v}

{{signature:riwo.core.cxx.container.can-get-iterator-v}}

读取 `can_get_iterator` 的编译期成员 `value`。

### `riwo::can_get_type_iterator` {#can-get-type-iterator}

{{signature:riwo.core.cxx.container.can-get-type-iterator}}

当 `Iter` 满足 `iterator<T, Iter>`，或是元素类型恰好为 `T` 的数组形式时返回 true。

### `riwo::can_get_type_iterator_v` {#can-get-type-iterator-v}

{{signature:riwo.core.cxx.container.can-get-type-iterator-v}}

读取 `can_get_type_iterator` 的编译期成员 `value`。

## 相关内容 {#related}

字符和字符串类型识别见[字符串概念]({{page:api.core.cxx-string-concepts}})。
