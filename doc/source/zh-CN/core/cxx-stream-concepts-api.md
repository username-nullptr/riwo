Core 流 traits 可识别使用受支持字符类型的 `std::basic_fstream`、`std::basic_ifstream` 和 `std::basic_ofstream`。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/cxx/stream_concepts.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 {#behavior}

`fstream<T, CharT>` 接受字符类型匹配的标准输入、输出或双向文件流。名称相近的 trait `is_fstream<T, CharT>` 只识别双向文件流。`is_ifstream` 和 `is_ofstream` 分别识别输入和输出文件流。`_p` 概念移除 `T` 的引用，保留其 cv 限定符。

### 示例 {#example}

```cpp
#include <riwo/core/cxx/stream_concepts.h>

static_assert(riwo::concepts::any_fstream_p<std::ifstream&>);
static_assert(not riwo::is_any_fstream_v<std::ifstream>);
static_assert(riwo::is_any_ifstream_v<std::ifstream>);
static_assert(not riwo::concepts::any_fstream_p<const std::ifstream&>);
```

## 错误 {#errors}

这些 traits 没有运行时失败方式。打开、读取、写入和流状态错误仍由实际流操作处理。

## 声明 {#declarations}

### `riwo::is_fstream` {#is-fstream}

{{signature:riwo.core.cxx.stream.is-fstream}}

恰好匹配 `std::basic_fstream<CharT>` 时返回 true。

### `riwo::is_fstream_v` {#is-fstream-v}

{{signature:riwo.core.cxx.stream.is-fstream-v}}

读取 `is_fstream` 的编译期成员 `value`。

### `riwo::is_any_fstream` {#is-any-fstream}

{{signature:riwo.core.cxx.stream.is-any-fstream}}

识别使用任一种受支持字符类型的双向文件流。

### `riwo::is_any_fstream_v` {#is-any-fstream-v}

{{signature:riwo.core.cxx.stream.is-any-fstream-v}}

读取 `is_any_fstream` 的编译期成员 `value`。

### `riwo::is_ofstream` {#is-ofstream}

{{signature:riwo.core.cxx.stream.is-ofstream}}

恰好匹配 `std::basic_ofstream<CharT>` 时返回 true。

### `riwo::is_ofstream_v` {#is-ofstream-v}

{{signature:riwo.core.cxx.stream.is-ofstream-v}}

读取 `is_ofstream` 的编译期成员 `value`。

### `riwo::is_any_ofstream` {#is-any-ofstream}

{{signature:riwo.core.cxx.stream.is-any-ofstream}}

识别使用任一种受支持字符类型的输出文件流。

### `riwo::is_any_ofstream_v` {#is-any-ofstream-v}

{{signature:riwo.core.cxx.stream.is-any-ofstream-v}}

读取 `is_any_ofstream` 的编译期成员 `value`。

### `riwo::is_ifstream` {#is-ifstream}

{{signature:riwo.core.cxx.stream.is-ifstream}}

恰好匹配 `std::basic_ifstream<CharT>` 时返回 true。

### `riwo::is_ifstream_v` {#is-ifstream-v}

{{signature:riwo.core.cxx.stream.is-ifstream-v}}

读取 `is_ifstream` 的编译期成员 `value`。

### `riwo::is_any_ifstream` {#is-any-ifstream}

{{signature:riwo.core.cxx.stream.is-any-ifstream}}

识别使用任一种受支持字符类型的输入文件流。

### `riwo::is_any_ifstream_v` {#is-any-ifstream-v}

{{signature:riwo.core.cxx.stream.is-any-ifstream-v}}

读取 `is_any_ifstream` 的编译期成员 `value`。

### `riwo::concepts::fstream` {#concepts-fstream}

{{signature:riwo.core.cxx.stream.concepts-fstream}}

接受字符类型匹配的双向、输入或输出文件流。

### `riwo::concepts::fstream_p` {#concepts-fstream-p}

{{signature:riwo.core.cxx.stream.concepts-fstream-p}}

先去除 `T` 的引用，再检查 `fstream`。

### `riwo::concepts::any_fstream` {#concepts-any-fstream}

{{signature:riwo.core.cxx.stream.concepts-any-fstream}}

对五种受支持的字符类型检查 `fstream`。

### `riwo::concepts::any_fstream_p` {#concepts-any-fstream-p}

{{signature:riwo.core.cxx.stream.concepts-any-fstream-p}}

先去除 `T` 的引用，再检查 `any_fstream`。

## 相关内容 {#related}

这些声明使用的 `character` 约束见[字符与字符串概念]({{page:api.core.cxx-string-concepts}})。
