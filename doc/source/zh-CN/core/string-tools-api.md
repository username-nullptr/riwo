`riwo::strtls` 提供文本适配、数值转换、检查和编辑。类型约束可识别受支持的字符类型、字符串对象、视图，部分接口也接受单个字符。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含所需的头文件 `<riwo/core/string_tools.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 行为 <a name="behavior"></a>

`as_string()` 按原值类别转发已有标准字符串，其他形式生成拥有存储的字符串。`as_view()` 借用字符存储，并转发现有的标准字符串视图。使用结果期间须保持来源有效。

数值解析会修剪输入并返回可选结果。固定宽度的整数接口检查结果范围。部分整数解析接受能够完整解析的浮点表示，并将其转换为整数。布尔文本按不区分大小写的方式识别。数值解析模板调用窄字符或宽字符的标准库转换。解析时使用 `char` 或受支持的宽字符重载，仅满足文本概念不足以保证参数字符类型具备对应的标准数值转换。

`to_lower()`、`to_upper()` 和不区分大小写的比较按 ASCII 码位操作。`is_alpha()`、`is_alnum()` 等字符判定使用 C 字符分类。`trimmed()` 去掉两端数值为 1 到 32 的代码单元。这些操作均不进行 Unicode 规范化。

### 示例 <a name="example"></a>

解析去除首尾空白的整数，以大写字母表示十六进制值，并把 ASCII 标签转换为小写。

```cpp
#include <riwo/core/string_tools.h>
void check() {
	auto number = riwo::strtls::to_int32(" 42 ");
	auto hex = riwo::strtls::to_string(42, 16, true);
	auto label = riwo::strtls::to_lower("LABEL");
}
```

## 错误与边界情况 <a name="errors"></a>

整数格式化拒绝 2 到 36 以外的进制。解析失败时可能返回空可选值。替换文本时使用非空匹配串。替换串可能包含匹配串时，保持 `step` 开启，否则实现可能重复处理同一处匹配。路径辅助函数只处理文本，无需访问文件系统。

## 声明 <a name="declarations"></a>

### `RIWO_WCHAR` <a name="tools-riwo-wchar"></a>

<!-- signature:riwo.core.tools.riwo-wchar -->

为传入字面量添加 wchar_t 对应的前缀。

### `RIWO_CHAR8` <a name="tools-riwo-char8"></a>

<!-- signature:riwo.core.tools.riwo-char8 -->

为传入字面量添加 char8_t 对应的前缀。

### `RIWO_CHAR16` <a name="tools-riwo-char16"></a>

<!-- signature:riwo.core.tools.riwo-char16 -->

为传入字面量添加 char16_t 对应的前缀。

### `RIWO_CHAR32` <a name="tools-riwo-char32"></a>

<!-- signature:riwo.core.tools.riwo-char32 -->

为传入字面量添加 char32_t 对应的前缀。

### `string_literal` <a name="tools-string-literal"></a>

<!-- signature:riwo.core.tools.string-literal -->

在编译期为指定字符类型选择字面量前缀。

### `l_str` <a name="tools-l-str"></a>

<!-- signature:riwo.core.tools.l-str -->

string_literal 的简写，用于选择字面量的字符类型。

### `riwo::strtls::get_char` <a name="tools-get-char"></a>

<!-- signature:riwo.core.tools.get-char -->

字符类型查找主模板。对受支持的文本，使用 get_char_t 获取字符类型。

### `riwo::strtls::get_char_t` <a name="tools-get-char-t"></a>

<!-- signature:riwo.core.tools.get-char-t -->

在规范化限定符后，取得受支持字符、字符串或视图类型的字符类型。

### `riwo::strtls::to_string (format)` <a name="tools-integer-format"></a>

<!-- signature:riwo.core.tools.integer-format -->

将整数格式化为 2 到 36 进制。负数带负号，`uppercase` 决定大于九的数字使用大写还是小写字母。

### `riwo::strtls::to_string (format)` <a name="tools-floating-format"></a>

<!-- signature:riwo.core.tools.floating-format -->

使用基本输出字符串流及其默认格式设置表达浮点值。

### `riwo::strtls::as_string` <a name="tools-as-string"></a>

<!-- signature:riwo.core.tools.as-string -->

按原引用和值类别转发已有标准字符串。对于视图、指针、数组和单个字符，构造拥有存储的字符串。

### `riwo::strtls::as_view` <a name="tools-as-view"></a>

<!-- signature:riwo.core.tools.as-view -->

转发已有标准字符串视图，或创建指向输入的视图。须保持引用的字节或字符有效。

### `riwo::strtls::is_alpha` <a name="tools-is-alpha"></a>

<!-- signature:riwo.core.tools.is-alpha -->

判断每个代码单元是否通过 C 字母判定。空字符串满足逐字符检查。

### `riwo::strtls::is_digit` <a name="tools-is-digit"></a>

<!-- signature:riwo.core.tools.is-digit -->

判断每个代码单元是否通过 C 数字判定。空字符串满足逐字符检查。

### `riwo::strtls::is_rlnum` <a name="tools-is-rlnum"></a>

<!-- signature:riwo.core.tools.is-rlnum -->

识别可选符号后跟数字、后续数字以及最多一个小数点的形式。检查不接受指数语法和前导空白。

### `riwo::strtls::is_alnum` <a name="tools-is-alnum"></a>

<!-- signature:riwo.core.tools.is-alnum -->

判断每个代码单元是否通过 C 字母数字判定。空字符串满足逐字符检查。

### `riwo::strtls::is_ascii` <a name="tools-is-ascii"></a>

<!-- signature:riwo.core.tools.is-ascii -->

判断每个代码单元按无符号表示的值是否不超过 `0x7F`。

### `riwo::strtls::to_int8` <a name="tools-to-int8"></a>

<!-- signature:riwo.core.tools.to-int8 -->

解析 int8_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_uint8` <a name="tools-to-uint8"></a>

<!-- signature:riwo.core.tools.to-uint8 -->

解析 uint8_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_int16` <a name="tools-to-int16"></a>

<!-- signature:riwo.core.tools.to-int16 -->

解析 int16_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_uint16` <a name="tools-to-uint16"></a>

<!-- signature:riwo.core.tools.to-uint16 -->

解析 uint16_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_int32` <a name="tools-to-int32"></a>

<!-- signature:riwo.core.tools.to-int32 -->

解析 int32_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_uint32` <a name="tools-to-uint32"></a>

<!-- signature:riwo.core.tools.to-uint32 -->

解析 uint32_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_int64` <a name="tools-to-int64"></a>

<!-- signature:riwo.core.tools.to-int64 -->

解析 int64_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_uint64` <a name="tools-to-uint64"></a>

<!-- signature:riwo.core.tools.to-uint64 -->

解析 uint64_t 结果。转换失败时返回空 optional。

### `riwo::strtls::to_float` <a name="tools-to-float"></a>

<!-- signature:riwo.core.tools.to-float -->

解析 float 结果。转换失败时返回空 optional。

### `riwo::strtls::to_double` <a name="tools-to-double"></a>

<!-- signature:riwo.core.tools.to-double -->

解析 double 结果。转换失败时返回空 optional。

### `riwo::strtls::to_ldouble` <a name="tools-to-ldouble"></a>

<!-- signature:riwo.core.tools.to-ldouble -->

解析 long double 结果。转换失败时返回空 optional。

### `riwo::strtls::to_bool` <a name="tools-to-bool"></a>

<!-- signature:riwo.core.tools.to-bool -->

对于单个字符，零和 `'0'` 为 false。字符串输入识别布尔单词，或按数值是否为零转换。转换失败返回空 optional。

### `riwo::strtls::to_arith (integral)` <a name="tools-arith-integral"></a>

<!-- signature:riwo.core.tools.arith-integral -->

按指定进制解析整数或枚举结果。枚举分支先解析成 `int` 再转换为枚举类型，不校验该值是否为命名枚举项。

### `riwo::strtls::to_arith (float)` <a name="tools-arith-float"></a>

<!-- signature:riwo.core.tools.arith-float -->

解析 `T` 类型的浮点值，并返回可选结果。

### `riwo::strtls::to_lower` <a name="tools-to-lower"></a>

<!-- signature:riwo.core.tools.to-lower -->

将 ASCII 大写字母转为小写。单字符输入返回一个代码单元，字符串输入返回拥有存储的字符串。

### `riwo::strtls::to_upper` <a name="tools-to-upper"></a>

<!-- signature:riwo.core.tools.to-upper -->

将 ASCII 小写字母转为大写，保留其他代码单元。

### `riwo::strtls::ascii_equal` <a name="tools-ascii-equal"></a>

<!-- signature:riwo.core.tools.ascii-equal -->

比较相同字符类型且长度相等的文本。`cs = false` 时忽略 ASCII 大小写。

### `riwo::strtls::ascii_inequal` <a name="tools-ascii-inequal"></a>

<!-- signature:riwo.core.tools.ascii-inequal -->

按同一大小写设置比较，返回 `ascii_equal()` 的反值。

### `riwo::strtls::replace` <a name="tools-replace"></a>

<!-- signature:riwo.core.tools.replace -->

返回替换 `find` 后的字符串。`step = true` 时从新插入的片段之后继续查找。

### `riwo::strtls::replace (count)` <a name="tools-replace-count"></a>

<!-- signature:riwo.core.tools.replace-count -->

执行相同的替换，并通过 `count` 写回成功替换的次数。

### `riwo::strtls::trimmed` <a name="tools-trimmed"></a>

<!-- signature:riwo.core.tools.trimmed -->

返回拥有存储的字符串，并去除两端数值为 1 到 32 的代码单元。

### `riwo::strtls::remove` <a name="tools-remove"></a>

<!-- signature:riwo.core.tools.remove -->

返回副本并删除匹配 `find` 的部分。实现会读取输入的 `data()` 和 `size()`，因此请传入字符串对象或视图。

### `riwo::strtls::file_name` <a name="tools-file-name"></a>

<!-- signature:riwo.core.tools.file-name -->

返回最后一个正斜杠后的文本。无正斜杠时使用最后一个反斜杠。无分隔符时返回输入文本。

### `riwo::strtls::file_path` <a name="tools-file-path"></a>

<!-- signature:riwo.core.tools.file-path -->

返回包含分隔符的路径前缀。没有分隔符时返回 `./`。文本拆分优先查找正斜杠。

## 相关文档 <a name="related"></a>

- [Core 模块](../modules/core-index.md)
- [文本值与参数容器](values-and-parameters-api.md)
