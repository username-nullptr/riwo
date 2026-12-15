这些 traits 和概念用于在泛型 API 中识别 `std::shared_ptr`、`std::unique_ptr` 与 `std::weak_ptr` 类型。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/cxx/memory_concepts.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 {#behavior}

每个 trait 都识别对应的标准智能指针特化。`unique_ptr` 识别的是单参数 `std::unique_ptr<T>` 形式，也就是使用默认删除器的类型。`_p` 概念会先移除 cv 限定符和引用再进行检查。这些谓词只分类包装器类型，不会检查空值、所有权计数、删除器行为或弱指针能否成功提升。

### 示例 {#example}

```cpp
#include <riwo/core/cxx/memory_concepts.h>

using reader_t = const std::shared_ptr<int>&;
static_assert(riwo::concepts::shared_ptr_p<reader_t>);
static_assert(not riwo::concepts::shared_ptr<reader_t>);
using custom_t = std::unique_ptr<int, void(*)(int*)>;
static_assert(not riwo::concepts::unique_ptr<custom_t>);
```

## 错误 {#errors}

这些 traits 没有运行时错误。所有权和生命周期仍遵循调用方使用的标准智能指针操作。

## 声明 {#declarations}

### `riwo::is_shared_ptr` {#is-shared-ptr}

{{signature:riwo.core.cxx.memory.is-shared-ptr}}

`std::shared_ptr<T>` 的特化返回 true。

### `riwo::is_shared_ptr_v` {#is-shared-ptr-v}

{{signature:riwo.core.cxx.memory.is-shared-ptr-v}}

读取 `is_shared_ptr` 的编译期成员 `value`。

### `riwo::is_unique_ptr` {#is-unique-ptr}

{{signature:riwo.core.cxx.memory.is-unique-ptr}}

使用默认删除器的 `std::unique_ptr<T>` 特化返回 true。

### `riwo::is_unique_ptr_v` {#is-unique-ptr-v}

{{signature:riwo.core.cxx.memory.is-unique-ptr-v}}

读取 `is_unique_ptr` 的编译期成员 `value`。

### `riwo::is_weak_ptr` {#is-weak-ptr}

{{signature:riwo.core.cxx.memory.is-weak-ptr}}

`std::weak_ptr<T>` 的特化返回 true。

### `riwo::is_weak_ptr_v` {#is-weak-ptr-v}

{{signature:riwo.core.cxx.memory.is-weak-ptr-v}}

读取 `is_weak_ptr` 的编译期成员 `value`。

### `riwo::concepts::shared_ptr` {#concepts-shared-ptr}

{{signature:riwo.core.cxx.memory.concepts-shared-ptr}}

接受 `is_shared_ptr_v<T>` 匹配的类型。

### `riwo::concepts::shared_ptr_p` {#concepts-shared-ptr-p}

{{signature:riwo.core.cxx.memory.concepts-shared-ptr-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `shared_ptr`。

### `riwo::concepts::unique_ptr` {#concepts-unique-ptr}

{{signature:riwo.core.cxx.memory.concepts-unique-ptr}}

接受 `is_unique_ptr_v<T>` 匹配的类型。

### `riwo::concepts::unique_ptr_p` {#concepts-unique-ptr-p}

{{signature:riwo.core.cxx.memory.concepts-unique-ptr-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `unique_ptr`。

### `riwo::concepts::weak_ptr` {#concepts-weak-ptr}

{{signature:riwo.core.cxx.memory.concepts-weak-ptr}}

接受 `is_weak_ptr_v<T>` 匹配的类型。

### `riwo::concepts::weak_ptr_p` {#concepts-weak-ptr-p}

{{signature:riwo.core.cxx.memory.concepts-weak-ptr-p}}

先去除待检查类型的 cv 限定符和引用，再检查 `weak_ptr`。

## 相关内容 {#related}

共享指针概念在 [Toolkit]({{page:module.toolkit}}) 中的用法见[观察者与信号槽 API]({{page:api.toolkit.signal-slot}})。
