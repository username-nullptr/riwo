`<riwo/core/formatters.h>` 提供可由 `std::format` 或 `std::format_to` 使用的格式化适配器。下方按待格式化的类型列出特化。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含所需的头文件 `<riwo/core/formatters.h>`, `<riwo/core/cxx/formatter.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

这些适配器中通用的写法是 `{}`。部分适配器会把操作委托给其他 formatter，例如枚举委托给无符号整数 formatter，路径委托给字符串 formatter，并沿用相应的展示选项。继承 `no_parse_formatter` 的适配器会跳过直至右花括号的输入，并采用固定的输出形式。

expected 适配器在格式化阶段选择值或错误。尚未检查值时，解析会默认使用错误 formatter，因此不要依赖专用于某一类型的格式说明同时适用于两个分支。下面标出的编译条件说明哪些标准库类型适配器在当前构建中声明。

### 示例 <a name="example"></a>

用同一个格式化入口输出空 optional、含值的 optional 和文件系统路径。

```cpp
#include <riwo/core/formatters.h>
void check() {
	auto empty = std::format("{}", std::optional<int>{});
	auto filled = std::format("{}", std::optional<int>{42});
	auto path = std::format("{}", std::filesystem::path("report.txt"));
}
```

## 错误与边界情况 <a name="errors"></a>

模板实例化仍要求被委托的 formatter 及其操作支持对应的数据和字符类型。当前 `riwo::expected<void, E>` 特化的成功分支返回字符串，而 formatter 的另一分支返回输出迭代器。格式化此类型时，请显式区分成功和错误。

## 声明 <a name="declarations"></a>

### `riwo::no_parse_formatter` <a name="formatters-no-parse-formatter"></a>

<!-- signature:riwo.core.formatters.no-parse-formatter -->

为采用固定输出形式的适配器提供可继承的解析器。

### `riwo::no_parse_formatter::parse` <a name="formatters-parse"></a>

<!-- signature:riwo.core.formatters.parse -->

返回右花括号位置，找不到时返回所给解析区间的末尾。

### `riwo::concepts::formatter` <a name="formatters-formatter"></a>

<!-- signature:riwo.core.formatters.formatter -->

使用所指定的 `std::format` 表达式逐项检查至少一个参数能否用于 `CharT`。能否实例化取决于标准库的 formatter 支持。

### `riwo::concepts::any_formatter` <a name="formatters-any-formatter"></a>

<!-- signature:riwo.core.formatters.any-formatter -->

汇总五种字符类型的格式表达式检查。

### `std::formatter<Enum, CharT>` <a name="formatters-enum"></a>

<!-- signature:riwo.core.formatters.enum -->

将枚举转换为 `uint32_t` 后交给无符号整数 formatter。由该整数 formatter 解析展示选项。

### `std::formatter<T*, CharT>` <a name="formatters-pointer"></a>

<!-- signature:riwo.core.formatters.pointer -->

交给 `void*` formatter 输出地址。实现将指针转换为 `void*`，因此适用于支持该转换的指针类型。

### `std::formatter<std::thread::id, CharT>` <a name="formatters-thread-id"></a>

<!-- signature:riwo.core.formatters.thread-id -->

按 `uint64_t` 使用线程 ID 的实现相关表示，并委托整数 formatter。 编译条件为 `!defined(_MSC_VER) || !_HAS_CXX23`。

### `std::formatter<std::optional<T>, CharT>` <a name="formatters-optional"></a>

<!-- signature:riwo.core.formatters.optional -->

将存在的值交给其 formatter，空 optional 输出 `optional(null)`。

### `std::formatter<riwo::optional<T>, CharT>` <a name="formatters-riwo-optional"></a>

<!-- signature:riwo.core.formatters.riwo-optional -->

将存在的值交给其 formatter。空 optional 输出 `optional(null)`。

### `std::formatter<riwo::unexpected<E>, CharT>` <a name="formatters-unexpected"></a>

<!-- signature:riwo.core.formatters.unexpected -->

使用 `E` 的 formatter 表达所存错误，包括委托格式说明解析。

### `std::formatter<riwo::expected<T, E>, CharT>` <a name="formatters-riwo-expected"></a>

<!-- signature:riwo.core.formatters.riwo-expected -->

委托给存储值或错误的 formatter，在 `format()` 中选择分支。

### `std::formatter<riwo::expected<void, E>, CharT>` <a name="formatters-riwo-expected-void"></a>

<!-- signature:riwo.core.formatters.riwo-expected-void -->

实现意图是成功时输出 `OK`，否则格式化错误。成功分支的当前返回类型与标准 formatter 输出迭代器不兼容。

### `std::formatter<std::expected<T, E>, CharT>` <a name="formatters-expected"></a>

<!-- signature:riwo.core.formatters.expected -->

当选定的 C++23 模式声明该特化时，委托给存储值或错误的 formatter。 编译条件为 `RIWO_STD_CXX >= 23`。

### `std::formatter<std::atomic<T>, CharT>` <a name="formatters-atomic"></a>

<!-- signature:riwo.core.formatters.atomic -->

按默认加载顺序读取一次原子值，将格式化和解析均委托给 `T` 的 formatter。

### `std::formatter<riwo::error_code, CharT>` <a name="formatters-error-code"></a>

<!-- signature:riwo.core.formatters.error-code -->

输出错误消息，随后在括号内附加数值。它使用继承的固定语法解析器。

### `std::formatter<asio::ip::basic_endpoint<Protocol>, CharT>` <a name="formatters-endpoint"></a>

<!-- signature:riwo.core.formatters.endpoint -->

按地址字符串、冒号、端口的顺序输出。IPv6 地址的显示形式也直接使用该分隔符。

### `std::formatter<asio::ip::address, CharT>` <a name="formatters-address"></a>

<!-- signature:riwo.core.formatters.address -->

将地址转换为文本，并委托给字符串 formatter。

### `std::formatter<std::pair<First, Second>, CharT>` <a name="formatters-pair"></a>

<!-- signature:riwo.core.formatters.pair -->

以固定形式 `'first'-'second'` 格式化两个成员。每个成员都须支持格式化。

### `std::formatter<std::shared_ptr<T>, CharT>` <a name="formatters-shared-ptr"></a>

<!-- signature:riwo.core.formatters.shared-ptr -->

输出类型名称、冒号和指针地址。实现不解引用该指针。

### `std::formatter<std::filesystem::path, CharT>` <a name="formatters-path"></a>

<!-- signature:riwo.core.formatters.path -->

使用 `path.string<CharT>()` 和对应的字符串 formatter。

### `std::formatter<std::vector<std::byte>, CharT>` <a name="formatters-bytes"></a>

<!-- signature:riwo.core.formatters.bytes -->

输出逗号分隔、带 `0x` 前缀的十六进制列表。空向量输出 `empty[std::vector<std::byte>]`。

## 相关文档 <a name="related"></a>

- [Core 模块](../modules/core-index.md)
- [文本值与参数容器](values-and-parameters-api.md)
